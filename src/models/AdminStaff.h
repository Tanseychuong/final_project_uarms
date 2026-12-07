#pragma once
// =============================================================================
// AdminStaff (Figure 4): Registry staff. Captures student records, records
// fee payments and generates transcripts and the graduating list.
// =============================================================================
#include "models/Person.h"

namespace UARMS
{
ref class Student;
ref class Programme;
ref class FeePayment;
ref class TranscriptReport;
ref class GraduatingListReport;

public ref class AdminStaff : public Person
{
  public:
    AdminStaff();

    property System::String^ StaffId; ///< e.g. ADM-001
    property System::String^ JobTitle;
    property AdminUnit Unit;
    property System::Nullable<System::DateTime> DateEmployed;
    property System::String^ HighestQualification;
    property bool IsActive;

    virtual Role getRole() override { return Role::Admin; }
    virtual bool validate() override;
    virtual void displayProfile(System::Text::StringBuilder^ out) override;

    /// Saves a new student from the admission form, or updates an existing one (UC13).
    void captureStudent(Student^ student);
    /// Records a fee payment (UC18).
    void recordPayment(FeePayment^ payment);
    /// Builds a student's transcript (UC19).
    TranscriptReport^ generateTranscript(Student^ student);
    /// Builds the graduating list; year 0 / programme nullptr = all (UC20).
    GraduatingListReport^ generateGraduatingList(int year, Programme^ programme);
};
} // namespace UARMS
