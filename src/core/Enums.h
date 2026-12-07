#pragma once
// =============================================================================
// Enumerations used by the domain classes (Figures 4 and 5) and the helpers
// that convert them to and from the text stored in MySQL ENUM columns.
// =============================================================================

namespace UARMS
{
/// User roles (Figure 4). The planned roles are listed for completeness;
/// the current release only creates Student, Lecturer, HeadOfDepartment and Admin.
public enum class Role
{
    Student,
    Lecturer,
    HeadOfDepartment,
    Admin,
    FinanceOfficer,      // planned
    AdmissionsOfficer,   // planned
    SystemAdministrator  // planned
};

public enum class Gender { Unspecified, Male, Female };

public enum class StudentStatus { Active, Suspended, Withdrawn, Graduated };

public enum class AcademicRank { Lecturer, SeniorLecturer, AssistantProfessor, AssociateProfessor, Professor };

public enum class EmploymentType { FullTime, PartTime, Visiting, Adjunct };

public enum class AdminUnit { Registry, Finance, Admissions, IT };

public enum class Term { Fall, Spring, Summer };

/// Life cycle of a course request (Figure 7).
public enum class EnrollmentStatus { Pending, Approved, Rejected, Withdrawn, Registered, Dropped };

public enum class PaymentMethod { Cash, Bank, MobileMoney, Card, Scholarship };

/// Converts enums to the exact text MySQL stores, and back.
public ref class EnumText abstract sealed
{
  public:
    static System::String^ toText(Role v);
    static System::String^ toText(Gender v);
    static System::String^ toText(StudentStatus v);
    static System::String^ toText(AcademicRank v);
    static System::String^ toText(EmploymentType v);
    static System::String^ toText(AdminUnit v);
    static System::String^ toText(Term v);
    static System::String^ toText(EnrollmentStatus v);
    static System::String^ toText(PaymentMethod v);

    static Gender gender(System::String^ s);
    static StudentStatus studentStatus(System::String^ s);
    static AcademicRank academicRank(System::String^ s);
    static EmploymentType employmentType(System::String^ s);
    static AdminUnit adminUnit(System::String^ s);
    static Term term(System::String^ s);
    static EnrollmentStatus enrollmentStatus(System::String^ s);
    static PaymentMethod paymentMethod(System::String^ s);

    /// Display lists for combo boxes (same text as the database).
    static array<System::String^>^ genders();
    static array<System::String^>^ studentStatuses();
    static array<System::String^>^ academicRanks();
    static array<System::String^>^ employmentTypes();
    static array<System::String^>^ adminUnits();
    static array<System::String^>^ terms();
    static array<System::String^>^ enrollmentStatuses();
    static array<System::String^>^ paymentMethods();

  private:
    static int indexOf(array<System::String^>^ values, System::String^ s, System::String^ what);
};
} // namespace UARMS
