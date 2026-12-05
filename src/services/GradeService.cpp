#include "services/GradeService.h"

#include "core/Errors.h"
#include "core/TextTable.h"
#include "repositories/CourseOfferingRepository.h"
#include "repositories/EnrollmentRepository.h"
#include "repositories/GradeRepository.h"
#include "services/AuditService.h"

#include <cmath>

namespace uarms
{

std::vector<CourseOffering> GradeService::myOfferings(const Session& actor)
{
    if (actor.role != Role::Faculty)
        throw AccessDeniedError("Only lecturers have teaching offerings.");
    return CourseOfferingRepository(db_).findByFaculty(actor.personId);
}

ResultSet GradeService::classList(const Session& actor, unsigned int offeringId)
{
    auto offering = CourseOfferingRepository(db_).findById(offeringId);
    if (!offering)
        throw ValidationError("No such course offering.");
    const bool allowed = actor.role == Role::Admin ||
                         (actor.role == Role::Faculty && offering->facultyId == actor.personId);
    if (!allowed)
        throw AccessDeniedError("You can only view class lists for courses you teach.");
    return EnrollmentRepository(db_).classList(offeringId);
}

std::string GradeService::checkOwnsEnrollment(const Session& actor, unsigned int enrollmentId)
{
    if (actor.role != Role::Faculty)
        throw AccessDeniedError("Only the lecturer of a course can enter its grades.");
    auto rows = db_.query("SELECT o.faculty_id, c.code, e.status FROM enrollments e "
                          "JOIN course_offerings o ON o.offering_id = e.offering_id "
                          "JOIN courses c ON c.course_id = o.course_id WHERE e.enrollment_id = ?",
                          {enrollmentId});
    if (rows.empty())
        throw ValidationError("No such enrollment.");
    if (colUInt(rows.front(), "faculty_id") != actor.personId)
        throw AccessDeniedError("You can only grade students in courses you teach.");
    if (colText(rows.front(), "status") == "Dropped")
        throw ValidationError("This student dropped the course.");
    return colText(rows.front(), "code");
}

Grade GradeService::recordGrade(const Session& actor, unsigned int enrollmentId, double score)
{
    const std::string course = checkOwnsEnrollment(actor, enrollmentId);

    GradeRepository grades(db_);
    Grade grade(enrollmentId, std::round(score * 100.0) / 100.0); // validates 0-100
    grade.setLetter(Grade::bandFor(grade.getScore(), grades.scale()).letter);
    grade.setGradedBy(actor.personId);

    Transaction tx(db_);
    std::string details;
    if (auto existing = grades.findByEnrollment(enrollmentId))
    {
        details = course + ": " + TextTable::fixed(existing->getScore()) + " (" + existing->getLetter() + ") -> " +
                  TextTable::fixed(grade.getScore()) + " (" + grade.getLetter() + ")";
        grade.setId(existing->getId());
        grades.update(grade);
        AuditService(db_).log(actor.userId, "UPDATE", "grades", std::to_string(grade.getId()), details);
    }
    else
    {
        grade.setId(grades.create(grade));
        details = course + ": " + TextTable::fixed(grade.getScore()) + " (" + grade.getLetter() + ")";
        AuditService(db_).log(actor.userId, "CREATE", "grades", std::to_string(grade.getId()), details);
    }
    db_.execute("UPDATE enrollments SET status = 'Completed' WHERE enrollment_id = ?", {enrollmentId});
    tx.commit();
    return grade;
}

void GradeService::removeGrade(const Session& actor, unsigned int enrollmentId)
{
    const std::string course = checkOwnsEnrollment(actor, enrollmentId);
    GradeRepository grades(db_);
    auto existing = grades.findByEnrollment(enrollmentId);
    if (!existing)
        throw ValidationError("This student has no grade yet.");

    Transaction tx(db_);
    grades.remove(existing->getId());
    db_.execute("UPDATE enrollments SET status = 'Registered' WHERE enrollment_id = ?", {enrollmentId});
    AuditService(db_).log(actor.userId, "DELETE", "grades", std::to_string(existing->getId()),
                          course + ": removed " + TextTable::fixed(existing->getScore()));
    tx.commit();
}

} // namespace uarms
