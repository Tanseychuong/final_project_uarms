#pragma once
// =============================================================================
// Grade, GradeBand and GradingScale (Figure 5). An Enrollment owns 0..1
// Grade. The letter and grade point always come from the grading scale
// (the triggers on the grades table apply the same rule inside MySQL).
// =============================================================================

namespace UARMS
{
ref class UserAccount;
ref class Enrollment;

/// One row of the grading_scale table, e.g. B+ = 75..79.99 = 3.5 points.
public ref class GradeBand
{
  public:
    property System::String^ Letter;
    property double MinScore;
    property double MaxScore;
    property double GradePoint;
};

/// The grading scale, loaded once from grading_scale and shared (static).
public ref class GradingScale abstract sealed
{
  public:
    /// The band containing score (0..100).
    static GradeBand^ lookup(double score);
    static System::Collections::Generic::List<GradeBand^>^ getBands();
    /// Forces the next lookup to re-read the table.
    static void reload() { bands = nullptr; }

  private:
    static System::Collections::Generic::List<GradeBand^>^ bands = nullptr;
};

public ref class Grade
{
  public:
    property int GradeId;
    property int EnrollmentId;
    property double Score;
    property System::String^ Letter;
    property double GradePoint;
    property UserAccount^ EnteredBy;
    property System::Nullable<System::DateTime> EnteredAt;

    /// Validates 0..100, rounds to 2 decimals and sets Letter and GradePoint from the scale.
    void setScore(double score);

    /// Enters or changes the grade of a Registered enrollment (UC09). Allowed for the
    /// offering's lecturer and the Registry; the grade triggers write the audit entry (UC26).
    static Grade^ record(Enrollment^ enrollment, double score);
    /// Removes a grade entered by mistake (lecturer of the offering or Registry).
    static void removeFor(Enrollment^ enrollment);

    /// Grades compare by score (used to sort class lists).
    static bool operator<(Grade^ a, Grade^ b) { return a->Score < b->Score; }
    static bool operator>(Grade^ a, Grade^ b) { return b < a; }

    virtual System::String^ ToString() override { return Score.ToString("0.00") + " (" + Letter + ")"; }
};
} // namespace UARMS
