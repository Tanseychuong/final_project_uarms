#include "ui/Theme.h"
#include "ui/Ui.h"
#include "ui/Widgets.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;

namespace UARMS
{
namespace
{
String^ toHex(Color c)
{
    return String::Format("#{0:X2}{1:X2}{2:X2}", c.R, c.G, c.B);
}

Color fromHex(String^ s)
{
    return ColorTranslator::FromHtml(s->Trim());
}
} // namespace

// =============================================================================
// Theme
// =============================================================================
array<String^>^ Theme::presetNames()
{
    return gcnew array<String^>{"Indigo and gold", "Ashesi maroon", "Ocean teal", "Forest green", "Royal purple",
                                "Slate and coral", "Midnight and sky"};
}

bool Theme::preset(String^ name, Color% m, Color% a)
{
    if (name == "Indigo and gold") { m = Color::FromArgb(41, 48, 145); a = Color::FromArgb(242, 180, 60); return true; }
    if (name == "Ashesi maroon") { m = Color::FromArgb(122, 28, 44); a = Color::FromArgb(236, 186, 96); return true; }
    if (name == "Ocean teal") { m = Color::FromArgb(14, 108, 120); a = Color::FromArgb(255, 186, 82); return true; }
    if (name == "Forest green") { m = Color::FromArgb(32, 104, 68); a = Color::FromArgb(238, 196, 76); return true; }
    if (name == "Royal purple") { m = Color::FromArgb(92, 52, 170); a = Color::FromArgb(255, 196, 40); return true; }
    if (name == "Slate and coral") { m = Color::FromArgb(46, 56, 74); a = Color::FromArgb(246, 112, 92); return true; }
    if (name == "Midnight and sky") { m = Color::FromArgb(22, 42, 92); a = Color::FromArgb(96, 200, 250); return true; }
    return false;
}

void Theme::apply(Color m, Color a)
{
    Ui::Navy = m;
    Ui::Gold = a;
    // Text on the main colour: white on dark colours, dark on light ones.
    bool light = m.GetBrightness() > 0.62f;
    Ui::OnNavy = light ? Color::FromArgb(25, 28, 40) : Color::White;
    Ui::Ink = Ui::mix(m, Color::Black, 0.45f);   // headings: a deep shade of the main colour
    Ui::Tint = Ui::mix(m, Color::White, 0.90f);  // selected rows, avatars
    Ui::Light = Ui::mix(m, Color::White, 0.965f); // page background
}

String^ Theme::settingsFile()
{
    return IO::Path::Combine(Environment::GetFolderPath(Environment::SpecialFolder::ApplicationData), "UARMS",
                             "appearance.ini");
}

void Theme::load()
{
    Color m, a;
    preset(presetNames()[0], m, a);
    currentName = presetNames()[0];
    try
    {
        if (IO::File::Exists(settingsFile()))
        {
            String^ name = nullptr;
            for each (String^ line in IO::File::ReadAllLines(settingsFile()))
            {
                int eq = line->IndexOf('=');
                if (eq < 0)
                    continue;
                String^ key = line->Substring(0, eq)->Trim()->ToLowerInvariant();
                String^ value = line->Substring(eq + 1)->Trim();
                if (key == "scheme")
                    name = value;
                else if (key == "main")
                    m = fromHex(value);
                else if (key == "accent")
                    a = fromHex(value);
            }
            if (name != nullptr)
                currentName = name;
        }
    }
    catch (Exception^)
    {
        preset(presetNames()[0], m, a); // unreadable file: keep the default look
        currentName = presetNames()[0];
    }
    apply(m, a);
}

void Theme::save(String^ name, Color m, Color a)
{
    IO::Directory::CreateDirectory(IO::Path::GetDirectoryName(settingsFile()));
    IO::File::WriteAllLines(settingsFile(), gcnew array<String^>{"; UARMS colour scheme (user menu -> Appearance)",
                                                                  "scheme=" + name, "main=" + toHex(m),
                                                                  "accent=" + toHex(a)});
    currentName = name;
    apply(m, a);
}

// =============================================================================
// AppearanceDialog
// =============================================================================
AppearanceDialog::AppearanceDialog()
{
    Text = "Appearance";
    FormBorderStyle = Windows::Forms::FormBorderStyle::FixedDialog;
    StartPosition = FormStartPosition::CenterParent;
    MaximizeBox = false;
    MinimizeBox = false;
    ShowInTaskbar = false;
    Font = gcnew Drawing::Font("Segoe UI", 9.75f);
    BackColor = Color::White;
    ClientSize = Drawing::Size(640, 560);

    schemeName = Theme::CurrentName;
    main = Ui::Navy;
    accent = Ui::Gold;

    auto title = gcnew Label();
    title->Text = "Colour scheme";
    title->Font = gcnew Drawing::Font("Segoe UI", 15, FontStyle::Bold);
    title->ForeColor = Ui::Ink;
    title->AutoSize = true;
    title->Location = Point(22, 16);
    auto note = gcnew Label();
    note->Text = "Pick a ready-made scheme, or choose your own main and accent colours. "
                 "The choice is saved on this computer.";
    note->ForeColor = Ui::Muted;
    note->Location = Point(24, 52);
    note->Size = Drawing::Size(600, 40);

    tiles = gcnew FlowLayoutPanel();
    tiles->Location = Point(18, 94);
    tiles->Size = Drawing::Size(610, 250);
    for each (String^ name in Theme::presetNames())
    {
        auto tile = gcnew Button();
        tile->Text = name;
        tile->Tag = name;
        tile->Size = Drawing::Size(192, 70);
        tile->Margin = Windows::Forms::Padding(4);
        tile->FlatStyle = FlatStyle::Flat;
        tile->FlatAppearance->BorderSize = 0;
        tile->Cursor = Cursors::Hand;
        tile->Click += gcnew EventHandler(this, &AppearanceDialog::onPresetClick);
        tile->Paint += gcnew PaintEventHandler(this, &AppearanceDialog::onTilePaint);
        tiles->Controls->Add(tile);
    }

    auto pickMain = gcnew Button();
    pickMain->Text = "Custom main colour...";
    Widgets::styleSecondary(pickMain);
    pickMain->Location = Point(22, 356);
    pickMain->Click += gcnew EventHandler(this, &AppearanceDialog::onPickMain);
    auto pickAccent = gcnew Button();
    pickAccent->Text = "Custom accent colour...";
    Widgets::styleSecondary(pickAccent);
    pickAccent->Location = Point(210, 356);
    pickAccent->Click += gcnew EventHandler(this, &AppearanceDialog::onPickAccent);

    preview = gcnew Panel();
    preview->Location = Point(22, 404);
    preview->Size = Drawing::Size(596, 84);
    preview->Paint += gcnew PaintEventHandler(this, &AppearanceDialog::onPreviewPaint);

    auto ok = gcnew Button();
    ok->Text = "Apply";
    Widgets::stylePrimary(ok);
    ok->AutoSize = false;
    ok->MinimumSize = Drawing::Size(0, 0);
    ok->Size = Drawing::Size(110, 36);
    ok->Location = Point(390, 508);
    ok->DialogResult = Windows::Forms::DialogResult::OK;
    auto cancel = gcnew Button();
    cancel->Text = "Cancel";
    Widgets::styleSecondary(cancel);
    cancel->AutoSize = false;
    cancel->Size = Drawing::Size(110, 36);
    cancel->Location = Point(508, 508);
    cancel->DialogResult = Windows::Forms::DialogResult::Cancel;
    AcceptButton = ok;
    CancelButton = cancel;

    for each (Control^ c in gcnew array<Control^>{title, note, tiles, pickMain, pickAccent, preview, ok, cancel})
        Controls->Add(c);
}

void AppearanceDialog::refresh()
{
    tiles->Invalidate(true);
    preview->Invalidate();
}

void AppearanceDialog::onPresetClick(Object^ sender, EventArgs^)
{
    schemeName = safe_cast<String^>(safe_cast<Control^>(sender)->Tag);
    Color m, a;
    Theme::preset(schemeName, m, a);
    main = m;
    accent = a;
    refresh();
}

void AppearanceDialog::onPickMain(Object^, EventArgs^)
{
    auto d = gcnew ColorDialog();
    d->Color = main;
    d->FullOpen = true;
    if (d->ShowDialog(this) != Windows::Forms::DialogResult::OK)
        return;
    main = d->Color;
    schemeName = "Custom";
    refresh();
}

void AppearanceDialog::onPickAccent(Object^, EventArgs^)
{
    auto d = gcnew ColorDialog();
    d->Color = accent;
    d->FullOpen = true;
    if (d->ShowDialog(this) != Windows::Forms::DialogResult::OK)
        return;
    accent = d->Color;
    schemeName = "Custom";
    refresh();
}

void AppearanceDialog::onTilePaint(Object^ sender, PaintEventArgs^ e)
{
    auto tile = safe_cast<Button^>(sender);
    String^ name = safe_cast<String^>(tile->Tag);
    Color m, a;
    Theme::preset(name, m, a);
    bool chosen = name == schemeName;
    Graphics^ g = e->Graphics;
    g->SmoothingMode = SmoothingMode::AntiAlias;
    g->Clear(Color::White);
    RectangleF box(1, 1, tile->Width - 3.0f, tile->Height - 3.0f);
    g->FillPath(gcnew SolidBrush(chosen ? Ui::mix(m, Color::White, 0.9f) : Color::White), Widgets::rounded(box, 10));
    g->DrawPath(gcnew Pen(chosen ? m : Ui::Border, chosen ? 2.0f : 1.0f), Widgets::rounded(box, 10));
    g->FillEllipse(gcnew SolidBrush(m), 14, 18, 30, 30);
    g->FillEllipse(gcnew SolidBrush(a), 36, 18, 30, 30);
    TextRenderer::DrawText(g, name, gcnew Drawing::Font("Segoe UI Semibold", 9.5f), Rectangle(76, 0, tile->Width - 80, tile->Height),
                           Color::FromArgb(30, 34, 50), TextFormatFlags::VerticalCenter | TextFormatFlags::Left |
                                                            TextFormatFlags::WordBreak);
}

void AppearanceDialog::onPreviewPaint(Object^, PaintEventArgs^ e)
{
    // A small sketch of the window in the chosen colours: sidebar, active menu entry, button and pill.
    Graphics^ g = e->Graphics;
    g->SmoothingMode = SmoothingMode::AntiAlias;
    int w = preview->Width, h = preview->Height;
    Color page = Ui::mix(main, Color::White, 0.965f);
    Color on = main.GetBrightness() > 0.62f ? Color::FromArgb(25, 28, 40) : Color::White;
    g->FillPath(gcnew SolidBrush(page), Widgets::rounded(RectangleF(0, 0, w - 1.0f, h - 1.0f), 10));
    g->FillPath(gcnew SolidBrush(main), Widgets::rounded(RectangleF(0, 0, 150, h - 1.0f), 10));
    auto bold = gcnew Drawing::Font("Segoe UI", 12, FontStyle::Bold);
    g->DrawString("UA", bold, gcnew SolidBrush(on), 14, 10);
    g->DrawString("RMS", bold, gcnew SolidBrush(accent), 40, 10);
    g->FillRectangle(gcnew SolidBrush(Ui::mix(main, on, 0.18f)), 10, 44, 128, 28);
    g->DrawString("Dashboard", gcnew Drawing::Font("Segoe UI Semibold", 9), gcnew SolidBrush(on), 22, 49);
    g->DrawString("Page title", gcnew Drawing::Font("Segoe UI", 13, FontStyle::Bold),
                  gcnew SolidBrush(Ui::mix(main, Color::Black, 0.45f)), 170, 12);
    g->FillPath(gcnew SolidBrush(main), Widgets::rounded(RectangleF((float)w - 130, 14, 110, 30), 6));
    TextRenderer::DrawText(g, "Main button", gcnew Drawing::Font("Segoe UI Semibold", 9),
                           Rectangle(w - 130, 14, 110, 30), on, TextFormatFlags::HorizontalCenter | TextFormatFlags::VerticalCenter);
    Widgets::drawPill(g, Rectangle(165, 46, 100, 34), "Active", gcnew Drawing::Font("Segoe UI Semibold", 8.75f));
    Widgets::drawPill(g, Rectangle(240, 46, 100, 34), "Pending", gcnew Drawing::Font("Segoe UI Semibold", 8.75f));
}
} // namespace UARMS
