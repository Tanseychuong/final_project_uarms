#pragma once
// =============================================================================
// FeeItem and FeePayment (Figure 5). A programme is billed fee items each
// semester; a student pays fee payments, recorded by a Registry user.
// =============================================================================
#include "core/Enums.h"

namespace UARMS
{
ref class Programme;
ref class Semester;
ref class Student;
ref class UserAccount;

public ref class FeeItem
{
  public:
    property int FeeItemId;
    property Programme^ ForProgramme;
    property Semester^ ForSemester;
    property System::String^ Description;
    property System::Decimal Amount;

    System::Decimal getAmount() { return Amount; }
    bool validate(System::String^% error);
};

public ref class FeePayment
{
  public:
    property int PaymentId;
    property Student^ Payer;
    property Semester^ ForSemester;
    property System::Decimal Amount;
    property System::DateTime PaymentDate;
    property PaymentMethod Method;
    property System::String^ ReceiptNo;
    property UserAccount^ RecordedBy;

    FeePayment() { PaymentDate = System::DateTime::Today; Method = PaymentMethod::Bank; }
    /// Amount above zero, a receipt number, a student and a semester, not dated in the future.
    bool validate();
    System::String^ getValidationError() { return validationError; }

  private:
    System::String^ validationError;
};
} // namespace UARMS
