#include "core/Enums.h"
#include "core/Exceptions.h"

using namespace System;

namespace UARMS
{
array<String^>^ EnumText::genders() { return gcnew array<String^>{"", "Male", "Female"}; }
array<String^>^ EnumText::studentStatuses() { return gcnew array<String^>{"Active", "Suspended", "Withdrawn", "Graduated"}; }
array<String^>^ EnumText::academicRanks()
{
    return gcnew array<String^>{"Lecturer", "Senior Lecturer", "Assistant Professor", "Associate Professor", "Professor"};
}
array<String^>^ EnumText::employmentTypes() { return gcnew array<String^>{"Full-time", "Part-time", "Visiting", "Adjunct"}; }
array<String^>^ EnumText::adminUnits() { return gcnew array<String^>{"Registry", "Finance", "Admissions", "IT"}; }
array<String^>^ EnumText::terms() { return gcnew array<String^>{"Fall", "Spring", "Summer"}; }
array<String^>^ EnumText::enrollmentStatuses()
{
    return gcnew array<String^>{"Pending", "Approved", "Rejected", "Withdrawn", "Registered", "Dropped"};
}
array<String^>^ EnumText::paymentMethods() { return gcnew array<String^>{"Cash", "Bank", "MobileMoney", "Card", "Scholarship"}; }

String^ EnumText::toText(Role v)
{
    switch (v)
    {
    case Role::Student: return "Student";
    case Role::Lecturer: return "Lecturer";
    case Role::HeadOfDepartment: return "Head of Department";
    case Role::Admin: return "Admin";
    case Role::FinanceOfficer: return "Finance Officer";
    case Role::AdmissionsOfficer: return "Admissions Officer";
    default: return "System Administrator";
    }
}
String^ EnumText::toText(Gender v) { return genders()[(int)v]; }
String^ EnumText::toText(StudentStatus v) { return studentStatuses()[(int)v]; }
String^ EnumText::toText(AcademicRank v) { return academicRanks()[(int)v]; }
String^ EnumText::toText(EmploymentType v) { return employmentTypes()[(int)v]; }
String^ EnumText::toText(AdminUnit v) { return adminUnits()[(int)v]; }
String^ EnumText::toText(Term v) { return terms()[(int)v]; }
String^ EnumText::toText(EnrollmentStatus v) { return enrollmentStatuses()[(int)v]; }
String^ EnumText::toText(PaymentMethod v) { return paymentMethods()[(int)v]; }

int EnumText::indexOf(array<String^>^ values, String^ s, String^ what)
{
    if (String::IsNullOrWhiteSpace(s))
        return 0;
    for (int i = 0; i < values->Length; ++i)
        if (String::Equals(values[i], s->Trim(), StringComparison::OrdinalIgnoreCase))
            return i;
    throw gcnew ValidationException("Unknown " + what + ": '" + s + "'.");
}

Gender EnumText::gender(String^ s) { return (Gender)indexOf(genders(), s, "gender"); }
StudentStatus EnumText::studentStatus(String^ s) { return (StudentStatus)indexOf(studentStatuses(), s, "student status"); }
AcademicRank EnumText::academicRank(String^ s) { return (AcademicRank)indexOf(academicRanks(), s, "academic rank"); }
EmploymentType EnumText::employmentType(String^ s) { return (EmploymentType)indexOf(employmentTypes(), s, "employment type"); }
AdminUnit EnumText::adminUnit(String^ s) { return (AdminUnit)indexOf(adminUnits(), s, "unit"); }
Term EnumText::term(String^ s) { return (Term)indexOf(terms(), s, "term"); }
EnrollmentStatus EnumText::enrollmentStatus(String^ s)
{
    return (EnrollmentStatus)indexOf(enrollmentStatuses(), s, "enrollment status");
}
PaymentMethod EnumText::paymentMethod(String^ s) { return (PaymentMethod)indexOf(paymentMethods(), s, "payment method"); }
} // namespace UARMS
