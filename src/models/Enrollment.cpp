#include "models/Enrollment.h"
#include "core/Exceptions.h"
#include "data/DatabaseManager.h"
#include "data/Repositories.h"
#include "services/AuthService.h"

using namespace System;
using namespace System::Collections::Generic;

namespace UARMS
{
namespace
{
String^ describe(Enrollment^ e)
{
    return e->EnrolledStudent->StudentId + " " + e->Offering->OfferedCourse->Code + "-" + e->Offering->Section + " " +
           e->Offering->OfferingSemester->getLabel();
}
} // namespace

Enrollment::Enrollment()
{
    Status = EnrollmentStatus::Pending;
    RequestedAt = DateTime::Now;
}

void Enrollment::requireStatus(EnrollmentStatus expected, String^ action)
{
    if (Status != expected)
        throw gcnew ValidationException("Cannot " + action + " this course: it is " + EnumText::toText(Status) +
                                        ", but it must be " + EnumText::toText(expected) + ".");
}

// =============================================================================
// Guards shared by the initial transitions
// =============================================================================
void Enrollment::checkCanTake(Student^ student, CourseOffering^ offering)
{
    if (student->Status != StudentStatus::Active)
        throw gcnew ValidationException("Only Active students can take courses (" + student->getFullName() + " is " +
                                        EnumText::toText(student->Status) + ").");
    Course^ course = (gcnew CourseRepository())->getById(offering->OfferedCourse->CourseId);
    if (!course->IsActive)
        throw gcnew ValidationException(course->Code + " has been retired and cannot be taken.");
    if (offering->OfferingSemester->EndDate < DateTime::Today)
        throw gcnew ValidationException(offering->OfferingSemester->getLabel() + " has already ended.");

    auto enrollments = gcnew EnrollmentRepository();
    if (enrollments->hasPassed(student->PersonId, course->CourseId))
        throw gcnew ValidationException(student->getFullName() + " has already passed " + course->Code + ".");
    Enrollment^ open = enrollments->findOpen(student->PersonId, course->CourseId, offering->OfferingSemester->SemesterId);
    if (open != nullptr)
        throw gcnew ValidationException(course->Code + " is already " + EnumText::toText(open->Status) + " for " +
                                        student->getFullName() + " in " + offering->OfferingSemester->getLabel() + ".");

    auto missing = gcnew List<String^>();
    for each (Course^ p in course->Prerequisites)
        if (!enrollments->hasPassedOrTaking(student->PersonId, p->CourseId))
            missing->Add(p->Code);
    if (missing->Count > 0)
        throw gcnew ValidationException(course->Code + " requires " + String::Join(", ", missing) +
                                        ", which the student has not passed or is not taking.");
}

void Enrollment::checkSeatAndWindow(CourseOffering^ offering)
{
    if (!offering->OfferingSemester->isRegistrationOpen())
        throw gcnew ValidationException("Registration for " + offering->OfferingSemester->getLabel() + " is closed.");
    if (offering->seatsLeft() <= 0)
        throw gcnew ValidationException(offering->OfferedCourse->Code + "-" + offering->Section + " is full.");
}

// =============================================================================
// Initial transitions
// =============================================================================
Enrollment^ Enrollment::request(Student^ student, CourseOffering^ offering, UserAccount^ by)
{
    AuthService::getInstance()->demand(Permission::RequestCourse, offering);
    checkCanTake(student, offering);

    Department^ dept = (gcnew DepartmentRepository())->getById(offering->OfferedCourse->OwningDepartment->DepartmentId);
    if (dept->Head == nullptr)
        throw gcnew ValidationException("The " + dept->Code + " department has no head to approve this request yet. "
                                        "Ask the Registry to appoint one.");

    auto e = gcnew Enrollment();
    e->EnrolledStudent = student;
    e->Offering = offering;
    e->Status = EnrollmentStatus::Pending;
    e->RequestedBy = by;
    (gcnew EnrollmentRepository())->create(e);
    (gcnew AuditRepository())->log("REQUEST", "enrollments", e->EnrollmentId, nullptr, "Pending: " + describe(e));
    return e;
}

Enrollment^ Enrollment::registerDirectly(Student^ student, CourseOffering^ offering, UserAccount^ by)
{
    AuthService::getInstance()->demand(Permission::ManageStudents, student); // Registry only
    checkCanTake(student, offering);
    checkSeatAndWindow(offering);

    auto e = gcnew Enrollment();
    e->EnrolledStudent = student;
    e->Offering = offering;
    e->Status = EnrollmentStatus::Registered;
    e->RequestedBy = by;
    e->DecidedBy = by;
    e->DecidedAt = DateTime::Now;
    (gcnew EnrollmentRepository())->create(e); // trg_enrollments_before_insert re-checks the seat
    (gcnew AuditRepository())->log("REGISTER", "enrollments", e->EnrollmentId, nullptr, "Registered directly: " + describe(e));
    return e;
}

// =============================================================================
// Transitions from Pending / Approved / Registered
// =============================================================================
void Enrollment::approve(UserAccount^ by)
{
    AuthService::getInstance()->demand(Permission::DecideRequest, this);
    requireStatus(EnrollmentStatus::Pending, "approve");
    Status = EnrollmentStatus::Approved;
    DecidedBy = by;
    DecidedAt = DateTime::Now;
    RejectionReason = nullptr;
    (gcnew EnrollmentRepository())->update(this);
    (gcnew AuditRepository())->log("APPROVE", "enrollments", EnrollmentId, "Pending", "Approved: " + describe(this));
}

void Enrollment::reject(UserAccount^ by, String^ reason)
{
    AuthService::getInstance()->demand(Permission::DecideRequest, this);
    requireStatus(EnrollmentStatus::Pending, "reject");
    if (String::IsNullOrWhiteSpace(reason))
        throw gcnew ValidationException("Give a reason for the rejection, so the student and lecturer know why.");
    Status = EnrollmentStatus::Rejected;
    DecidedBy = by;
    DecidedAt = DateTime::Now;
    RejectionReason = reason->Trim();
    (gcnew EnrollmentRepository())->update(this);
    (gcnew AuditRepository())->log("REJECT", "enrollments", EnrollmentId, "Pending", "Rejected: " + RejectionReason);
}

void Enrollment::withdraw()
{
    AuthService::getInstance()->demand(Permission::WithdrawRequest, this);
    requireStatus(EnrollmentStatus::Pending, "withdraw");
    Status = EnrollmentStatus::Withdrawn;
    DecidedAt = DateTime::Now;
    (gcnew EnrollmentRepository())->update(this);
    (gcnew AuditRepository())->log("WITHDRAW", "enrollments", EnrollmentId, "Pending", "Withdrawn: " + describe(this));
}

void Enrollment::register_()
{
    AuthService::getInstance()->demand(Permission::RegisterCourse, this);
    requireStatus(EnrollmentStatus::Approved, "register");
    // Read the latest seat count and window: another student may have just taken the last seat.
    CourseOffering^ fresh = (gcnew CourseOfferingRepository())->getById(Offering->OfferingId);
    Offering = fresh;
    checkSeatAndWindow(fresh);
    Student^ student = (gcnew StudentRepository())->getById(EnrolledStudent->PersonId);
    if (student->Status != StudentStatus::Active)
        throw gcnew ValidationException("Only Active students can register (status is " +
                                        EnumText::toText(student->Status) + ").");

    DbTransaction tx;
    Status = EnrollmentStatus::Registered;
    (gcnew EnrollmentRepository())->update(this); // trg_enrollments_before_update re-checks the seat
    (gcnew AuditRepository())->log("REGISTER", "enrollments", EnrollmentId, "Approved", "Registered: " + describe(this));
    tx.commit();
}

void Enrollment::drop()
{
    AuthService::getInstance()->demand(Permission::DropCourse, this);
    requireStatus(EnrollmentStatus::Registered, "drop");
    if (isGraded())
        throw gcnew ValidationException("This course has already been graded, so it cannot be dropped.");
    if (!Offering->OfferingSemester->isRegistrationOpen())
        throw gcnew ValidationException("The add/drop period for " + Offering->OfferingSemester->getLabel() +
                                        " is closed. Contact the Registry.");
    Status = EnrollmentStatus::Dropped;
    (gcnew EnrollmentRepository())->update(this);
    (gcnew AuditRepository())->log("DROP", "enrollments", EnrollmentId, "Registered", "Dropped: " + describe(this));
}
} // namespace UARMS
