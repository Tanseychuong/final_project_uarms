// Implementation of UserAccount, AdminStaff, FeeItem and FeePayment.
#include "models/AdminStaff.h"
#include "models/Fees.h"
#include "models/UserAccount.h"
#include "core/Exceptions.h"
#include "data/Repositories.h"
#include "reports/Reports.h"
#include "services/AuthService.h"

using namespace System;
using namespace System::Text;
using namespace System::Security::Cryptography;

namespace UARMS
{
// =============================================================================
// UserAccount
// =============================================================================
String^ UserAccount::hash(String^ salt, String^ plain)
{
    array<Byte>^ digest = SHA256::Create()->ComputeHash(Encoding::UTF8->GetBytes(salt + plain));
    auto hex = gcnew StringBuilder(64);
    for each (Byte b in digest)
        hex->Append(b.ToString("x2"));
    return hex->ToString();
}

String^ UserAccount::makeSalt()
{
    array<Byte>^ bytes = gcnew array<Byte>(16);
    RandomNumberGenerator::Create()->GetBytes(bytes);
    auto hex = gcnew StringBuilder(32);
    for each (Byte b in bytes)
        hex->Append(b.ToString("x2"));
    return hex->ToString();
}

void UserAccount::checkStrength(String^ plain)
{
    bool letter = false, digit = false;
    if (plain != nullptr)
        for each (wchar_t c in plain)
        {
            letter = letter || Char::IsLetter(c);
            digit = digit || Char::IsDigit(c);
        }
    if (plain == nullptr || plain->Length < 6 || !letter || !digit)
        throw gcnew ValidationException("A password needs at least 6 characters, including a letter and a digit.");
}

bool UserAccount::verifyPassword(String^ plain)
{
    if (plain == nullptr || String::IsNullOrEmpty(PasswordSalt))
        return false;
    return String::Equals(hash(PasswordSalt, plain), PasswordHash, StringComparison::OrdinalIgnoreCase);
}

void UserAccount::setPassword(String^ plain)
{
    checkStrength(plain);
    PasswordSalt = makeSalt(); // a new salt on every change
    PasswordHash = hash(PasswordSalt, plain);
}

void UserAccount::recordFailedAttempt()
{
    FailedAttempts = FailedAttempts + 1;
    if (FailedAttempts >= MaxFailedAttempts)
        deactivate();
}

// =============================================================================
// AdminStaff
// =============================================================================
AdminStaff::AdminStaff()
{
    Unit = AdminUnit::Registry;
    IsActive = true;
}

bool AdminStaff::validate()
{
    if (!Person::validate())
        return false;
    if (String::IsNullOrWhiteSpace(StaffId))
        return fail("Staff ID is required (e.g. ADM-004).");
    if (DateEmployed.HasValue && DateEmployed.Value > DateTime::Today)
        return fail("Date employed cannot be in the future.");
    return true;
}

void AdminStaff::displayProfile(StringBuilder^ out)
{
    Person::displayProfile(out);
    out->AppendLine();
    line(out, "Staff ID", StaffId);
    line(out, "Job title", JobTitle);
    line(out, "Unit", EnumText::toText(Unit));
    line(out, "Date employed", DateEmployed.HasValue ? DateEmployed.Value.ToString("dd MMM yyyy") : "");
    line(out, "Highest qualification", HighestQualification);
}

void AdminStaff::captureStudent(Student^ student)
{
    AuthService::getInstance()->demand(Permission::ManageStudents, student);
    auto repo = gcnew StudentRepository();
    auto audit = gcnew AuditRepository();
    if (student->PersonId == 0)
    {
        repo->create(student);
        audit->log("CREATE", "students", student->PersonId, nullptr, student->ToString());
    }
    else
    {
        Student^ before = repo->getById(student->PersonId);
        repo->update(student);
        String^ old = before == nullptr ? nullptr : before->ToString() + " [" + EnumText::toText(before->Status) + "]";
        audit->log("UPDATE", "students", student->PersonId, old,
                   student->ToString() + " [" + EnumText::toText(student->Status) + "]");
    }
}

void AdminStaff::recordPayment(FeePayment^ payment)
{
    AuthService::getInstance()->demand(Permission::RecordPayment, payment);
    payment->RecordedBy = AuthService::getInstance()->currentUser();
    if (!payment->validate())
        throw gcnew ValidationException(payment->getValidationError());
    (gcnew FeePaymentRepository())->create(payment);
    (gcnew AuditRepository())->log("CREATE", "fee_payments", payment->PaymentId, nullptr,
                                   payment->ReceiptNo + " " + payment->Payer->StudentId + " GHS " +
                                       payment->Amount.ToString("N2"));
}

TranscriptReport^ AdminStaff::generateTranscript(Student^ student)
{
    AuthService::getInstance()->demand(Permission::GenerateTranscript, student);
    auto report = gcnew TranscriptReport(student);
    report->generate();
    return report;
}

GraduatingListReport^ AdminStaff::generateGraduatingList(int year, Programme^ programme)
{
    AuthService::getInstance()->demand(Permission::GenerateGraduatingList, programme);
    auto report = gcnew GraduatingListReport(year, programme);
    report->generate();
    return report;
}

// =============================================================================
// FeeItem and FeePayment
// =============================================================================
bool FeeItem::validate(String^% error)
{
    if (ForProgramme == nullptr || ForProgramme->ProgrammeId == 0)
        error = "Choose the programme billed.";
    else if (ForSemester == nullptr || ForSemester->SemesterId == 0)
        error = "Choose the semester.";
    else if (String::IsNullOrWhiteSpace(Description))
        error = "Describe the fee (e.g. Tuition).";
    else if (Amount < Decimal::Zero)
        error = "The amount cannot be negative.";
    else
        return true;
    return false;
}

bool FeePayment::validate()
{
    validationError = nullptr;
    if (Payer == nullptr || Payer->PersonId == 0)
        validationError = "Choose the student who paid.";
    else if (ForSemester == nullptr || ForSemester->SemesterId == 0)
        validationError = "Choose the semester the payment is for.";
    else if (Amount <= Decimal::Zero)
        validationError = "The amount must be above zero.";
    else if (String::IsNullOrWhiteSpace(ReceiptNo))
        validationError = "Enter the receipt or bank reference number.";
    else if (PaymentDate.Date > DateTime::Today)
        validationError = "The payment date cannot be in the future.";
    return validationError == nullptr;
}
} // namespace UARMS
