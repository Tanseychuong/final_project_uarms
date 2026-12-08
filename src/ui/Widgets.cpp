#include "ui/Widgets.h"
#include "ui/Ui.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;

namespace UARMS
{
namespace
{
// EM_SETCUEBANNER: the Windows message that sets a text box's grey hint text.
ref class NativeMethods abstract sealed
{
  public:
    [Runtime::InteropServices::DllImport("user32.dll", CharSet = Runtime::InteropServices::CharSet::Unicode)]
    static IntPtr SendMessage(IntPtr hWnd, int msg, IntPtr wParam, String^ lParam);
};

void paintInputBorder(Object^ sender, PaintEventArgs^ e)
{
    auto panel = safe_cast<Control^>(sender);
    e->Graphics->SmoothingMode = SmoothingMode::AntiAlias;
    auto pen = gcnew Pen(panel->ContainsFocus ? Ui::Navy : Ui::Border, 1.2f);
    e->Graphics->DrawPath(pen, Widgets::rounded(RectangleF(1, 1, panel->Width - 2.5f, panel->Height - 2.5f), 8));
}

void focusChanged(Object^ sender, EventArgs^)
{
    safe_cast<Control^>(sender)->Parent->Invalidate(); // redraw the frame in the focus colour
}

void frameClicked(Object^ sender, EventArgs^)
{
    for each (Control^ c in safe_cast<Control^>(sender)->Controls)
        if (dynamic_cast<TextBox^>(c) != nullptr)
            c->Focus();
}
} // namespace

// =============================================================================
// Card
// =============================================================================
Card::Card()
{
    BackColor = Color::White;
    Padding = Windows::Forms::Padding(16);
    DoubleBuffered = true;
    ResizeRedraw = true;
}

void Card::OnResize(EventArgs^ e)
{
    Panel::OnResize(e);
    if (Width > 0 && Height > 0)
        Region = gcnew Drawing::Region(Widgets::rounded(RectangleF(0, 0, (float)Width, (float)Height), 12));
}

void Card::OnPaint(PaintEventArgs^ e)
{
    Panel::OnPaint(e);
    e->Graphics->SmoothingMode = SmoothingMode::AntiAlias;
    e->Graphics->DrawPath(gcnew Pen(Ui::Border), Widgets::rounded(RectangleF(0.5f, 0.5f, Width - 1.5f, Height - 1.5f), 12));
}

// =============================================================================
// BarChart
// =============================================================================
BarChart::BarChart()
{
    DoubleBuffered = true;
    ResizeRedraw = true;
    BackColor = Color::White;
    Font = gcnew Drawing::Font("Segoe UI", 8.5f);
    labels = gcnew array<String^>(0);
    values = gcnew array<double>(0);
    format = "0";
}

void BarChart::setData(array<String^>^ l, array<double>^ v, String^ valueFormat)
{
    labels = l;
    values = v;
    format = valueFormat;
    Invalidate();
}

void BarChart::OnPaint(PaintEventArgs^ e)
{
    Control::OnPaint(e);
    Graphics^ g = e->Graphics;
    g->SmoothingMode = SmoothingMode::AntiAlias;
    auto muted = gcnew SolidBrush(Ui::Muted);
    auto ink = gcnew SolidBrush(Ui::Ink);
    int n = values->Length;
    if (n == 0)
    {
        g->DrawString("No data yet.", Font, muted, 4, 4);
        return;
    }
    double max = 0;
    for each (double v in values)
        max = Math::Max(max, v);
    if (max <= 0)
        max = 1;

    float top = 26, bottom = (float)Height - 26, left = 4, right = (float)Width - 4;
    auto gridPen = gcnew Pen(Color::FromArgb(238, 240, 246));
    for (int k = 0; k <= 4; ++k)
    {
        float y = bottom - (bottom - top) * k / 4;
        g->DrawLine(gridPen, left, y, right, y);
    }
    float slot = (right - left) / n;
    float barWidth = Math::Min(46.0f, slot * 0.55f);
    auto bar = gcnew SolidBrush(Ui::Navy);
    auto bold = gcnew Drawing::Font("Segoe UI Semibold", 8.5f);
    auto centre = gcnew StringFormat();
    centre->Alignment = StringAlignment::Center;
    centre->Trimming = StringTrimming::EllipsisCharacter;
    centre->FormatFlags = StringFormatFlags::NoWrap;
    for (int i = 0; i < n; ++i)
    {
        float h = (float)((bottom - top) * values[i] / max);
        float x = left + slot * i + (slot - barWidth) / 2;
        if (h >= 1)
            g->FillPath(bar, Widgets::rounded(RectangleF(x, bottom - h, barWidth, h), Math::Min(6.0f, h / 2)));
        g->DrawString(values[i].ToString(format), bold, ink, RectangleF(left + slot * i, bottom - h - 20, slot, 18),
                      centre);
        g->DrawString(labels[i], Font, muted, RectangleF(left + slot * i, bottom + 6, slot, 18), centre);
    }
}

// =============================================================================
// Avatar
// =============================================================================
Avatar::Avatar(String^ name, int size)
{
    letters = initials(name);
    Size = Drawing::Size(size, size);
    DoubleBuffered = true;
    SetStyle(ControlStyles::SupportsTransparentBackColor, true);
    BackColor = Color::Transparent;
}

String^ Avatar::initials(String^ name)
{
    if (String::IsNullOrWhiteSpace(name))
        return "?";
    array<String^>^ titles = {"mr", "mrs", "ms", "miss", "dr", "prof", "rev"};
    auto words = gcnew Collections::Generic::List<String^>();
    for each (String^ w in name->Split(gcnew array<wchar_t>{' ', '.', '_'}, StringSplitOptions::RemoveEmptyEntries))
        if (Array::IndexOf(titles, w->ToLowerInvariant()) < 0)
            words->Add(w);
    if (words->Count == 0)
        return name->Substring(0, 1)->ToUpperInvariant();
    String^ first = words[0]->Substring(0, 1);
    String^ last = words->Count > 1 ? words[words->Count - 1]->Substring(0, 1) : "";
    return (first + last)->ToUpperInvariant();
}

void Avatar::OnPaint(PaintEventArgs^ e)
{
    Control::OnPaint(e);
    e->Graphics->SmoothingMode = SmoothingMode::AntiAlias;
    e->Graphics->TextRenderingHint = Drawing::Text::TextRenderingHint::AntiAliasGridFit;
    e->Graphics->FillEllipse(gcnew SolidBrush(Ui::Tint), 0, 0, Width - 1, Height - 1);
    auto f = gcnew Drawing::Font("Segoe UI Semibold", Math::Max(7.0f, Height * 0.32f), GraphicsUnit::Pixel);
    auto centre = gcnew StringFormat();
    centre->Alignment = StringAlignment::Center;
    centre->LineAlignment = StringAlignment::Center;
    e->Graphics->DrawString(letters, f, gcnew SolidBrush(Ui::Navy), RectangleF(0, 0, (float)Width, (float)Height), centre);
}

// =============================================================================
// Widgets
// =============================================================================
GraphicsPath^ Widgets::rounded(RectangleF r, float radius)
{
    auto path = gcnew GraphicsPath();
    float d = Math::Min(radius * 2, Math::Min(r.Width, r.Height));
    if (d < 1)
    {
        path->AddRectangle(r);
        return path;
    }
    path->AddArc(r.X, r.Y, d, d, 180, 90);
    path->AddArc(r.Right - d, r.Y, d, d, 270, 90);
    path->AddArc(r.Right - d, r.Bottom - d, d, d, 0, 90);
    path->AddArc(r.X, r.Bottom - d, d, d, 90, 90);
    path->CloseFigure();
    return path;
}

bool Widgets::pillColours(String^ text, Color% back, Color% fore)
{
    if (String::IsNullOrWhiteSpace(text))
        return false;
    String^ t = text->Trim();
    // Only the capsule is coloured; the text stays plain dark so it reads the same everywhere.
    Color plain = Color::FromArgb(36, 40, 56);
    Color greenBack = Color::FromArgb(196, 236, 210), green = plain;
    Color amberBack = Color::FromArgb(255, 226, 160), amber = plain;
    Color orangeBack = Color::FromArgb(255, 205, 170), orange = plain;
    Color redBack = Color::FromArgb(250, 200, 200), red = plain;
    Color greyBack = Color::FromArgb(224, 227, 236), grey = plain;

    array<String^>^ good = {"Active", "Approved", "Registered", "Open", "Yes", "Paid", "Passed", "Full-time"};
    array<String^>^ waiting = {"Pending", "Deferred", "On leave", "Part-time", "Partial"};
    array<String^>^ bad = {"Rejected", "Suspended", "Dropped", "Dismissed", "Owing", "Failed", "Locked"};
    array<String^>^ neutral = {"Withdrawn", "Closed", "No", "Inactive", "Retired", "Contract"};
    if (Array::IndexOf(good, t) >= 0) { back = greenBack; fore = green; return true; }
    if (Array::IndexOf(waiting, t) >= 0) { back = amberBack; fore = amber; return true; }
    if (Array::IndexOf(bad, t) >= 0) { back = redBack; fore = red; return true; }
    if (Array::IndexOf(neutral, t) >= 0) { back = greyBack; fore = grey; return true; }
    if (t == "Graduated") { back = Color::FromArgb(206, 214, 250); fore = plain; return true; }

    // Letter grades: A green, B green, C amber, D orange, E and F red.
    if (t->Length <= 2 && Char::IsLetter(t[0]) && (t->Length == 1 || t[1] == '+' || t[1] == '-'))
    {
        switch (Char::ToUpperInvariant(t[0]))
        {
        case 'A':
        case 'B': back = greenBack; fore = green; return true;
        case 'C': back = amberBack; fore = amber; return true;
        case 'D': back = orangeBack; fore = orange; return true;
        case 'E':
        case 'F': back = redBack; fore = red; return true;
        }
    }
    return false;
}

void Widgets::drawPill(Graphics^ g, Rectangle cell, String^ text, Drawing::Font^ font)
{
    Color back, fore;
    if (!pillColours(text, back, fore))
        return;
    g->SmoothingMode = SmoothingMode::AntiAlias;
    SizeF size = g->MeasureString(text, font);
    float w = size.Width + 18, h = Math::Min(26.0f, (float)cell.Height - 8);
    RectangleF r((float)cell.X + 8, cell.Y + (cell.Height - h) / 2, w, h);
    g->FillPath(gcnew SolidBrush(back), rounded(r, 7));
    auto centre = gcnew StringFormat();
    centre->Alignment = StringAlignment::Center;
    centre->LineAlignment = StringAlignment::Center;
    g->DrawString(text, font, gcnew SolidBrush(fore), r, centre);
}

String^ Widgets::iconFor(String^ page)
{
    // Code points in Segoe MDL2 Assets.
    if (page == "Dashboard") return L"\uE80F";
    if (page == "My profile") return L"\uE77B";
    if (page == "My courses") return L"\uE7BE";
    if (page == "My transcript") return L"\uE8A5";
    if (page == "My fees" || page == "Payments") return L"\uE8C7";
    if (page == "My classes") return L"\uE7BE";
    if (page == "Course requests" || page == "Course offerings") return L"\uE8FD";
    if (page == "Approvals") return L"\uE8FB";
    if (page == "Students") return L"\uE716";
    if (page == "Register student") return L"\uE8FA";
    if (page == "Faculty") return L"\uE902";
    if (page == "Admin staff") return L"\uE7EF";
    if (page == "User accounts") return L"\uE72E";
    if (page == "Departments") return L"\uE8B7";
    if (page == "Programmes") return L"\uE8F1";
    if (page == "Courses") return L"\uE82D";
    if (page == "Semesters") return L"\uE787";
    if (page == "Enrollments") return L"\uE762";
    if (page == "Fee items") return L"\uE8EF";
    if (page == "Reports") return L"\uE9F9";
    if (page == "Audit log") return L"\uE81C";
    return L"\uE8A5";
}

Drawing::Font^ Widgets::iconFont(float size)
{
    return gcnew Drawing::Font("Segoe MDL2 Assets", size);
}

void Widgets::stylePrimary(Button^ b)
{
    b->FlatStyle = FlatStyle::Flat;
    b->FlatAppearance->BorderSize = 0;
    b->FlatAppearance->MouseOverBackColor = Ui::mix(Ui::Navy, Ui::OnNavy, 0.12f);
    b->BackColor = Ui::Navy;
    b->ForeColor = Ui::OnNavy;
    b->Font = gcnew Drawing::Font("Segoe UI Semibold", 9.75f);
    b->Cursor = Cursors::Hand;
    b->AutoSize = true;
    b->MinimumSize = Drawing::Size(120, 38);
    b->Padding = Windows::Forms::Padding(12, 0, 12, 0);
}

void Widgets::styleSecondary(Button^ b)
{
    b->FlatStyle = FlatStyle::Flat;
    b->FlatAppearance->BorderColor = Ui::Border;
    b->FlatAppearance->MouseOverBackColor = Ui::Light;
    b->BackColor = Color::White;
    b->ForeColor = Ui::Ink;
    b->Font = gcnew Drawing::Font("Segoe UI Semibold", 9.25f);
    b->Cursor = Cursors::Hand;
    b->AutoSize = true;
    b->MinimumSize = Drawing::Size(90, 34);
    b->Padding = Windows::Forms::Padding(6, 0, 6, 0);
}

Panel^ Widgets::inputFrame(TextBox^ box, int width)
{
    auto frame = gcnew Panel();
    frame->Size = Drawing::Size(width, 42);
    frame->BackColor = Color::White;
    frame->Padding = Windows::Forms::Padding(12, 11, 12, 6);
    box->BorderStyle = BorderStyle::None;
    box->Dock = DockStyle::Fill;
    box->BackColor = Color::White;
    frame->Controls->Add(box);
    frame->Paint += gcnew PaintEventHandler(&paintInputBorder);
    frame->Click += gcnew EventHandler(&frameClicked);
    box->GotFocus += gcnew EventHandler(&focusChanged);
    box->LostFocus += gcnew EventHandler(&focusChanged);
    return frame;
}

void Widgets::setPlaceholder(TextBox^ box, String^ hint)
{
    NativeMethods::SendMessage(box->Handle, 0x1501 /* EM_SETCUEBANNER */, IntPtr(1), hint);
}

String^ Widgets::timeAgo(DateTime when)
{
    TimeSpan span = DateTime::Now - when;
    if (span.TotalMinutes < 1)
        return "just now";
    if (span.TotalHours < 1)
        return ((int)span.TotalMinutes).ToString() + " min ago";
    if (span.TotalDays < 1)
        return ((int)span.TotalHours).ToString() + (span.TotalHours < 2 ? " hour ago" : " hours ago");
    if (span.TotalDays < 30)
        return ((int)span.TotalDays).ToString() + (span.TotalDays < 2 ? " day ago" : " days ago");
    return when.ToString("dd MMM yyyy");
}
} // namespace UARMS
