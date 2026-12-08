#pragma once
// =============================================================================
// ReportGenerator (Figure 6) and its subclasses. The base class holds the
// shared layout (title, who generated it and when, header lines, a table and
// footer lines) and the shared outputs (text, print, export). Each subclass
// only implements generate() - the Template Method pattern.
//
//   ReportGenerator <|-- TranscriptReport        (UC19, uses GpaCalculator)
//                   <|-- GraduatingListReport    (UC20, uses GpaCalculator)
//                   <|-- FeeBalanceReport        (fees owed per semester)
//                   <|-- ClassListReport         (students in a course offering)
// =============================================================================

namespace UARMS
{
ref class UserAccount;
ref class Student;
ref class Programme;
ref class Semester;
ref class CourseOffering;

public ref class ReportGenerator abstract
{
  public:
    property System::String^ Title;
    property UserAccount^ GeneratedBy;
    property System::DateTime GeneratedAt;

    /// Fills the report from the database.
    virtual void generate() abstract;
    /// Opens a print preview of the report (from there it can be printed).
    void print();
    /// Writes .txt (as on screen) or .csv (for Excel), chosen by the path's extension.
    virtual void exportToFile(System::String^ path);
    /// A sensible file name, e.g. transcript_2025-0001.txt
    virtual System::String^ suggestedFileName() abstract;
    /// File types the export dialog offers, e.g. "Text (*.txt)|*.txt|CSV (*.csv)|*.csv".
    virtual System::String^ exportFilter();

    /// The whole report as aligned plain text (what the viewer and printer show).
    System::String^ toText();
    /// Just the table, for a DataGridView.
    System::Data::DataTable^ toTable();
    bool isEmpty() { return rows->Count == 0; }

  protected:
    ReportGenerator(System::String^ title);
    /// Clears the previous content and stamps GeneratedBy / GeneratedAt. Call first in generate().
    void begin();
    void setColumns(... array<System::String^>^ names);
    void addRow(... array<System::String^>^ cells);
    void addSeparator();
    static System::String^ fixed(double v, int decimals);

    System::Collections::Generic::List<System::String^>^ headerLines;
    System::Collections::Generic::List<System::String^>^ footerLines;
    array<System::String^>^ columns;
    System::Collections::Generic::List<array<System::String^>^>^ rows; ///< nullptr row = separator line

  private:
    void onPrintPage(System::Object^ sender, System::Drawing::Printing::PrintPageEventArgs^ e);
    array<System::String^>^ printLines;
    int printIndex;
};

public ref class TranscriptReport : public ReportGenerator
{
  public:
    TranscriptReport(Student^ student);
    virtual void generate() override;
    /// Adds .pdf: the Registry for any student, a student for their own transcript.
    virtual void exportToFile(System::String^ path) override;
    virtual System::String^ suggestedFileName() override;
    virtual System::String^ exportFilter() override;

    property double Cgpa { double get() { return cgpa; } }
    property System::String^ DegreeClass { System::String^ get() { return degreeClass; } }

  private:
    void writePdf(System::String^ path);
    Student^ student;
    System::String^ programmeName;
    System::String^ departmentName;
    double requiredCredits;
    double cgpa;
    double creditsEarned;
    System::String^ degreeClass;
    System::Collections::Generic::List<System::String^>^ inProgress;
};

public ref class GraduatingListReport : public ReportGenerator
{
  public:
    /// year 0 = every year; programme nullptr = every programme.
    GraduatingListReport(int year, Programme^ programme);
    virtual void generate() override;
    virtual System::String^ suggestedFileName() override;

  private:
    int year;
    Programme^ programme;
};

public ref class FeeBalanceReport : public ReportGenerator
{
  public:
    FeeBalanceReport(Semester^ semester, bool outstandingOnly);
    virtual void generate() override;
    virtual System::String^ suggestedFileName() override;

  private:
    Semester^ semester;
    bool outstandingOnly;
};

public ref class ClassListReport : public ReportGenerator
{
  public:
    ClassListReport(CourseOffering^ offering);
    virtual void generate() override;
    virtual System::String^ suggestedFileName() override;

  private:
    CourseOffering^ offering;
};
} // namespace UARMS
