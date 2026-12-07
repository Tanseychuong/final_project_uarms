#pragma once
// =============================================================================
// Faculty (Figure 4): a lecturer. Fields follow the Academic Staff Application
// form; owns 1..* Qualifications. A lecturer teaches course offerings, enters
// grades and requests (assigns) courses for students.
// HeadOfDepartment (Figure 4): a Faculty member who heads a department and
// approves or rejects course requests for that department's courses.
// =============================================================================
#include "models/Person.h"

namespace UARMS
{
ref class Department;
ref class Semester;
ref class CourseOffering;
ref class Enrollment;
ref class Student;

public ref class Faculty : public Person
{
  public:
    Faculty();

    property System::String^ StaffId; ///< e.g. FAC-001
    property AcademicRank Rank;
    property Department^ HomeDepartment;
    property System::String^ HighestQualification;
    property System::Collections::Generic::List<Qualification^>^ Qualifications;
    property System::String^ Specialization;
    property EmploymentType Employment;
    property System::Nullable<System::DateTime> DateEmployed;
    property System::String^ Office;
    property bool IsActive;

    virtual Role getRole() override { return Role::Lecturer; }
    virtual bool validate() override;
    virtual void displayProfile(System::Text::StringBuilder^ out) override;

    /// Offerings this lecturer teaches; semester nullptr = every semester.
    System::Collections::Generic::List<CourseOffering^>^ getOfferingsTaught(Semester^ semester);
    /// Records or changes the grade of a registered student (UC09).
    void enterGrade(Enrollment^ enrollment, double score);
    /// Requests a seat for a student; the head of the course's department decides (UC10).
    Enrollment^ assignCourse(Student^ student, CourseOffering^ offering);
    /// Withdraws a request this lecturer made that is still Pending (UC11).
    void withdrawRequest(Enrollment^ enrollment);
    /// True if this lecturer heads a department.
    virtual bool isHeadOfDepartment();
};

public ref class HeadOfDepartment : public Faculty
{
  public:
    property Department^ HeadedDepartment;
    property System::Nullable<System::DateTime> AppointedOn; ///< not stored in the database

    virtual Role getRole() override { return Role::HeadOfDepartment; }
    virtual void displayProfile(System::Text::StringBuilder^ out) override;
    virtual bool isHeadOfDepartment() override { return true; }

    /// Pending requests for courses owned by the headed department.
    System::Collections::Generic::List<Enrollment^>^ getPendingRequests();
    /// Approves a pending request (UC12).
    void approveRequest(Enrollment^ enrollment);
    /// Rejects a pending request with a reason (UC12).
    void rejectRequest(Enrollment^ enrollment, System::String^ reason);
};
} // namespace UARMS
