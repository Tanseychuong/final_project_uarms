#pragma once
// =============================================================================
// GpaCalculator (Figure 6): GPA rules in one place, used by Student,
// TranscriptReport and GraduatingListReport (UC24, UC27).
//   GPA = sum(credits x grade point) / sum(credits) over graded courses.
// =============================================================================

namespace UARMS
{
ref class Student;
ref class Semester;

/// One graded course attempt, as read from the v_transcript view.
public ref class TranscriptLine
{
  public:
    property int SemesterId;
    property System::String^ SemesterLabel;
    property System::String^ CourseCode;
    property System::String^ CourseTitle;
    property double Credits;
    property double Score;
    property System::String^ Letter;
    property double GradePoint;
    double qualityPoints() { return Credits * GradePoint; }
};

public ref class GpaCalculator abstract sealed
{
  public:
    static double semesterGpa(Student^ student, Semester^ semester);
    static double cgpa(Student^ student);
    /// "First Class", "Second Class Upper", ... or "" below a pass (from degree_classes).
    static System::String^ classOfDegree(double cgpa);

    /// All graded courses of a student, oldest semester first.
    static System::Collections::Generic::List<TranscriptLine^>^ transcriptLines(int studentId);
    /// GPA of a set of lines (0 if empty), rounded to 2 decimals.
    static double gpaOf(System::Collections::Generic::IEnumerable<TranscriptLine^>^ lines);
};
} // namespace UARMS
