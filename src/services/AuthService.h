#pragma once
// =============================================================================
// AuthService (Figure 6): logs users in and out and answers "may the current
// user do this?" (can). Every protected operation in the domain classes and
// the forms calls demand(), which throws AccessDeniedException - so access
// control does not depend on which buttons a form happens to show.
// =============================================================================
#include "core/Enums.h"

namespace UARMS
{
ref class UserAccount;
ref class Person;

/// The actions AuthService::can() decides on.
public enum class Permission
{
    ViewStudent,          ///< record: Student^
    ManageStudents,       ///< UC13
    ManageStaff,          ///< UC14 / UC15 (faculty, admin staff)
    ManageAccounts,       ///< UC15
    ManageCatalogue,      ///< UC16 / UC17 (departments, programmes, courses, semesters, offerings)
    RequestCourse,        ///< UC10, record: CourseOffering^
    WithdrawRequest,      ///< UC11, record: Enrollment^
    DecideRequest,        ///< UC12, record: Enrollment^
    RegisterCourse,       ///< UC04, record: Enrollment^ or Student^
    DropCourse,           ///< UC05, record: Enrollment^
    EnterGrade,           ///< UC09, record: CourseOffering^ or Enrollment^
    ViewClassList,        ///< UC08, record: CourseOffering^
    ViewGrades,           ///< UC06, record: Student^
    ViewFees,             ///< UC07, record: Student^
    RecordPayment,        ///< UC18
    GenerateTranscript,   ///< UC19 (official / PDF)
    GenerateGraduatingList, ///< UC20
    ViewAuditLog,         ///< UC23
    ManageSettings        ///< institution name and other settings of this installation
};

public ref class AuthService sealed
{
  public:
    static AuthService^ getInstance();

    /// Checks the password; returns the logged-in Person (Student, Faculty,
    /// HeadOfDepartment or AdminStaff). Throws ValidationException on failure.
    Person^ login(System::String^ username, System::String^ password);
    void logout();
    UserAccount^ currentUser() { return user; }
    Person^ currentPerson() { return person; }
    bool isLoggedIn() { return user != nullptr; }
    Role currentRole();

    /// May the current user perform action on record (record may be nullptr)?
    bool can(Permission action, System::Object^ record);
    /// Like can(), but throws AccessDeniedException with a readable message.
    void demand(Permission action, System::Object^ record);

    /// Changes the current user's own password after checking the old one.
    void changePassword(System::String^ oldPassword, System::String^ newPassword);

  private:
    AuthService() {}
    int personKey(); ///< current person's id in their own table
    static AuthService^ instance = nullptr;
    UserAccount^ user;
    Person^ person;
};
} // namespace UARMS
