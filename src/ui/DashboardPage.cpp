// DashboardPage: the first page after logging in (layout from the EduTrack design):
// four key figures, two charts, upcoming dates and recent activity, chosen for
// the user's role. Everything is read-only.
#include "ui/Forms.h"
#include "data/DatabaseManager.h"
#include "models/Academic.h"
#include "models/Faculty.h"
#include "models/Student.h"
#include "models/UserAccount.h"
#include "services/AuthService.h"
#include "services/GpaCalculator.h"
#include "ui/Widgets.h"

using namespace System;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;
using namespace System::Collections::Generic;

namespace UARMS
{
namespace
{
DatabaseManager^ db()
{
    return DatabaseManager::getInstance();
}

String^ count(String^ sql, ... array<Object^>^ args)
{
    Object^ v = db()->scalar(sql, args);
    return (v == nullptr || v == DBNull::Value ? 0 : Convert::ToInt32(v)).ToString("#,0");
}

Label^ text(String^ s, Drawing::Font^ font, Color colour, int x, int y)
{
    auto l = gcnew Label();
    l->Text = s;
    l->Font = font;
    l->ForeColor = colour;
    l->AutoSize = true;
    l->Location = Point(x, y);
    return l;
}

/// "Fall 2025/2026" -> "Fall 25/26", so chart labels stay short.
String^ shortLabel(String^ s)
{
    return System::Text::RegularExpressions::Regex::Replace(s, "20(\\d\\d)/20(\\d\\d)", "$1/$2");
}

/// Round icon badge of a key figure: a soft circle in the accent colour with a glyph.
void paintBadge(Object^ sender, PaintEventArgs^ e)
{
    auto c = safe_cast<Control^>(sender);
    auto info = safe_cast<array<Object^>^>(c->Tag);
    Color accent = safe_cast<Color>(info[1]);
    e->Graphics->SmoothingMode = SmoothingMode::AntiAlias;
    e->Graphics->FillEllipse(gcnew SolidBrush(Color::FromArgb(34, accent)), 0, 0, c->Width - 1, c->Height - 1);
    TextRenderer::DrawText(e->Graphics, safe_cast<String^>(info[0]), Widgets::iconFont(16), c->ClientRectangle, accent,
                           TextFormatFlags::HorizontalCenter | TextFormatFlags::VerticalCenter);
}

/// Calendar badge of an upcoming date: month above, day below.
void paintDateBadge(Object^ sender, PaintEventArgs^ e)
{
    auto c = safe_cast<Control^>(sender);
    DateTime d = safe_cast<DateTime>(c->Tag);
    e->Graphics->SmoothingMode = SmoothingMode::AntiAlias;
    e->Graphics->FillPath(gcnew SolidBrush(Ui::Tint),
                          Widgets::rounded(RectangleF(0, 0, c->Width - 1.0f, c->Height - 1.0f), 8));
    TextRenderer::DrawText(e->Graphics, d.ToString("MMM")->ToUpperInvariant(),
                           gcnew Drawing::Font("Segoe UI Semibold", 8), Rectangle(0, 5, c->Width, 16), Ui::Navy,
                           TextFormatFlags::HorizontalCenter);
    TextRenderer::DrawText(e->Graphics, d.Day.ToString(), gcnew Drawing::Font("Segoe UI", 15, FontStyle::Bold),
                           Rectangle(0, 19, c->Width, 30), Ui::Ink, TextFormatFlags::HorizontalCenter);
}

/// Puts control in a card's remaining space (under the card title).
void fill(Panel^ card, Control^ control)
{
    control->Dock = DockStyle::Fill;
    card->Controls->Add(control);
    control->BringToFront(); // docked last, so it gets the space left under the title
}
} // namespace

DashboardPage::DashboardPage(Person^ person)
{
    Dock = DockStyle::Fill;
    BackColor = Ui::Light;
    Padding = Windows::Forms::Padding(28, 18, 28, 18);
    AutoScroll = true;
    AutoScrollMinSize = Drawing::Size(960, 840);

    Role role = person->getRole();
    auto header = gcnew Panel();
    header->Dock = DockStyle::Top;
    header->Height = 82;
    header->Controls->Add(text("Welcome back, " + person->FirstName,
                               gcnew Drawing::Font("Segoe UI", 20, FontStyle::Bold), Ui::Ink, 0, 0));
    header->Controls->Add(text(role == Role::Student ? "Here is a summary of your studies."
                               : role == Role::Admin ? "Here is what is happening across the university today."
                                                     : "Here is a summary of your teaching this semester.",
                               gcnew Drawing::Font("Segoe UI", 10), Ui::Muted, 3, 46));

    stats = gcnew TableLayoutPanel();
    stats->Dock = DockStyle::Top;
    stats->Height = 124;
    stats->ColumnCount = 4;
    for (int i = 0; i < 4; ++i)
        stats->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 25));

    middle = gcnew TableLayoutPanel();
    middle->Dock = DockStyle::Top;
    middle->Height = 330;
    middle->ColumnCount = 3;
    middle->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 37.5f));
    middle->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 37.5f));
    middle->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 25));

    bottom = gcnew Panel();
    bottom->Dock = DockStyle::Fill;
    bottom->MinimumSize = Drawing::Size(0, 300);

    auto gap1 = gcnew Panel();
    gap1->Dock = DockStyle::Top;
    gap1->Height = 16;
    auto gap2 = gcnew Panel();
    gap2->Dock = DockStyle::Top;
    gap2->Height = 16;
    Controls->Add(bottom);
    Controls->Add(gap2);
    Controls->Add(middle);
    Controls->Add(gap1);
    Controls->Add(stats);
    Controls->Add(header);

    if (role == Role::Student)
        forStudent(safe_cast<Student^>(person));
    else if (role == Role::Admin)
        forAdmin();
    else
        forLecturer(safe_cast<Faculty^>(person));
}

int DashboardPage::currentSemesterId()
{
    Object^ id = db()->scalar("SELECT semester_id FROM semesters WHERE CURDATE() BETWEEN start_date AND end_date "
                              "ORDER BY start_date DESC LIMIT 1");
    if (id == nullptr || id == DBNull::Value)
        id = db()->scalar("SELECT semester_id FROM semesters WHERE start_date <= CURDATE() "
                          "ORDER BY start_date DESC LIMIT 1");
    return id == nullptr || id == DBNull::Value ? 0 : Convert::ToInt32(id);
}

// ----------------------------------------------------------------------------- building blocks
void DashboardPage::addStat(String^ icon, String^ title, String^ value, String^ note, Color accent)
{
    int column = stats->Controls->Count;
    auto card = gcnew Card();
    card->Dock = DockStyle::Fill;
    card->Margin = Windows::Forms::Padding(0, 0, column < 3 ? 16 : 0, 0);
    auto badge = gcnew Panel();
    badge->Size = Drawing::Size(58, 58);
    badge->Location = Point(20, 33);
    badge->Tag = gcnew array<Object^>{icon, accent};
    badge->Paint += gcnew PaintEventHandler(&paintBadge);
    card->Controls->Add(badge);
    card->Controls->Add(text(title, gcnew Drawing::Font("Segoe UI Semibold", 9.5f), Ui::Ink, 92, 20));
    card->Controls->Add(text(value, gcnew Drawing::Font("Segoe UI", 21, FontStyle::Bold), Ui::Ink, 89, 40));
    card->Controls->Add(text(note, gcnew Drawing::Font("Segoe UI", 9), Ui::Muted, 92, 84));
    stats->Controls->Add(card, column, 0);
}

Panel^ DashboardPage::addCard(TableLayoutPanel^ row, String^ title)
{
    auto card = gcnew Card();
    card->Dock = DockStyle::Fill;
    card->Padding = Windows::Forms::Padding(20, 16, 20, 14);
    if (row != nullptr)
    {
        int column = row->Controls->Count;
        card->Margin = Windows::Forms::Padding(0, 0, column < row->ColumnCount - 1 ? 16 : 0, 0);
        row->Controls->Add(card, column, 0);
    }
    auto heading = gcnew Label();
    heading->Text = title;
    heading->Font = gcnew Drawing::Font("Segoe UI Semibold", 11.5f);
    heading->ForeColor = Ui::Ink;
    heading->Dock = DockStyle::Top;
    heading->Height = 34;
    card->Controls->Add(heading);
    return card;
}

void DashboardPage::addChart(String^ title, DataTable^ data, String^ format)
{
    Panel^ card = addCard(middle, title);
    auto labels = gcnew array<String^>(data->Rows->Count);
    auto values = gcnew array<double>(data->Rows->Count);
    for (int i = 0; i < labels->Length; ++i)
    {
        labels[i] = shortLabel(data->Rows[i][0]->ToString());
        values[i] = data->Rows[i][1] == DBNull::Value ? 0 : Convert::ToDouble(data->Rows[i][1]);
    }
    auto chart = gcnew BarChart();
    chart->setData(labels, values, format);
    fill(card, chart);
}

void DashboardPage::addUpcoming()
{
    Panel^ card = addCard(middle, "Upcoming");
    // Semester start and end dates from today on, soonest first.
    DataTable^ t = db()->query("SELECT CONCAT(term, ' ', academic_year) AS name, start_date, end_date, "
                               "registration_open FROM semesters WHERE end_date >= CURDATE() ORDER BY start_date");
    auto dates = gcnew List<DateTime>();
    auto titles = gcnew List<String^>();
    auto notes = gcnew List<String^>();
    for each (DataRow^ r in t->Rows)
    {
        String^ name = shortLabel(r["name"]->ToString());
        bool open = Convert::ToBoolean(r["registration_open"]);
        DateTime start = Convert::ToDateTime(r["start_date"]);
        if (start >= DateTime::Today)
        {
            dates->Add(start);
            titles->Add(name + " begins");
            notes->Add(open ? "Registration is open" : "First day of classes");
        }
        dates->Add(Convert::ToDateTime(r["end_date"]));
        titles->Add(name + " ends");
        notes->Add(open ? "Registration is open" : "Last day of the semester");
    }
    auto list = gcnew Panel();
    int shown = Math::Min(3, dates->Count);
    // Dock Top stacks the last one added at the top, so add them in reverse.
    for (int i = shown - 1; i >= 0; --i)
    {
        auto row = gcnew Panel();
        row->Dock = DockStyle::Top;
        row->Height = 70;
        auto badge = gcnew Panel();
        badge->Size = Drawing::Size(50, 54);
        badge->Location = Point(0, 4);
        badge->Tag = dates[i];
        badge->Paint += gcnew PaintEventHandler(&paintDateBadge);
        row->Controls->Add(badge);
        row->Controls->Add(text(titles[i], gcnew Drawing::Font("Segoe UI Semibold", 9.75f), Ui::Ink, 62, 9));
        row->Controls->Add(text(notes[i], gcnew Drawing::Font("Segoe UI", 9), Ui::Muted, 62, 32));
        list->Controls->Add(row);
    }
    if (shown == 0)
        list->Controls->Add(text("No upcoming dates.", gcnew Drawing::Font("Segoe UI", 9.5f), Ui::Muted, 0, 4));
    fill(card, list);
}

void DashboardPage::addActivity(String^ title, DataTable^ rows)
{
    Panel^ card = addCard(nullptr, title);
    bottom->Controls->Add(card);
    auto list = gcnew Panel();
    list->AutoScroll = true;
    for (int i = rows->Rows->Count - 1; i >= 0; --i)
    {
        DataRow^ r = rows->Rows[i];
        auto row = gcnew Panel();
        row->Dock = DockStyle::Top;
        row->Height = 44;
        auto avatar = gcnew Avatar(r["who"]->ToString(), 30);
        avatar->Location = Point(0, 6);
        row->Controls->Add(avatar);
        row->Controls->Add(text(r["what"]->ToString(), gcnew Drawing::Font("Segoe UI", 9.75f),
                                Color::FromArgb(52, 58, 88), 44, 11));
        auto when = gcnew Label();
        when->Text = r["at"] == DBNull::Value ? "" : Widgets::timeAgo(Convert::ToDateTime(r["at"]));
        when->ForeColor = Ui::Muted;
        when->Dock = DockStyle::Right;
        when->Width = 150;
        when->TextAlign = ContentAlignment::MiddleRight;
        row->Controls->Add(when);
        list->Controls->Add(row);
    }
    if (rows->Rows->Count == 0)
        list->Controls->Add(text("Nothing yet.", gcnew Drawing::Font("Segoe UI", 9.5f), Ui::Muted, 0, 4));
    fill(card, list);
}

// ----------------------------------------------------------------------------- per role
void DashboardPage::forAdmin()
{
    int semester = currentSemesterId();
    addStat(L"", "Students", count("SELECT COUNT(*) FROM students WHERE status = 'Active'"), "Active students",
            Color::FromArgb(88, 96, 220));
    addStat(L"", "Faculty", count("SELECT COUNT(*) FROM faculty WHERE is_active = 1"), "Active lecturers",
            Color::FromArgb(34, 160, 100));
    addStat(L"", "Course offerings", count("SELECT COUNT(*) FROM course_offerings WHERE semester_id = @p0", semester),
            "This semester", Color::FromArgb(232, 150, 30));
    addStat(L"", "Pending requests", count("SELECT COUNT(*) FROM enrollments WHERE status = 'Pending'"),
            "Awaiting a head of department", Color::FromArgb(220, 80, 80));

    addChart("Active students by programme",
             db()->query("SELECT p.code, COUNT(*) FROM students s JOIN programmes p ON p.programme_id = s.programme_id "
                         "WHERE s.status = 'Active' GROUP BY p.code ORDER BY p.code"),
             "0");
    addChart("Fees collected per semester (GHS)",
             db()->query("SELECT name, total FROM ("
                         "  SELECT CONCAT(sem.term, ' ', sem.academic_year) AS name, COALESCE(SUM(fp.amount), 0) AS total,"
                         "         sem.start_date"
                         "  FROM semesters sem LEFT JOIN fee_payments fp ON fp.semester_id = sem.semester_id"
                         "  WHERE sem.start_date <= CURDATE()"
                         "  GROUP BY sem.semester_id, sem.term, sem.academic_year, sem.start_date"
                         "  ORDER BY sem.start_date DESC LIMIT 5) t ORDER BY t.start_date"),
             "#,0");
    addUpcoming();
    addActivity("Recent activity",
                db()->query("SELECT COALESCE(u.username, 'system') AS who, "
                            "CONCAT(COALESCE(u.username, 'system'), '  ·  ', a.action, ' ', a.table_name, "
                            "IF(a.new_value IS NULL, '', CONCAT(': ', LEFT(a.new_value, 80)))) AS what, a.logged_at AS at "
                            "FROM audit_log a LEFT JOIN user_accounts u ON u.user_id = a.user_id "
                            "WHERE a.action NOT IN ('LOGIN', 'LOGOUT', 'LOGIN_FAIL') ORDER BY a.audit_id DESC LIMIT 6"));
}

void DashboardPage::forStudent(Student^ s)
{
    int semester = currentSemesterId();
    double cgpa = s->calculateCgpa();
    String^ standing = GpaCalculator::classOfDegree(cgpa);
    addStat(L"", "CGPA", cgpa.ToString("0.00"), String::IsNullOrEmpty(standing) ? "No class yet" : standing,
            Color::FromArgb(88, 96, 220));
    double required = s->EnrolledProgramme == nullptr ? 0 : s->EnrolledProgramme->RequiredCredits;
    addStat(L"", "Credits earned", s->getEarnedCredits().ToString("0.#"),
            "of " + required.ToString("0.#") + " required", Color::FromArgb(34, 160, 100));
    addStat(L"", "Courses this semester",
            count("SELECT COUNT(*) FROM enrollments e JOIN course_offerings o ON o.offering_id = e.offering_id "
                  "WHERE e.student_id = @p0 AND o.semester_id = @p1 AND e.status = 'Registered'",
                  s->PersonId, semester),
            "Registered", Color::FromArgb(232, 150, 30));
    double balance = s->getFeeBalance();
    addStat(L"", "Fee balance (GHS)", balance.ToString("#,0.00"), balance > 0 ? "Outstanding" : "Fully paid",
            balance > 0 ? Color::FromArgb(220, 80, 80) : Color::FromArgb(34, 160, 100));

    // GPA per semester, from the transcript lines (oldest first)
    auto gpa = gcnew DataTable();
    gpa->Columns->Add("semester", String::typeid);
    gpa->Columns->Add("gpa", Double::typeid);
    auto perSemester = gcnew List<TranscriptLine^>();
    List<TranscriptLine^>^ lines = GpaCalculator::transcriptLines(s->PersonId);
    for (int i = 0; i < lines->Count; ++i)
    {
        perSemester->Add(lines[i]);
        if (i == lines->Count - 1 || lines[i + 1]->SemesterId != lines[i]->SemesterId)
        {
            gpa->Rows->Add(lines[i]->SemesterLabel, GpaCalculator::gpaOf(perSemester));
            perSemester = gcnew List<TranscriptLine^>();
        }
    }
    addChart("GPA by semester", gpa, "0.00");
    addChart("Fees paid per semester (GHS)",
             db()->query("SELECT name, paid FROM (SELECT CONCAT(term, ' ', academic_year) AS name, paid, semester_id "
                         "FROM v_fee_balance WHERE student_id = @p0 ORDER BY semester_id DESC LIMIT 5) t "
                         "ORDER BY t.semester_id",
                         s->PersonId),
             "#,0");
    addUpcoming();
    addActivity("My course activity",
                db()->query("SELECT c.code AS who, CONCAT(c.code, '  ', c.title, '  ·  ', e.status) AS what, "
                            "COALESCE(e.decided_at, e.requested_at) AS at "
                            "FROM enrollments e JOIN course_offerings o ON o.offering_id = e.offering_id "
                            "JOIN courses c ON c.course_id = o.course_id WHERE e.student_id = @p0 "
                            "ORDER BY at DESC LIMIT 6",
                            s->PersonId));
}

void DashboardPage::forLecturer(Faculty^ f)
{
    int semester = currentSemesterId();
    addStat(L"", "My classes",
            count("SELECT COUNT(*) FROM course_offerings WHERE lecturer_id = @p0 AND semester_id = @p1", f->PersonId,
                  semester),
            "This semester", Color::FromArgb(88, 96, 220));
    addStat(L"", "Students taught",
            count("SELECT COUNT(*) FROM enrollments e JOIN course_offerings o ON o.offering_id = e.offering_id "
                  "WHERE o.lecturer_id = @p0 AND o.semester_id = @p1 AND e.status = 'Registered'",
                  f->PersonId, semester),
            "Registered in your classes", Color::FromArgb(34, 160, 100));
    addStat(L"", "Grades to enter",
            count("SELECT COUNT(*) FROM enrollments e JOIN course_offerings o ON o.offering_id = e.offering_id "
                  "WHERE o.lecturer_id = @p0 AND e.status = 'Registered' "
                  "AND NOT EXISTS (SELECT 1 FROM grades g WHERE g.enrollment_id = e.enrollment_id)",
                  f->PersonId),
            "Registered, not yet graded", Color::FromArgb(232, 150, 30));
    auto head = dynamic_cast<HeadOfDepartment^>(f);
    if (head != nullptr && head->HeadedDepartment != nullptr)
        addStat(L"", "Approvals",
                count("SELECT COUNT(*) FROM enrollments e JOIN course_offerings o ON o.offering_id = e.offering_id "
                      "JOIN courses c ON c.course_id = o.course_id WHERE e.status = 'Pending' AND c.department_id = @p0",
                      head->HeadedDepartment->DepartmentId),
                "Waiting for your decision", Color::FromArgb(220, 80, 80));
    else
        addStat(L"", "My pending requests",
                count("SELECT COUNT(*) FROM enrollments WHERE status = 'Pending' AND requested_by = @p0",
                      AuthService::getInstance()->currentUser()->UserId),
                "Waiting for a decision", Color::FromArgb(220, 80, 80));

    addChart("Class sizes this semester",
             db()->query("SELECT c.code, COUNT(e.enrollment_id) FROM course_offerings o "
                         "JOIN courses c ON c.course_id = o.course_id "
                         "LEFT JOIN enrollments e ON e.offering_id = o.offering_id AND e.status = 'Registered' "
                         "WHERE o.lecturer_id = @p0 AND o.semester_id = @p1 "
                         "GROUP BY o.offering_id, c.code ORDER BY c.code",
                         f->PersonId, semester),
             "0");
    addChart("Grades you have given",
             db()->query("SELECT LEFT(g.letter, 1) AS band, COUNT(*) FROM grades g "
                         "JOIN enrollments e ON e.enrollment_id = g.enrollment_id "
                         "JOIN course_offerings o ON o.offering_id = e.offering_id "
                         "WHERE o.lecturer_id = @p0 GROUP BY band ORDER BY band",
                         f->PersonId),
             "0");
    addUpcoming();
    addActivity("Your recent activity",
                db()->query("SELECT a.table_name AS who, CONCAT(a.action, ' ', a.table_name, "
                            "IF(a.new_value IS NULL, '', CONCAT(': ', LEFT(a.new_value, 80)))) AS what, "
                            "a.logged_at AS at FROM audit_log a WHERE a.user_id = @p0 "
                            "AND a.action NOT IN ('LOGIN', 'LOGOUT', 'LOGIN_FAIL') "
                            "ORDER BY a.audit_id DESC LIMIT 6",
                            AuthService::getInstance()->currentUser()->UserId));
}
} // namespace UARMS
