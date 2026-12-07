#pragma once
// =============================================================================
// Person (Figure 4): abstract base class of Student, Faculty and AdminStaff.
// It holds the attributes every application form asks for and defines the
// polymorphic interface (getRole, validate, displayProfile).
// =============================================================================
#include "core/Enums.h"
#include "models/ValueObjects.h"

namespace UARMS
{
public ref class Person abstract
{
  public:
    virtual ~Person() {}

    /// Primary key in the subtype's table (students.student_id, faculty.faculty_id or admin_staff.admin_id).
    property int PersonId;
    property System::String^ Title;
    property System::String^ FirstName;
    property System::String^ MiddleName;
    property System::String^ LastName;
    property UARMS::Gender PersonGender;
    property System::Nullable<System::DateTime> DateOfBirth;
    property System::String^ Nationality;
    property System::String^ Email;
    property System::String^ Phone;
    property UARMS::Address^ HomeAddress;

    /// "Title First Middle Last" without the empty parts.
    System::String^ getFullName();
    /// Whole years since DateOfBirth (0 if unknown).
    int getAge();

    /// Checks the fields; on failure returns false and getValidationError() says why.
    virtual bool validate();
    System::String^ getValidationError() { return validationError; }

    /// Which role this kind of person has in the system.
    virtual Role getRole() abstract;

    /// Writes a readable profile; subclasses add their own fields.
    virtual void displayProfile(System::Text::StringBuilder^ out);

    virtual System::String^ ToString() override { return getFullName(); }

  protected:
    Person();
    bool fail(System::String^ message);
    static bool isValidEmail(System::String^ email);
    static void line(System::Text::StringBuilder^ out, System::String^ label, System::String^ value);

    System::String^ validationError;
};
} // namespace UARMS
