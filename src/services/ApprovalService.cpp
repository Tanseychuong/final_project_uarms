#include "services/ApprovalService.h"

#include "core/Errors.h"
#include "repositories/CourseApprovalRepository.h"
#include "repositories/CourseOfferingRepository.h"
#include "repositories/DepartmentRepository.h"
#include "services/AuditService.h"

namespace uarms
{

unsigned int ApprovalService::assign(const Session& actor, unsigned int studentId, unsigned int offeringId,
                                     const std::string& note)
{
    if (actor.role != Role::Faculty)
        throw AccessDeniedError("Only lecturers can assign students to courses.");

    auto offering = CourseOfferingRepository(db_).findById(offeringId);
    if (!offering)
        throw ValidationError("No such course offering.");

    auto student = db_.query("SELECT status FROM students WHERE person_id = ?", {studentId});
    if (student.empty())
        throw ValidationError("No such student.");
    if (colText(student.front(), "status") != "Active")
        throw ValidationError("Only Active students can be assigned courses (status is " +
                              colText(student.front(), "status") + ").");

    auto course = db_.query("SELECT c.is_active, d.code, d.head_faculty_id FROM courses c "
                            "JOIN departments d ON d.department_id = c.department_id WHERE c.course_id = ?",
                            {offering->courseId});
    if (course.empty() || !colBool(course.front(), "is_active"))
        throw ValidationError(offering->courseCode + " has been retired and cannot be assigned.");
    if (colUInt(course.front(), "head_faculty_id") == 0)
        throw ValidationError("The " + colText(course.front(), "code") +
                              " department has no head to approve this yet. Ask the Registry to appoint one.");

    auto passed = db_.query("SELECT 1 AS x FROM enrollments e "
                            "JOIN course_offerings o ON o.offering_id = e.offering_id "
                            "JOIN grades g ON g.enrollment_id = e.enrollment_id "
                            "JOIN grade_scale gs ON gs.letter = g.letter "
                            "WHERE e.student_id = ? AND o.course_id = ? AND gs.grade_point > 0",
                            {studentId, offering->courseId});
    if (!passed.empty())
        throw ValidationError("This student has already passed " + offering->courseCode + ".");

    CourseApprovalRepository repo(db_);
    unsigned int id = 0;
    if (auto existing = repo.find(studentId, offering->courseId, offering->semesterId))
    {
        if (existing->status != "Rejected")
            throw ValidationError(offering->courseCode + " is already " + existing->status +
                                  " for this student in " + offering->semesterLabel + ".");
        existing->status = "Pending"; // re-submit after a rejection
        existing->assignedBy = actor.personId;
        existing->reviewedBy = 0;
        existing->remarks = note;
        repo.update(*existing);
        id = existing->id;
    }
    else
    {
        CourseApproval a;
        a.studentId = studentId;
        a.courseId = offering->courseId;
        a.semesterId = offering->semesterId;
        a.assignedBy = actor.personId;
        a.remarks = note;
        id = repo.create(a);
    }
    AuditService(db_).log(actor.userId, "ASSIGN", "course_approvals", std::to_string(id),
                          "student=" + std::to_string(studentId) + " course=" + offering->courseCode + " " +
                              offering->semesterLabel);
    return id;
}

void ApprovalService::withdraw(const Session& actor, unsigned int approvalId)
{
    CourseApprovalRepository repo(db_);
    auto a = repo.findById(approvalId);
    if (!a)
        throw ValidationError("No such approval request.");
    if (!actor.isAdmin() && !(actor.role == Role::Faculty && a->assignedBy == actor.personId))
        throw AccessDeniedError("You can only withdraw requests you made.");
    if (a->status != "Pending")
        throw ValidationError("Only Pending requests can be withdrawn (this one is " + a->status + ").");
    repo.remove(approvalId);
    AuditService(db_).log(actor.userId, "DELETE", "course_approvals", std::to_string(approvalId),
                          "withdrawn: " + a->studentNumber + " " + a->courseCode);
}

void ApprovalService::review(const Session& actor, unsigned int approvalId, bool approve, const std::string& remarks)
{
    if (actor.role != Role::Faculty)
        throw AccessDeniedError("Only a head of department can approve courses.");
    CourseApprovalRepository repo(db_);
    auto a = repo.findById(approvalId);
    if (!a)
        throw ValidationError("No such approval request.");

    auto head = db_.query("SELECT head_faculty_id FROM departments WHERE department_id = ?", {a->departmentId});
    if (head.empty() || colUInt(head.front(), "head_faculty_id") != actor.personId)
        throw AccessDeniedError("Only the head of the " + a->departmentCode + " department can decide on " +
                                a->courseCode + ".");
    if (a->status != "Pending")
        throw ValidationError("This request was already " + a->status + ".");

    a->status = approve ? "Approved" : "Rejected";
    a->reviewedBy = actor.personId;
    if (!remarks.empty())
        a->remarks = remarks;
    repo.update(*a);
    AuditService(db_).log(actor.userId, approve ? "APPROVE" : "REJECT", "course_approvals",
                          std::to_string(approvalId), a->studentNumber + " " + a->courseCode + " " + a->semesterLabel);
}

std::vector<Department> ApprovalService::departmentsHeadedBy(const Session& actor)
{
    if (actor.role != Role::Faculty)
        return {};
    return DepartmentRepository(db_).findHeadedBy(actor.personId);
}

std::vector<CourseApproval> ApprovalService::pendingForMe(const Session& actor)
{
    if (actor.role != Role::Faculty)
        throw AccessDeniedError("Only a head of department reviews course approvals.");
    return CourseApprovalRepository(db_).findPendingForHead(actor.personId);
}

std::vector<CourseApproval> ApprovalService::assignedByMe(const Session& actor)
{
    if (actor.role != Role::Faculty)
        throw AccessDeniedError("Only lecturers assign courses.");
    return CourseApprovalRepository(db_).findAssignedBy(actor.personId);
}

std::vector<CourseApproval> ApprovalService::forStudent(const Session& actor, unsigned int studentId,
                                                        unsigned int semesterId)
{
    if (actor.role == Role::Student && actor.personId != studentId)
        throw AccessDeniedError("You can only see your own course approvals.");
    return CourseApprovalRepository(db_).findByStudent(studentId, semesterId);
}

std::vector<CourseApproval> ApprovalService::all(const Session& actor, const std::string& status)
{
    if (!actor.isAdmin())
        throw AccessDeniedError("Only the Registry can list every course approval.");
    return CourseApprovalRepository(db_).findByStatus(status);
}

void ApprovalService::remove(const Session& actor, unsigned int approvalId)
{
    if (!actor.isAdmin())
        throw AccessDeniedError("Only the Registry can delete course approvals.");
    CourseApprovalRepository repo(db_);
    auto a = repo.findById(approvalId);
    if (!a)
        throw ValidationError("No such approval request.");
    repo.remove(approvalId);
    AuditService(db_).log(actor.userId, "DELETE", "course_approvals", std::to_string(approvalId),
                          a->studentNumber + " " + a->courseCode + " (" + a->status + ")");
}

} // namespace uarms
