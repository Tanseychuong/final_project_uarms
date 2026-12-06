#include "services/RegistrationService.h"

#include "core/Errors.h"
#include "repositories/CourseOfferingRepository.h"
#include "repositories/EnrollmentRepository.h"
#include "services/AuditService.h"

namespace uarms
{

void RegistrationService::checkActor(const Session& actor, unsigned int studentId)
{
    if (actor.role == Role::Admin)
        return;
    if (actor.role == Role::Student && actor.personId == studentId)
        return;
    throw AccessDeniedError("You may only manage your own course registrations.");
}

std::vector<CourseOffering> RegistrationService::availableOfferings(const Session& actor, unsigned int studentId,
                                                                    unsigned int semesterId)
{
    checkActor(actor, studentId);
    return CourseOfferingRepository(db_).findOpenForStudent(studentId, semesterId);
}

std::vector<Enrollment> RegistrationService::enrollmentsOf(const Session& actor, unsigned int studentId)
{
    checkActor(actor, studentId);
    return EnrollmentRepository(db_).findByStudent(studentId);
}

unsigned int RegistrationService::registerCourse(const Session& actor, unsigned int studentId,
                                                 unsigned int offeringId)
{
    checkActor(actor, studentId);
    Transaction tx(db_);

    // Rule 2: student must be Active.
    auto student = db_.query("SELECT status FROM students WHERE person_id = ?", {studentId});
    if (student.empty())
        throw ValidationError("No such student.");
    if (colText(student.front(), "status") != "Active")
        throw ValidationError("Only Active students can register (status is " + colText(student.front(), "status") +
                              ").");

    // Lock the offering row so the seat count below cannot change under us (rule 4).
    auto offering = db_.query("SELECT o.capacity, o.course_id, o.semester_id, c.code, c.is_active, "
                              "s.registration_open FROM course_offerings o "
                              "JOIN courses c ON c.course_id = o.course_id "
                              "JOIN semesters s ON s.semester_id = o.semester_id "
                              "WHERE o.offering_id = ? FOR UPDATE",
                              {offeringId});
    if (offering.empty())
        throw ValidationError("No such course offering.");
    const Row& o = offering.front();
    const std::string code = colText(o, "code");

    // Rule 3.
    if (!colBool(o, "registration_open"))
        throw ValidationError("Registration for this semester is closed.");
    if (!colBool(o, "is_active"))
        throw ValidationError(code + " has been retired and cannot be taken.");

    // Rule 5: same course, same semester (any section).
    auto dup = db_.query("SELECT 1 AS x FROM enrollments e JOIN course_offerings o2 ON o2.offering_id = e.offering_id "
                         "WHERE e.student_id = ? AND o2.course_id = ? AND o2.semester_id = ? "
                         "AND e.status <> 'Dropped'",
                         {studentId, colUInt(o, "course_id"), colUInt(o, "semester_id")});
    if (!dup.empty())
        throw ValidationError("You are already registered for " + code + " this semester.");

    // Rule 6: already passed (grade point above zero).
    auto passed = db_.query("SELECT 1 AS x FROM enrollments e "
                            "JOIN course_offerings o2 ON o2.offering_id = e.offering_id "
                            "JOIN grades g ON g.enrollment_id = e.enrollment_id "
                            "JOIN grade_scale gs ON gs.letter = g.letter "
                            "WHERE e.student_id = ? AND o2.course_id = ? AND gs.grade_point > 0",
                            {studentId, colUInt(o, "course_id")});
    if (!passed.empty())
        throw ValidationError("You have already passed " + code + ".");

    // Rule 7: approved by the head of the course's department for this semester.
    auto approved = db_.query("SELECT status FROM course_approvals "
                              "WHERE student_id = ? AND course_id = ? AND semester_id = ?",
                              {studentId, colUInt(o, "course_id"), colUInt(o, "semester_id")});
    if (approved.empty())
        throw ValidationError(code + " has not been assigned to you for this semester. A lecturer must assign it "
                                     "and the head of department must approve it first.");
    if (colText(approved.front(), "status") != "Approved")
        throw ValidationError(code + " is " + colText(approved.front(), "status") +
                              " - only courses approved by the head of department can be registered.");

    // Rule 4: capacity.
    auto taken = db_.query("SELECT COUNT(*) AS n FROM enrollments WHERE offering_id = ? AND status <> 'Dropped'",
                           {offeringId});
    if (colInt(taken.front(), "n") >= colInt(o, "capacity"))
        throw ValidationError(code + " is full.");

    // A previously dropped row is re-activated (the table allows one row per student+offering).
    EnrollmentRepository repo(db_);
    unsigned int enrollmentId = 0;
    if (auto old = repo.findByStudentAndOffering(studentId, offeringId))
    {
        old->status = "Registered";
        repo.update(*old);
        enrollmentId = old->id;
    }
    else
    {
        Enrollment e;
        e.studentId = studentId;
        e.offeringId = offeringId;
        enrollmentId = repo.create(e);
    }

    AuditService(db_).log(actor.userId, "REGISTER", "enrollments", std::to_string(enrollmentId),
                          "student=" + std::to_string(studentId) + " course=" + code);
    tx.commit();
    return enrollmentId;
}

void RegistrationService::dropCourse(const Session& actor, unsigned int studentId, unsigned int enrollmentId)
{
    checkActor(actor, studentId);
    EnrollmentRepository repo(db_);
    auto e = repo.findById(enrollmentId);
    if (!e || e->studentId != studentId)
        throw ValidationError("That registration does not belong to this student.");
    if (e->status != "Registered")
        throw ValidationError("Only current registrations can be dropped (this one is " + e->status + ").");
    if (!e->letter.empty())
        throw ValidationError("This course has already been graded.");

    if (actor.role != Role::Admin)
    {
        auto open = db_.query("SELECT s.registration_open FROM course_offerings o "
                              "JOIN semesters s ON s.semester_id = o.semester_id WHERE o.offering_id = ?",
                              {e->offeringId});
        if (open.empty() || !colBool(open.front(), "registration_open"))
            throw ValidationError("The add/drop period for this semester is closed. Contact the Registry.");
    }

    e->status = "Dropped";
    repo.update(*e);
    AuditService(db_).log(actor.userId, "DROP", "enrollments", std::to_string(enrollmentId),
                          "student=" + std::to_string(studentId) + " course=" + e->courseCode);
}

} // namespace uarms
