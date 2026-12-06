#include "reports/TranscriptPdf.h"

#include "core/Errors.h"
#include "core/TextTable.h"
#include "reports/PdfDocument.h"
#include "reports/Reports.h"
#include "services/AuditService.h"

#include <ctime>
#include <filesystem>

namespace uarms
{

namespace
{
// Page layout (points). PDF y grows upwards from the bottom of the page.
constexpr double kLeft = 50;
constexpr double kRight = PdfDocument::kPageWidth - 50;
constexpr double kTop = PdfDocument::kPageHeight - 50;
constexpr double kBottom = 70; // keep clear of the footer
constexpr double kRow = 14;

// Course table columns
constexpr double kColCode = kLeft + 4;
constexpr double kColTitle = kLeft + 70;
constexpr double kColCreditsRight = kLeft + 365;
constexpr double kColScoreRight = kLeft + 420;
constexpr double kColGrade = kLeft + 440;
constexpr double kColPointsRight = kRight - 4;

std::string nowText()
{
    char buf[32];
    const std::time_t now = std::time(nullptr);
    std::strftime(buf, sizeof buf, "%d %B %Y, %H:%M", std::localtime(&now));
    return buf;
}

/// Draws the column headings of the course table and moves y below them.
void tableHeader(PdfDocument& pdf, double& y)
{
    pdf.fillRect(kLeft, y - 4, kRight - kLeft, kRow + 2, 0.85);
    pdf.text(kColCode, y, "Code", 9, true);
    pdf.text(kColTitle, y, "Course title", 9, true);
    pdf.textRight(kColCreditsRight, y, "Credits", 9, true);
    pdf.textRight(kColScoreRight, y, "Score", 9, true);
    pdf.text(kColGrade, y, "Grade", 9, true);
    pdf.textRight(kColPointsRight, y, "Grade pts", 9, true);
    y -= kRow + 4;
}
} // namespace

TranscriptPdf::TranscriptPdf(Database& db, const Session& actor) : db_(db), actor_(actor)
{
    if (!actor_.isAdmin())
        throw AccessDeniedError("Only the Registry (admin) can generate PDF transcripts.");
}

std::string TranscriptPdf::exportFor(unsigned int studentId, const std::string& folder)
{
    const TranscriptData data = loadTranscript(db_, studentId);

    PdfDocument pdf("Academic Transcript - " + data.student.getFullName());
    draw(pdf, data);

    namespace fs = std::filesystem;
    fs::create_directories(folder);
    std::string stem = "transcript_" + data.student.getStudentNumber();
    for (auto& c : stem)
        if (c == '/' || c == '\\' || c == ':' || c == ' ')
            c = '_';
    const std::string path = (fs::path(folder) / (stem + ".pdf")).string();
    pdf.save(path);

    AuditService(db_).log(actor_.userId, "EXPORT", "students", std::to_string(studentId),
                          "PDF transcript " + data.student.getStudentNumber());
    return path;
}

void TranscriptPdf::draw(PdfDocument& pdf, const TranscriptData& data) const
{
    const Student& s = data.student;
    const Transcript& t = data.transcript;
    const double mid = PdfDocument::kPageWidth / 2;

    pdf.newPage();
    double y = kTop;

    // --- Letterhead -------------------------------------------------------------
    pdf.textCenter(mid, y, "ASHESI UNIVERSITY", 18, true);
    y -= 16;
    pdf.textCenter(mid, y, "Office of the Registrar", 10);
    y -= 22;
    pdf.textCenter(mid, y, "ACADEMIC TRANSCRIPT", 14, true);
    y -= 10;
    pdf.line(kLeft, y, kRight, y, 1.2);
    y -= 20;

    // --- Student details (two columns) ------------------------------------------
    auto field = [&](double x, double yy, const std::string& label, const std::string& value,
                     double maxWidth = 160) {
        pdf.text(x, yy, label, 9, true);
        pdf.text(x + 82, yy, PdfDocument::fit(value.empty() ? "-" : value, maxWidth, 9), 9);
    };
    const double col2 = mid + 10;
    field(kLeft, y, "Name", s.getFullName());
    field(col2, y, "Student number", s.getStudentNumber());
    y -= kRow;
    field(kLeft, y, "Programme", data.programme);
    field(col2, y, "Expected grad.",
          s.getExpectedGradYear() ? std::to_string(s.getExpectedGradYear()) : std::string());
    y -= kRow;
    field(kLeft, y, "Department", data.departmentName, kRight - kLeft - 82);
    y -= kRow;
    field(kLeft, y, "Date of birth", s.getDateOfBirth());
    field(col2, y, "Nationality", s.getNationality());
    y -= kRow;
    field(kLeft, y, "Admitted", std::to_string(s.getAdmissionYear()));
    field(col2, y, "Status", s.getStatus());
    y -= 10;
    pdf.line(kLeft, y, kRight, y);
    y -= 22;

    // --- Courses by semester ----------------------------------------------------
    auto ensureSpace = [&](double needed, bool withHeader) {
        if (y - needed >= kBottom)
            return;
        pdf.newPage();
        y = kTop;
        pdf.text(kLeft, y, s.getFullName() + "  (" + s.getStudentNumber() + ") - continued", 9, true);
        y -= 22;
        if (withHeader)
            tableHeader(pdf, y);
    };

    if (t.empty())
    {
        pdf.text(kLeft, y, "No graded courses on record yet.", 10);
        y -= 24;
    }

    double runningCredits = 0, runningPoints = 0;
    for (const auto& sem : t.semesters())
    {
        ensureSpace(kRow * 5, false);
        pdf.text(kLeft, y, sem, 11, true);
        y -= kRow + 2;
        tableHeader(pdf, y);

        double semCredits = 0;
        for (const auto& e : t.entries())
        {
            if (e.semesterLabel() != sem)
                continue;
            ensureSpace(kRow, true);
            pdf.text(kColCode, y, e.courseCode, 9);
            pdf.text(kColTitle, y, PdfDocument::fit(e.courseTitle, kColCreditsRight - kColTitle - 50, 9), 9);
            pdf.textRight(kColCreditsRight, y, TextTable::fixed(e.credits, 1), 9);
            pdf.textRight(kColScoreRight, y, TextTable::fixed(e.score, 1), 9);
            pdf.text(kColGrade, y, e.letter, 9);
            pdf.textRight(kColPointsRight, y, TextTable::fixed(e.qualityPoints()), 9);
            y -= kRow;
            semCredits += e.credits;
            runningCredits += e.credits;
            runningPoints += e.qualityPoints();
        }
        ensureSpace(kRow + 8, false);
        pdf.line(kLeft, y + 9, kRight, y + 9, 0.3);
        const double runningGpa = runningCredits > 0 ? runningPoints / runningCredits : 0.0;
        pdf.text(kColTitle, y, "Semester credits: " + TextTable::fixed(semCredits, 1), 9, true);
        pdf.textRight(kColPointsRight, y,
                      "Semester GPA: " + TextTable::fixed(t.semesterGpa(sem)) +
                          "     Cumulative GPA: " + TextTable::fixed(runningGpa),
                      9, true);
        y -= kRow + 12;
    }

    // --- Summary ----------------------------------------------------------------
    ensureSpace(kRow * 8, false);
    pdf.line(kLeft, y + 6, kRight, y + 6, 1.0);
    y -= 10;
    pdf.text(kLeft, y, "SUMMARY", 11, true);
    y -= kRow + 2;
    auto summary = [&](const std::string& label, const std::string& value) {
        pdf.text(kLeft, y, label, 10, true);
        pdf.text(kLeft + 150, y, value, 10);
        y -= kRow;
    };
    summary("Credits completed", TextTable::fixed(t.totalCredits(), 1) + " of " +
                                     TextTable::fixed(data.requiredCredits, 1) + " required");
    summary("Cumulative GPA (CGPA)", TextTable::fixed(t.cgpa()) + " / 4.00");
    if (!t.empty())
        summary(t.totalCredits() >= data.requiredCredits ? "Degree class" : "Current standing",
                data.degreeClass.empty() ? "Below pass" : data.degreeClass);
    for (std::size_t i = 0; i < data.inProgress.size(); ++i)
    {
        ensureSpace(kRow, false);
        summary(i == 0 ? "Courses in progress" : "", data.inProgress[i]);
    }

    // --- Grading key and signature ------------------------------------------------
    ensureSpace(90, false);
    y -= 8;
    pdf.text(kLeft, y,
             "Grading key: A+/A 4.0, B+ 3.5, B 3.0, C+ 2.5, C 2.0, D+ 1.5, D 1.0, E 0.5, F 0.0.  "
             "Grade points = credits x grade point.",
             8);
    y -= 50;
    pdf.line(kRight - 200, y, kRight, y, 0.5);
    pdf.text(kRight - 200, y - 12, "Registrar", 9, true);
    pdf.line(kLeft, y, kLeft + 150, y, 0.5);
    pdf.text(kLeft, y - 12, "Date", 9, true);

    // --- Footer on every page (needs the final page count) -------------------------
    const std::string generated = "Generated " + nowText() + " by " + actor_.fullName + " (UARMS)";
    for (int i = 0; i < pdf.pageCount(); ++i)
    {
        pdf.selectPage(i);
        pdf.line(kLeft, 45, kRight, 45, 0.3);
        pdf.text(kLeft, 33, generated, 8);
        pdf.textRight(kRight, 33, "Page " + std::to_string(i + 1) + " of " + std::to_string(pdf.pageCount()), 8);
    }
}

} // namespace uarms
