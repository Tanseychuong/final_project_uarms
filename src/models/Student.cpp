#include "models/Student.h"
#include "data/DatabaseManager.h"
#include "data/Repositories.h"
#include "services/GpaCalculator.h"

using namespace System;
using namespace System::Text;
using namespace System::Collections::Generic;

namespace UARMS
{
Student::Student()
{
    StudentGuardian = gcnew Guardian();
    Status = StudentStatus::Active;
    CurrentLevel = 100;
    AdmissionYear = DateTime::Today.Year;
}

bool Student::validate()
{
    if (!Person::validate())
        return false;
    if (String::IsNullOrWhiteSpace(StudentId))
        return fail("Index number is required (e.g. 2026-0001).");
    if (EnrolledProgramme == nullptr || EnrolledProgramme->ProgrammeId == 0)
        return fail("Choose the programme the student is admitted to.");
    if (AdmissionYear < 1990 || AdmissionYear > DateTime::Today.Year + 1)
        return fail("Admission year is not valid.");
    if (ExpectedGraduationYear != 0 && ExpectedGraduationYear < AdmissionYear)
        return fail("Expected graduation year cannot be before the admission year.");
    if (CurrentLevel < 100 || CurrentLevel > 900 || CurrentLevel % 100 != 0)
        return fail("Level must be 100, 200, 300 or 400.");
    return true;
}

void Student::displayProfile(StringBuilder^ out)
{
    Person::displayProfile(out); // the shared Person part first
    out->AppendLine();
    line(out, "Index number", StudentId);
    line(out, "Programme", EnrolledProgramme == nullptr ? "" : EnrolledProgramme->getDisplayName());
    line(out, "Level", CurrentLevel.ToString());
    line(out, "Status", EnumText::toText(Status));
    line(out, "Admitted", AdmissionYear.ToString());
    line(out, "Expected graduation", ExpectedGraduationYear > 0 ? ExpectedGraduationYear.ToString() : "");
    line(out, "Entry qualification", EntryQualification);
    line(out, "Previous school", PreviousSchool);
    line(out, "Sponsorship", Sponsorship);
    line(out, "Guardian", StudentGuardian->toString());
}

List<Enrollment^>^ Student::getEnrollments(Semester^ semester)
{
    return (gcnew EnrollmentRepository())->getByStudent(PersonId, semester == nullptr ? 0 : semester->SemesterId);
}

double Student::calculateCgpa()
{
    return GpaCalculator::cgpa(this);
}

double Student::getEarnedCredits()
{
    double credits = 0;
    for each (TranscriptLine^ l in GpaCalculator::transcriptLines(PersonId))
        if (l->GradePoint > 0)
            credits += l->Credits;
    return credits;
}

double Student::getFeeBalance()
{
    Object^ v = DatabaseManager::getInstance()->scalar(
        "SELECT COALESCE(SUM(billed - paid), 0) FROM v_fee_balance WHERE student_id = @p0", PersonId);
    return v == nullptr ? 0.0 : Convert::ToDouble(v);
}

bool Student::isEligibleToGraduate()
{
    if (Status != StudentStatus::Active && Status != StudentStatus::Graduated)
        return false;
    double required = EnrolledProgramme == nullptr ? 0 : EnrolledProgramme->RequiredCredits;
    if (required <= 0 && EnrolledProgramme != nullptr)
        required = (gcnew ProgrammeRepository())->getById(EnrolledProgramme->ProgrammeId)->RequiredCredits;
    return getEarnedCredits() >= required;
}
} // namespace UARMS
