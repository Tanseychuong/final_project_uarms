#include "reports/Reports.h"
#include "core/Exceptions.h"
#include "data/AppSettings.h"
#include "data/DatabaseManager.h"
#include "data/Repositories.h"
#include "reports/PdfDocument.h"
#include "services/AuthService.h"
#include "services/GpaCalculator.h"

using namespace System;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Drawing::Printing;
using namespace System::IO;
using namespace System::Text;
using namespace System::Globalization;
using namespace System::Collections::Generic;

namespace UARMS
{
// =============================================================================
// ReportGenerator
// =============================================================================
ReportGenerator::ReportGenerator(String^ title)
{
    Title = title;
    headerLines = gcnew List<String^>();
    footerLines = gcnew List<String^>();
    rows = gcnew List<array<String^>^>();
    columns = gcnew array<String^>(0);
}

void ReportGenerator::begin()
{
    headerLines->Clear();
    footerLines->Clear();
    rows->Clear();
    columns = gcnew array<String^>(0);
    GeneratedBy = AuthService::getInstance()->currentUser();
    GeneratedAt = DateTime::Now;
}

void ReportGenerator::setColumns(... array<String^>^ names)
{
    columns = names;
}

void ReportGenerator::addRow(... array<String^>^ cells)
{
    rows->Add(cells);
}

void ReportGenerator::addSeparator()
{
    rows->Add(nullptr);
}

String^ ReportGenerator::fixed(double v, int decimals)
{
    return v.ToString("F" + decimals.ToString(), CultureInfo::InvariantCulture);
}

String^ ReportGenerator::exportFilter()
{
    return "Text file (*.txt)|*.txt|CSV for Excel (*.csv)|*.csv";
}

String^ ReportGenerator::toText()
{
    // Column widths = longest cell in each column.
    auto widths = gcnew array<int>(columns->Length);
    for (int c = 0; c < columns->Length; ++c)
        widths[c] = columns[c]->Length;
    for each (array<String^>^ row in rows)
        if (row != nullptr)
            for (int c = 0; c < row->Length && c < widths->Length; ++c)
                widths[c] = Math::Max(widths[c], row[c] == nullptr ? 0 : row[c]->Length);
    int total = 0;
    for each (int w in widths)
        total += w + 2;

    String^ rule = gcnew String('=', Math::Max(72, total));
    auto out = gcnew StringBuilder();
    out->AppendLine(rule);
    String^ institution = AppSettings::institutionName();
    out->AppendLine("  " + (institution->Length > 0 ? institution->ToUpperInvariant() + " - " : "") + Title);
    String^ by = GeneratedBy == nullptr ? "UARMS" : GeneratedBy->Username;
    out->AppendLine("  Generated " + GeneratedAt.ToString("yyyy-MM-dd HH:mm") + " by " + by);
    out->AppendLine(rule);
    for each (String^ l in headerLines)
        out->AppendLine("  " + l);
    if (headerLines->Count > 0)
        out->AppendLine();

    auto formatRow = gcnew StringBuilder();
    for (int c = 0; c < columns->Length; ++c)
        formatRow->Append(columns[c]->PadRight(widths[c] + 2));
    out->AppendLine(formatRow->ToString()->TrimEnd());
    out->AppendLine(gcnew String('-', total));
    for each (array<String^>^ row in rows)
    {
        if (row == nullptr)
        {
            out->AppendLine(gcnew String('-', total));
            continue;
        }
        formatRow->Clear();
        for (int c = 0; c < columns->Length; ++c)
            formatRow->Append((c < row->Length && row[c] != nullptr ? row[c] : "")->PadRight(widths[c] + 2));
        out->AppendLine(formatRow->ToString()->TrimEnd());
    }
    if (rows->Count == 0)
        out->AppendLine("  (no records)");
    if (footerLines->Count > 0)
        out->AppendLine();
    for each (String^ l in footerLines)
        out->AppendLine("  " + l);
    out->AppendLine(rule);
    return out->ToString();
}

DataTable^ ReportGenerator::toTable()
{
    auto t = gcnew DataTable();
    for each (String^ c in columns)
        t->Columns->Add(t->Columns->Contains(c) ? c + " " : c);
    for each (array<String^>^ row in rows)
        if (row != nullptr)
        {
            array<Object^>^ values = gcnew array<Object^>(columns->Length);
            for (int c = 0; c < columns->Length; ++c)
                values[c] = c < row->Length ? row[c] : "";
            t->Rows->Add(values);
        }
    return t;
}

void ReportGenerator::exportToFile(String^ path)
{
    String^ folder = Path::GetDirectoryName(Path::GetFullPath(path));
    if (!String::IsNullOrEmpty(folder))
        Directory::CreateDirectory(folder);

    if (Path::GetExtension(path)->ToLowerInvariant() == ".csv")
    {
        auto csv = gcnew StringBuilder();
        csv->AppendLine("\"" + Title + "\"");
        for each (String^ l in headerLines)
            csv->AppendLine("\"" + l->Replace("\"", "\"\"") + "\"");
        auto cells = gcnew List<String^>();
        for each (String^ c in columns)
            cells->Add("\"" + c->Replace("\"", "\"\"") + "\"");
        csv->AppendLine(String::Join(",", cells));
        for each (array<String^>^ row in rows)
        {
            if (row == nullptr)
                continue;
            cells->Clear();
            for each (String^ c in row)
                cells->Add("\"" + (c == nullptr ? "" : c->Replace("\"", "\"\"")) + "\"");
            csv->AppendLine(String::Join(",", cells));
        }
        for each (String^ l in footerLines)
            csv->AppendLine("\"" + l->Replace("\"", "\"\"") + "\"");
        File::WriteAllText(path, csv->ToString(), Encoding::UTF8);
    }
    else
    {
        File::WriteAllText(path, toText(), Encoding::UTF8);
    }
}

void ReportGenerator::print()
{
    printLines = toText()->Replace("\r", "")->Split('\n');
    printIndex = 0;
    auto doc = gcnew PrintDocument();
    doc->DocumentName = Title;
    doc->PrintPage += gcnew PrintPageEventHandler(this, &ReportGenerator::onPrintPage);
    auto preview = gcnew System::Windows::Forms::PrintPreviewDialog();
    preview->Document = doc;
    preview->Width = 900;
    preview->Height = 700;
    preview->ShowDialog();
}

void ReportGenerator::onPrintPage(Object^, PrintPageEventArgs^ e)
{
    auto font = gcnew Font("Consolas", 8.5f);
    float lineHeight = font->GetHeight(e->Graphics);
    float y = (float)e->MarginBounds.Top;
    while (printIndex < printLines->Length && y + lineHeight <= e->MarginBounds.Bottom)
    {
        e->Graphics->DrawString(printLines[printIndex++], font, Brushes::Black, (float)e->MarginBounds.Left, y);
        y += lineHeight;
    }
    e->HasMorePages = printIndex < printLines->Length;
    if (!e->HasMorePages)
        printIndex = 0; // ready for the real print after the preview
}

// =============================================================================
// TranscriptReport
// =============================================================================
TranscriptReport::TranscriptReport(Student^ s) : ReportGenerator("ACADEMIC TRANSCRIPT"), student(s)
{
    inProgress = gcnew List<String^>();
}

String^ TranscriptReport::suggestedFileName()
{
    return "transcript_" + student->StudentId;
}

String^ TranscriptReport::exportFilter()
{
    auto auth = AuthService::getInstance();
    if (auth->can(Permission::GenerateTranscript, student) || auth->can(Permission::ViewGrades, student))
        return "Transcript PDF (*.pdf)|*.pdf|" + ReportGenerator::exportFilter();
    return ReportGenerator::exportFilter();
}

void TranscriptReport::generate()
{
    AuthService::getInstance()->demand(Permission::ViewGrades, student);
    begin();
    student = (gcnew StudentRepository())->getById(student->PersonId); // fresh copy
    Programme^ programme = (gcnew ProgrammeRepository())->getById(student->EnrolledProgramme->ProgrammeId);
    programmeName = programme->getDisplayName();
    departmentName = programme->OwningDepartment->Name;
    requiredCredits = programme->RequiredCredits;

    List<TranscriptLine^>^ lines = GpaCalculator::transcriptLines(student->PersonId);
    cgpa = GpaCalculator::gpaOf(lines);
    creditsEarned = student->getEarnedCredits();
    degreeClass = GpaCalculator::classOfDegree(cgpa);

    headerLines->Add("Name        : " + student->getFullName());
    headerLines->Add("Index No.   : " + student->StudentId);
    headerLines->Add("Programme   : " + programmeName);
    headerLines->Add("Admitted    : " + student->AdmissionYear.ToString() + "      Status: " +
                     EnumText::toText(student->Status));

    setColumns("Semester", "Code", "Course title", "Credits", "Score", "Grade", "Points");
    // Group lines by semester (they arrive oldest first) and print a GPA per semester.
    int i = 0;
    while (i < lines->Count)
    {
        int semesterId = lines[i]->SemesterId;
        auto semesterLines = gcnew List<TranscriptLine^>();
        for (; i < lines->Count && lines[i]->SemesterId == semesterId; ++i)
        {
            TranscriptLine^ l = lines[i];
            semesterLines->Add(l);
            addRow(l->SemesterLabel, l->CourseCode, l->CourseTitle, fixed(l->Credits, 1), fixed(l->Score, 1), l->Letter,
                   fixed(l->qualityPoints(), 2));
        }
        addRow("", "", "Semester GPA", "", "", "", fixed(GpaCalculator::gpaOf(semesterLines), 2));
        addSeparator();
    }

    inProgress->Clear();
    for each (Enrollment^ e in student->getEnrollments(nullptr))
        if (e->Status == EnrollmentStatus::Registered && !e->isGraded())
            inProgress->Add(e->Offering->OfferedCourse->Code + " (" + e->Offering->OfferingSemester->getLabel() + ")");

    footerLines->Add("Credits earned    : " + fixed(creditsEarned, 1) + " of " + fixed(requiredCredits, 1) + " required");
    footerLines->Add("Cumulative GPA    : " + fixed(cgpa, 2));
    if (lines->Count > 0)
        footerLines->Add((creditsEarned >= requiredCredits ? "Degree class      : " : "Current standing  : ") +
                         (String::IsNullOrEmpty(degreeClass) ? "Below pass" : degreeClass));
    if (inProgress->Count > 0)
        footerLines->Add("In progress       : " + String::Join(", ", inProgress));
}

void TranscriptReport::exportToFile(String^ path)
{
    if (Path::GetExtension(path)->ToLowerInvariant() != ".pdf")
    {
        ReportGenerator::exportToFile(path);
        return;
    }
    // The Registry may export any student's transcript; a student may export their own.
    auto auth = AuthService::getInstance();
    if (!auth->can(Permission::ViewGrades, student))
        auth->demand(Permission::GenerateTranscript, student);
    writePdf(path);
    (gcnew AuditRepository())->log("EXPORT", "students", student->PersonId, nullptr,
                                   "PDF transcript " + student->StudentId);
}

void TranscriptReport::writePdf(String^ path)
{
    const double left = 50, right = PdfDocument::PageWidth - 50, top = PdfDocument::PageHeight - 50;
    const double bottom = 70, rowH = 14, mid = PdfDocument::PageWidth / 2;
    const double colCode = left + 4, colTitle = left + 70, colCredits = left + 330, colScore = left + 385;
    const double colGrade = left + 405, colPoints = right - 4;

    auto pdf = gcnew PdfDocument("Academic Transcript - " + student->getFullName());
    pdf->newPage();
    double y = top;

    // Letterhead
    pdf->textCenter(mid, y, AppSettings::institutionName()->ToUpperInvariant(), 18, true);
    y -= 16;
    pdf->textCenter(mid, y, "Office of the Registrar", 10, false);
    y -= 22;
    pdf->textCenter(mid, y, "ACADEMIC TRANSCRIPT", 14, true);
    y -= 10;
    pdf->line(left, y, right, y, 1.2);
    y -= 20;

    // Student details in two columns
    double col2 = mid + 10;
    array<String^>^ labels = {"Name", "Index number", "Programme", "Expected grad.", "Department", "",
                              "Date of birth", "Nationality", "Admitted", "Status"};
    array<String^>^ values = {student->getFullName(), student->StudentId, programmeName,
                              student->ExpectedGraduationYear > 0 ? student->ExpectedGraduationYear.ToString() : "-",
                              departmentName, "",
                              student->DateOfBirth.HasValue ? student->DateOfBirth.Value.ToString("dd MMM yyyy") : "-",
                              student->Nationality, student->AdmissionYear.ToString(), EnumText::toText(student->Status)};
    for (int k = 0; k < labels->Length; k += 2)
    {
        pdf->text(left, y, labels[k], 9, true);
        pdf->text(left + 82, y, PdfDocument::fit(String::IsNullOrEmpty(values[k]) ? "-" : values[k], 172, 9, false), 9, false);
        if (labels[k + 1]->Length > 0)
        {
            pdf->text(col2, y, labels[k + 1], 9, true);
            pdf->text(col2 + 82, y, String::IsNullOrEmpty(values[k + 1]) ? "-" : values[k + 1], 9, false);
        }
        y -= rowH;
    }
    y += 4;
    pdf->line(left, y, right, y, 0.5);
    y -= 22;

    // Course table, one block per semester (rows come from generate())
    String^ name = student->getFullName();
    String^ index = student->StudentId;
    if (isEmpty())
    {
        pdf->text(left, y, "No graded courses on record yet.", 10, false);
        y -= 24;
    }
    String^ currentSemester = nullptr;
    for each (array<String^>^ row in rows)
    {
        if (row == nullptr)
            continue;
        bool gpaRow = row[2] == "Semester GPA";
        if (!gpaRow && row[0] != currentSemester)
        {
            currentSemester = row[0];
            if (y - rowH * 5 < bottom)
            {
                pdf->newPage();
                y = top;
                pdf->text(left, y, name + "  (" + index + ") - continued", 9, true);
                y -= 22;
            }
            pdf->text(left, y, currentSemester, 11, true);
            y -= rowH + 2;
            pdf->fillRect(left, y - 4, right - left, rowH + 2, 0.85);
            pdf->text(colCode, y, "Code", 9, true);
            pdf->text(colTitle, y, "Course title", 9, true);
            pdf->textRight(colCredits, y, "Credits", 9, true);
            pdf->textRight(colScore, y, "Score", 9, true);
            pdf->text(colGrade, y, "Grade", 9, true);
            pdf->textRight(colPoints, y, "Grade pts", 9, true);
            y -= rowH + 4;
        }
        if (y - rowH < bottom)
        {
            pdf->newPage();
            y = top;
            pdf->text(left, y, name + "  (" + index + ") - continued", 9, true);
            y -= 22;
        }
        if (gpaRow)
        {
            pdf->line(left, y + 9, right, y + 9, 0.3);
            pdf->textRight(colPoints, y, "Semester GPA: " + row[6], 9, true);
            y -= rowH + 12;
            continue;
        }
        pdf->text(colCode, y, row[1], 9, false);
        pdf->text(colTitle, y, PdfDocument::fit(row[2], colCredits - colTitle - 50, 9, false), 9, false);
        pdf->textRight(colCredits, y, row[3], 9, false);
        pdf->textRight(colScore, y, row[4], 9, false);
        pdf->text(colGrade, y, row[5], 9, false);
        pdf->textRight(colPoints, y, row[6], 9, false);
        y -= rowH;
    }

    // Summary
    if (y - rowH * 8 < bottom)
    {
        pdf->newPage();
        y = top;
    }
    pdf->line(left, y + 6, right, y + 6, 1.0);
    y -= 10;
    pdf->text(left, y, "SUMMARY", 11, true);
    y -= rowH + 2;
    auto summaryLabels = gcnew List<String^>();
    auto summaryValues = gcnew List<String^>();
    summaryLabels->Add("Credits earned");
    summaryValues->Add(fixed(creditsEarned, 1) + " of " + fixed(requiredCredits, 1) + " required");
    summaryLabels->Add("Cumulative GPA (CGPA)");
    summaryValues->Add(fixed(cgpa, 2) + " / 4.00");
    if (!isEmpty())
    {
        summaryLabels->Add(creditsEarned >= requiredCredits ? "Degree class" : "Current standing");
        summaryValues->Add(String::IsNullOrEmpty(degreeClass) ? "Below pass" : degreeClass);
    }
    for (int k = 0; k < inProgress->Count; ++k)
    {
        summaryLabels->Add(k == 0 ? "Courses in progress" : "");
        summaryValues->Add(inProgress[k]);
    }
    for (int k = 0; k < summaryLabels->Count; ++k)
    {
        if (y - rowH < bottom)
        {
            pdf->newPage();
            y = top;
        }
        pdf->text(left, y, summaryLabels[k], 10, true);
        pdf->text(left + 150, y, summaryValues[k], 10, false);
        y -= rowH;
    }

    // Grading key and signatures
    if (y - 90 < bottom)
    {
        pdf->newPage();
        y = top;
    }
    y -= 8;
    pdf->text(left, y,
              "Grading key: A+/A 4.0, B+ 3.5, B 3.0, C+ 2.5, C 2.0, D+ 1.5, D 1.0, E 0.5, F 0.0.  "
              "Grade points = credits x grade point.",
              8, false);
    y -= 50;
    pdf->line(right - 200, y, right, y, 0.5);
    pdf->text(right - 200, y - 12, "Registrar", 9, true);
    pdf->line(left, y, left + 150, y, 0.5);
    pdf->text(left, y - 12, "Date", 9, true);

    // Footer on every page (needs the final page count)
    String^ generated = "Generated " + GeneratedAt.ToString("dd MMMM yyyy, HH:mm") + " by " +
                        (GeneratedBy == nullptr ? "UARMS" : GeneratedBy->Username) + " (UARMS)";
    for (int p = 0; p < pdf->pageCount(); ++p)
    {
        pdf->selectPage(p);
        pdf->line(left, 45, right, 45, 0.3);
        pdf->text(left, 33, generated, 8, false);
        pdf->textRight(right, 33, "Page " + (p + 1).ToString() + " of " + pdf->pageCount().ToString(), 8, false);
    }
    pdf->save(path);
}

// =============================================================================
// GraduatingListReport
// =============================================================================
GraduatingListReport::GraduatingListReport(int y, Programme^ p) : ReportGenerator("GRADUATING LIST"), year(y), programme(p) {}

String^ GraduatingListReport::suggestedFileName()
{
    String^ name = "graduating_list";
    if (year > 0)
        name += "_" + year.ToString();
    if (programme != nullptr)
        name += "_" + programme->Code;
    return name;
}

void GraduatingListReport::generate()
{
    AuthService::getInstance()->demand(Permission::GenerateGraduatingList, programme);
    begin();
    headerLines->Add("Programme: " + (programme == nullptr ? "all programmes" : programme->ToString()));
    headerLines->Add("Year     : " + (year > 0 ? year.ToString() + " (expected graduation)" : "all years"));
    headerLines->Add("Students who have earned their programme's required credits,");
    headerLines->Add("ordered by class of degree and then CGPA (stored procedure sp_graduating_list).");

    DataTable^ t = DatabaseManager::getInstance()->query("CALL sp_graduating_list(@p0, @p1)", year,
                                                         programme == nullptr ? 0 : programme->ProgrammeId);
    setColumns("#", "Index No.", "Name", "Programme", "Credits", "CGPA", "Class of degree");
    auto perClass = gcnew SortedDictionary<String^, int>();
    int n = 0;
    for each (DataRow^ r in t->Rows)
    {
        double cg = Db::toDouble(r, "cgpa");
        String^ cls = GpaCalculator::classOfDegree(cg); // UC27: determine class of degree
        addRow((++n).ToString(), Db::text(r, "index_number"), Db::text(r, "student_name"), Db::text(r, "programme_code"),
               fixed(Db::toDouble(r, "credits_earned"), 1), fixed(cg, 2), cls);
        int count = 0;
        perClass->TryGetValue(cls, count);
        perClass[cls] = count + 1;
    }
    footerLines->Add("Total qualified: " + n.ToString());
    for each (KeyValuePair<String^, int> kv in perClass)
        footerLines->Add("  " + kv.Key + ": " + kv.Value.ToString());
}

// =============================================================================
// FeeBalanceReport
// =============================================================================
FeeBalanceReport::FeeBalanceReport(Semester^ s, bool owing) : ReportGenerator("FEE BALANCE REPORT"), semester(s), outstandingOnly(owing) {}

String^ FeeBalanceReport::suggestedFileName()
{
    return "fees_" + semester->getLabel()->Replace("/", "-")->Replace(" ", "_");
}

void FeeBalanceReport::generate()
{
    AuthService::getInstance()->demand(Permission::RecordPayment, nullptr); // finance data: Registry only
    begin();
    headerLines->Add("Semester: " + semester->getLabel());
    headerLines->Add(outstandingOnly ? "Showing Active students who still owe money." : "Showing all Active students.");

    String^ sql = "SELECT fb.index_number, fb.student_name, p.code, fb.billed, fb.paid, fb.billed - fb.paid AS balance "
                  "FROM v_fee_balance fb JOIN programmes p ON p.programme_id = fb.programme_id "
                  "WHERE fb.semester_id = @p0 AND fb.status = 'Active'";
    if (outstandingOnly)
        sql += " AND fb.billed - fb.paid > 0";
    sql += " ORDER BY fb.index_number";

    setColumns("Index No.", "Name", "Programme", "Billed", "Paid", "Balance");
    double billed = 0, paid = 0;
    for each (DataRow^ r in DatabaseManager::getInstance()->query(sql, semester->SemesterId)->Rows)
    {
        billed += Db::toDouble(r, "billed");
        paid += Db::toDouble(r, "paid");
        addRow(Db::text(r, "index_number"), Db::text(r, "student_name"), Db::text(r, "code"),
               Db::toDouble(r, "billed").ToString("N2"), Db::toDouble(r, "paid").ToString("N2"),
               Db::toDouble(r, "balance").ToString("N2"));
    }
    footerLines->Add("Total billed      : GHS " + billed.ToString("N2"));
    footerLines->Add("Total paid        : GHS " + paid.ToString("N2"));
    footerLines->Add("Total outstanding : GHS " + (billed - paid).ToString("N2"));
}

// =============================================================================
// ClassListReport
// =============================================================================
ClassListReport::ClassListReport(CourseOffering^ o) : ReportGenerator("CLASS LIST"), offering(o) {}

String^ ClassListReport::suggestedFileName()
{
    return "class_list_" + offering->OfferedCourse->Code + "_" + offering->Section + "_" +
           offering->OfferingSemester->getLabel()->Replace("/", "-")->Replace(" ", "_");
}

void ClassListReport::generate()
{
    AuthService::getInstance()->demand(Permission::ViewClassList, offering);
    begin();
    offering = (gcnew CourseOfferingRepository())->getById(offering->OfferingId);
    headerLines->Add("Course   : " + offering->OfferedCourse->Code + " - " + offering->OfferedCourse->Title +
                     " (section " + offering->Section + ")");
    headerLines->Add("Semester : " + offering->OfferingSemester->getLabel());
    headerLines->Add("Lecturer : " + (offering->Lecturer == nullptr ? "(not assigned)" : offering->Lecturer->getFullName()));

    setColumns("Index No.", "Name", "Score", "Grade");
    double total = 0;
    int graded = 0;
    List<Enrollment^>^ list = (gcnew EnrollmentRepository())->getClassList(offering->OfferingId);
    for each (Enrollment^ e in list)
    {
        Grade^ g = e->EnrollmentGrade;
        if (g != nullptr)
        {
            total += g->Score;
            ++graded;
        }
        addRow(e->EnrolledStudent->StudentId, e->EnrolledStudent->getFullName(), g == nullptr ? "" : fixed(g->Score, 2),
               g == nullptr ? "" : g->Letter);
    }
    footerLines->Add("Registered: " + list->Count.ToString() + " of " + offering->Capacity.ToString() +
                     "   Graded: " + graded.ToString());
    if (graded > 0)
        footerLines->Add("Class average: " + fixed(total / graded, 2));
}
} // namespace UARMS
