#pragma once
// =============================================================================
// Enrollment (Figure 5) and its life cycle (Figure 7, state machine):
//
//   [request]  -> Pending --approve--> Approved --register--> Registered --drop--> Dropped
//                    |--reject--> Rejected                       |
//                    |--withdraw--> Withdrawn                    +-- graded (Grade attached)
//   [Admin registers directly] -> Registered
//
// Each transition method checks its guard and throws ValidationException if
// the move is not allowed, so an Enrollment can never reach an illegal state.
// The database trigger trg_enrollments_before_update enforces the same rule.
// =============================================================================
#include "core/Enums.h"

namespace UARMS
{
ref class Student;
ref class CourseOffering;
ref class UserAccount;
ref class Grade;

public ref class Enrollment
{
  public:
    property int EnrollmentId;
    property Student^ EnrolledStudent;
    property CourseOffering^ Offering;
    property EnrollmentStatus Status;
    property UserAccount^ RequestedBy;
    property UserAccount^ DecidedBy;
    property System::DateTime RequestedAt;
    property System::Nullable<System::DateTime> DecidedAt;
    property System::String^ RejectionReason;
    property Grade^ EnrollmentGrade; ///< [0..1]

    Enrollment();

    // ---- transitions (Figure 7) ---------------------------------------------
    /// Pending -> Approved (head of department or Registry).
    void approve(UserAccount^ by);
    /// Pending -> Rejected, recording the reason.
    void reject(UserAccount^ by, System::String^ reason);
    /// Pending -> Withdrawn (the requesting lecturer).
    void withdraw();
    /// Approved -> Registered. Guard: registration window open, seats left, student Active.
    void register_();
    /// Registered -> Dropped. Guard: registration window open, no grade yet.
    void drop();
    bool isGraded() { return EnrollmentGrade != nullptr; }

    // ---- creating requests (the initial transitions) ---------------------------
    /// A new Pending request after checking the business rules (student active, course
    /// active, prerequisites, not passed already, no open request for the course this semester).
    static Enrollment^ request(Student^ student, CourseOffering^ offering, UserAccount^ by);
    /// The Registry registers a student directly (straight to Registered).
    static Enrollment^ registerDirectly(Student^ student, CourseOffering^ offering, UserAccount^ by);

  private:
    void requireStatus(EnrollmentStatus expected, System::String^ action);
    static void checkCanTake(Student^ student, CourseOffering^ offering);
    static void checkSeatAndWindow(CourseOffering^ offering);
};
} // namespace UARMS
