#include "models/Person.h"

using namespace System;
using namespace System::Text;
using namespace System::Text::RegularExpressions;

namespace UARMS
{
Person::Person()
{
    HomeAddress = gcnew UARMS::Address();
    PersonGender = UARMS::Gender::Unspecified;
}

String^ Person::getFullName()
{
    auto parts = gcnew Collections::Generic::List<String^>();
    for each (String^ p in gcnew array<String^>{Title, FirstName, MiddleName, LastName})
        if (!String::IsNullOrWhiteSpace(p))
            parts->Add(p->Trim());
    return String::Join(" ", parts);
}

int Person::getAge()
{
    if (!DateOfBirth.HasValue)
        return 0;
    DateTime today = DateTime::Today;
    int age = today.Year - DateOfBirth.Value.Year;
    if (DateOfBirth.Value.Date > today.AddYears(-age))
        --age; // birthday not reached yet this year
    return age;
}

bool Person::fail(String^ message)
{
    validationError = message;
    return false;
}

bool Person::isValidEmail(String^ email)
{
    return !String::IsNullOrWhiteSpace(email) && Regex::IsMatch(email->Trim(), "^[^@\\s]+@[^@\\s]+\\.[^@\\s]+$");
}

bool Person::validate()
{
    validationError = nullptr;
    if (String::IsNullOrWhiteSpace(FirstName))
        return fail("First name is required.");
    if (String::IsNullOrWhiteSpace(LastName))
        return fail("Last name is required.");
    if (!isValidEmail(Email))
        return fail("A valid email address is required (e.g. name@example.com).");
    if (DateOfBirth.HasValue && DateOfBirth.Value > DateTime::Today)
        return fail("Date of birth cannot be in the future.");
    if (!String::IsNullOrWhiteSpace(Phone) && !Regex::IsMatch(Phone, "^[+0-9 ()-]{7,25}$"))
        return fail("Phone number may only contain digits, spaces, +, - and brackets.");
    return true;
}

void Person::line(StringBuilder^ out, String^ label, String^ value)
{
    out->AppendLine(label->PadRight(24) + (String::IsNullOrWhiteSpace(value) ? "-" : value));
}

void Person::displayProfile(StringBuilder^ out)
{
    line(out, "Name", getFullName());
    line(out, "Role", EnumText::toText(getRole()));
    line(out, "Gender", EnumText::toText(PersonGender));
    line(out, "Date of birth",
         DateOfBirth.HasValue ? DateOfBirth.Value.ToString("dd MMM yyyy") + "  (age " + getAge().ToString() + ")" : "");
    line(out, "Nationality", Nationality);
    line(out, "Email", Email);
    line(out, "Phone", Phone);
    line(out, "Address", HomeAddress->toString());
}
} // namespace UARMS
