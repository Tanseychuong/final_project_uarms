#pragma once
// =============================================================================
// Student (Figure 4): a Person admitted to a Programme. Fields follow the
// Admission Application form. Inherits from Person; owns a Guardian.
// =============================================================================
#include "models/Person.h"

namespace UARMS
{
ref class Programme;
ref class Semester;
ref class Enrollment;

public ref class Student : public Person
{
  public:
    Student();

    property System::String^ StudentId; ///< index number, e.g. 2026-0001
    property int AdmissionYear;
    property int ExpectedGraduationYear; ///< 0 = not set
    property Programme^ EnrolledProgramme;
    property int CurrentLevel; ///< 100, 200, 300 or 400
    property StudentStatus Status;
    property System::String^ EntryQualification;
    property System::String^ PreviousSchool;
    property System::String^ Sponsorship;
    property Guardian^ StudentGuardian;

    virtual Role getRole() override { return Role::Student; }
    virtual bool validate() override;
    virtual void displayProfile(System::Text::StringBuilder^ out) override;

    /// The student's enrollments (all states); semester nullptr = every semester.
    System::Collections::Generic::List<Enrollment^>^ getEnrollments(Semester^ semester);
    /// Cumulative GPA over all graded courses (GpaCalculator).
    double calculateCgpa();
    /// Credits of graded courses with a grade point above zero.
    double getEarnedCredits();
    /// Billed minus paid over all semesters (negative = credit).
    double getFeeBalance();
    /// Active or graduated, and earned at least the programme's required credits.
    bool isEligibleToGraduate();

    virtual System::String^ ToString() override { return StudentId + " - " + getFullName(); }
};
} // namespace UARMS
