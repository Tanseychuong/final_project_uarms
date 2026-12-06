#pragma once
/**
 * @file ApprovalService.h
 * @brief Course approval workflow: lecturer assigns -> head of department decides -> student registers.
 *
 *  1. A lecturer (Faculty) assigns a student to a course offered in a semester.
 *     The request starts as Pending.
 *  2. The head of the course's department approves or rejects it. Only that
 *     head can decide, and only while it is Pending.
 *  3. RegistrationService lets a student register only for Approved courses.
 *
 * Every change is written to the audit log.
 */
#include "db/Database.h"
#include "models/Academic.h"
#include "models/Department.h"
#include "services/AuthService.h"

#include <string>
#include <vector>

namespace uarms
{

class ApprovalService
{
  public:
    explicit ApprovalService(Database& db) : db_(db) {}

    /// Lecturer assigns a student to the course of an offering (for that offering's semester).
    /// A rejected request for the same course and semester is re-opened as Pending.
    /// @return the approval id.
    unsigned int assign(const Session& actor, unsigned int studentId, unsigned int offeringId,
                        const std::string& note);

    /// The assigning lecturer (or an admin) withdraws a request that is still Pending.
    void withdraw(const Session& actor, unsigned int approvalId);

    /// Head of department approves (approve = true) or rejects a Pending request.
    void review(const Session& actor, unsigned int approvalId, bool approve, const std::string& remarks);

    /// Departments the logged-in lecturer is head of (empty if none).
    std::vector<Department> departmentsHeadedBy(const Session& actor);

    /// Pending requests waiting for this head of department.
    std::vector<CourseApproval> pendingForMe(const Session& actor);

    /// Requests the logged-in lecturer has made.
    std::vector<CourseApproval> assignedByMe(const Session& actor);

    /// A student's approvals (semesterId 0 = all). Students: own only. Faculty and admin: anyone.
    std::vector<CourseApproval> forStudent(const Session& actor, unsigned int studentId, unsigned int semesterId = 0);

    /// Admin overview, filtered by status ("" = all).
    std::vector<CourseApproval> all(const Session& actor, const std::string& status = "");

    /// Admin removes a request entered by mistake.
    void remove(const Session& actor, unsigned int approvalId);

  private:
    Database& db_;
};

} // namespace uarms
