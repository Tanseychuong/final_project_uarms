// LoginForm, MainForm and ProfilePage.
// The look follows the EduTrack dashboard design: an indigo sidebar with a gold
// accent, a white top bar, a soft grey page and white rounded cards.
#include "ui/Forms.h"
#include "core/Exceptions.h"
#include "data/AppSettings.h"
#include "data/DatabaseManager.h"
#include "data/Repositories.h"
#include "services/AuthService.h"
#include "ui/Theme.h"
#include "ui/Widgets.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;

namespace UARMS
{
namespace
{
/// Draws the "UARMS" logo: "UA" in white and "RMS" in gold.
void drawLogo(Graphics^ g, float x, float y, float size)
{
    g->TextRenderingHint = Drawing::Text::TextRenderingHint::AntiAliasGridFit;
    auto f = Ui::bold(size);
    auto fmt = StringFormat::GenericTypographic;
    g->DrawString("UA", f, gcnew SolidBrush(Ui::OnNavy), x, y, fmt);
    float w = g->MeasureString("UA", f, PointF(0, 0), fmt).Width;
    g->DrawString("RMS", f, gcnew SolidBrush(Ui::Gold), x + w, y, fmt);
}

void paintLoginHero(Object^ sender, PaintEventArgs^ e)
{
    auto panel = safe_cast<Control^>(sender);
    Graphics^ g = e->Graphics;
    g->SmoothingMode = SmoothingMode::AntiAlias;
    Rectangle r = panel->ClientRectangle;
    if (r.Width <= 0 || r.Height <= 0)
        return;
    auto fill = gcnew LinearGradientBrush(r, Ui::Navy, Ui::mix(Ui::Navy, Color::Black, 0.35f), 60.0f);
    g->FillRectangle(fill, r);
    // soft decorative circles
    g->FillEllipse(gcnew SolidBrush(Color::FromArgb(18, 255, 255, 255)), r.Width - 190, -110, 320, 320);
    g->FillEllipse(gcnew SolidBrush(Color::FromArgb(14, 255, 255, 255)), -90, r.Height - 210, 300, 300);

    drawLogo(g, 42, 40, 22);
    g->TextRenderingHint = Drawing::Text::TextRenderingHint::AntiAliasGridFit;
    g->DrawString("Welcome back", Ui::bold(30), gcnew SolidBrush(Ui::OnNavy), 38, 118);
    g->FillPath(gcnew SolidBrush(Ui::Gold), Widgets::rounded(RectangleF(44, 176, 56, 4), 2)); // gold accent
    g->DrawString("Sign in to manage students, courses, grades\nand fees in one place.",
                  Ui::font(11.5f), gcnew SolidBrush(Color::FromArgb(220, Ui::OnNavy)), 42, 190);
    array<String^>^ points = {"Course requests and approvals", "Grades, transcripts and CGPA",
                              "Fees, payments and reports"};
    auto icon = Widgets::iconFont(11);
    auto text = Ui::font(10.5f);
    for (int i = 0; i < points->Length; ++i)
    {
        float y = 280.0f + i * 36;
        g->FillEllipse(gcnew SolidBrush(Color::FromArgb(40, 255, 255, 255)), 42.0f, y - 2, 26.0f, 26.0f);
        g->DrawString(L"\uE73E", icon, gcnew SolidBrush(Ui::Gold), 47, y + 3);
        g->DrawString(points[i], text, gcnew SolidBrush(Ui::OnNavy), 78, y + 1);
    }
    g->DrawString(L"LEARN   \u2022   GROW   \u2022   SUCCEED", Ui::semibold(9),
                  gcnew SolidBrush(Ui::Gold), 42, (float)r.Height - 56);
}

void paintBottomLine(Object^ sender, PaintEventArgs^ e)
{
    auto c = safe_cast<Control^>(sender);
    e->Graphics->DrawLine(gcnew Pen(Ui::Border), 0, c->Height - 1, c->Width, c->Height - 1);
}

void paintSidebarLogo(Object^, PaintEventArgs^ e)
{
    drawLogo(e->Graphics, 28, 26, 22);
}

Label^ makeLabel(String^ text, Drawing::Font^ font, Color colour, int x, int y)
{
    auto l = gcnew Label();
    l->Text = text;
    l->Font = font;
    l->ForeColor = colour;
    l->AutoSize = true;
    l->Location = Point(x, y);
    return l;
}
} // namespace

// =============================================================================
// LoginForm (UC01)
// =============================================================================
LoginForm::LoginForm()
{
    Text = "UARMS - Log in";
    // Full screen, with the log-in card kept in the middle.
    StartPosition = FormStartPosition::CenterScreen;
    Size = Drawing::Size(1280, 780);
    MinimumSize = Drawing::Size(1000, 640);
    WindowState = FormWindowState::Maximized;
    Font = Ui::font(10.0f);
    BackColor = Ui::Light;

    card = gcnew Card();
    card->Size = Drawing::Size(940, 560);
    card->Padding = Windows::Forms::Padding(0);
    Controls->Add(card);
    Resize += gcnew EventHandler(this, &LoginForm::onResize);
    Shown += gcnew EventHandler(this, &LoginForm::onResize);

    // Left: indigo welcome panel (drawn in paintLoginHero)
    auto hero = gcnew Panel();
    hero->Dock = DockStyle::Left;
    hero->Width = 450;
    hero->Paint += gcnew PaintEventHandler(&paintLoginHero);

    // Right: the sign-in form
    auto form = gcnew Panel();
    form->Dock = DockStyle::Fill;
    form->BackColor = Color::White;
    const int x = 52, w = 386;
    form->Controls->Add(makeLabel("Sign in to UARMS", Ui::bold(21), Ui::Ink, x - 3, 58));
    form->Controls->Add(makeLabel("Access your dashboard and stay in control.", Ui::font(10.5f),
                                  Ui::Muted, x, 104));

    auto bold = Ui::semibold(10);
    form->Controls->Add(makeLabel("Username", bold, Ui::Ink, x, 156));
    username = gcnew TextBox();
    username->Font = Ui::font(10.5f);
    Panel^ userFrame = Widgets::inputFrame(username, w);
    userFrame->Location = Point(x, 180);
    form->Controls->Add(userFrame);

    form->Controls->Add(makeLabel("Password", bold, Ui::Ink, x, 238));
    password = gcnew TextBox();
    password->Font = Ui::font(10.5f);
    password->UseSystemPasswordChar = true;
    Panel^ passwordFrame = Widgets::inputFrame(password, w);
    passwordFrame->Location = Point(x, 262);
    auto eye = gcnew Button();
    eye->Text = L"\uE7B3"; // show / hide the password
    eye->Font = Widgets::iconFont(11);
    eye->ForeColor = Ui::Muted;
    eye->FlatStyle = FlatStyle::Flat;
    eye->FlatAppearance->BorderSize = 0;
    eye->FlatAppearance->MouseOverBackColor = Color::White;
    eye->FlatAppearance->MouseDownBackColor = Color::White;
    eye->Dock = DockStyle::Right;
    eye->Width = 30;
    eye->TabStop = false;
    eye->Cursor = Cursors::Hand;
    eye->Click += gcnew EventHandler(this, &LoginForm::onTogglePassword);
    passwordFrame->Controls->Add(eye);
    form->Controls->Add(passwordFrame);

    message = gcnew Label();
    message->ForeColor = Ui::Maroon;
    message->Location = Point(x, 312);
    message->Size = Drawing::Size(w, 40);

    auto login = gcnew Button();
    login->Text = "Sign In";
    Widgets::stylePrimary(login);
    login->AutoSize = false;
    login->Font = Ui::semibold(11);
    login->Location = Point(x, 356);
    login->Size = Drawing::Size(w, 46);
    login->Region = gcnew Drawing::Region(Widgets::rounded(RectangleF(0, 0, (float)w, 46), 8));
    login->Click += gcnew EventHandler(this, &LoginForm::onLogin);
    AcceptButton = login;

    auto help = gcnew Label();
    help->Text = "Forgot your password? Ask the Registry to reset it.";
    help->ForeColor = Ui::Navy;
    help->TextAlign = ContentAlignment::MiddleCenter;
    help->Location = Point(x, 414);
    help->Size = Drawing::Size(w, 24);

    form->Controls->Add(message);
    form->Controls->Add(login);
    form->Controls->Add(help);

    card->Controls->Add(form);
    card->Controls->Add(hero);
    Widgets::setPlaceholder(username, "Enter your username");
    Widgets::setPlaceholder(password, "Enter your password");
}

void LoginForm::onResize(Object^, EventArgs^)
{
    card->Location = Point(Math::Max(0, (ClientSize.Width - card->Width) / 2),
                           Math::Max(0, (ClientSize.Height - card->Height) / 2));
}

void LoginForm::onTogglePassword(Object^, EventArgs^)
{
    password->UseSystemPasswordChar = !password->UseSystemPasswordChar;
    password->Focus();
}

void LoginForm::onLogin(Object^, EventArgs^)
{
    message->Text = "";
    Cursor = Cursors::WaitCursor;
    try
    {
        AuthService::getInstance()->login(username->Text, password->Text);
        DialogResult = Windows::Forms::DialogResult::OK;
        Close();
    }
    catch (ValidationException^ e)
    {
        message->Text = e->Message;
        password->SelectAll();
        password->Focus();
    }
    catch (DatabaseException^ e)
    {
        message->Text = "Cannot reach the database. Is MySQL running?";
        Ui::error(e);
    }
    catch (Exception^ e)
    {
        Ui::error(e);
    }
    finally
    {
        Cursor = Cursors::Default;
    }
}

// 
// MainForm
// 
MainForm::MainForm(Person^ person, String^ startPage) : user(person)
{
    Text = "UARMS - " + user->getFullName() + " (" + EnumText::toText(user->getRole()) + ")";
    StartPosition = FormStartPosition::CenterScreen;
    Size = Drawing::Size(1280, 780);
    MinimumSize = Drawing::Size(1100, 680);
    WindowState = FormWindowState::Maximized; // full screen, like the login window
    Font = Ui::font(9.5f);
    BackColor = Ui::Light;

    // ---- Sidebar: logo and the role's menu (Figures 2a and 2b)
    auto sidebar = gcnew Panel();
    sidebar->Dock = DockStyle::Left;
    sidebar->Width = Ui::SidebarWidth;
    sidebar->BackColor = Ui::Navy;
    auto logo = gcnew Panel();
    logo->Dock = DockStyle::Top;
    logo->Height = 92;
    logo->Paint += gcnew PaintEventHandler(&paintSidebarLogo);
    // The menu scrolls with the mouse wheel when it is taller than the window. It is made wider than
    // its holder by a scroll bar's width, so the scroll bar itself is cut off and stays out of sight.
    auto menuHolder = gcnew Panel();
    menuHolder->Size = Drawing::Size(Ui::SidebarWidth, 600);
    menu = gcnew FlowLayoutPanel();
    menu->FlowDirection = FlowDirection::TopDown;
    menu->WrapContents = false;
    menu->AutoScroll = true;
    menu->Padding = Windows::Forms::Padding(14, 0, 10, 14);
    menu->Bounds = Rectangle(0, 0, Ui::SidebarWidth + SystemInformation::VerticalScrollBarWidth, 600);
    menu->Anchor = AnchorStyles::Top | AnchorStyles::Bottom | AnchorStyles::Left | AnchorStyles::Right;
    menuHolder->Controls->Add(menu);
    menuHolder->Dock = DockStyle::Fill;
    sidebar->Controls->Add(menuHolder);
    sidebar->Controls->Add(logo);

    // ---- Top bar: search (Registry) or today's date, and who is logged in
    auto top = gcnew Panel();
    top->Dock = DockStyle::Top;
    top->Height = Ui::TopBarHeight;
    top->BackColor = Color::White;
    top->Paint += gcnew PaintEventHandler(&paintBottomLine);
    if (user->getRole() == Role::Admin)
    {
        searchBox = gcnew TextBox();
        searchBox->Font = Ui::font(10.0f);
        searchBox->KeyDown += gcnew KeyEventHandler(this, &MainForm::onSearch);
        Panel^ frame = Widgets::inputFrame(searchBox, 440);
        auto glass = gcnew Label();
        glass->Text = L"\uE721";
        glass->Font = Widgets::iconFont(11);
        glass->ForeColor = Ui::Muted;
        glass->Dock = DockStyle::Left;
        glass->Width = 28;
        frame->Controls->Add(glass);
        frame->Location = Point(30, 16);
        top->Controls->Add(frame);
        Widgets::setPlaceholder(searchBox, "Search students by name or index number...");
    }
    else
        top->Controls->Add(makeLabel(DateTime::Today.ToString("dddd, d MMMM yyyy"),
                                     Ui::font(10.5f), Ui::Muted, 32, 26));

    auto who = gcnew FlowLayoutPanel();
    who->Dock = DockStyle::Right;
    who->AutoSize = true;
    who->WrapContents = false;
    who->Padding = Windows::Forms::Padding(0, 15, 22, 0);
    who->Cursor = Cursors::Hand;
    auto avatar = gcnew Avatar(user->getFullName(), 44);
    avatar->Margin = Windows::Forms::Padding(0, 0, 10, 0);
    auto names = gcnew Panel();
    names->Size = Drawing::Size(190, 44);
    String^ role = EnumText::toText(user->getRole());
    auto head = dynamic_cast<HeadOfDepartment^>(user);
    if (head != nullptr && head->HeadedDepartment != nullptr)
        role += " (" + head->HeadedDepartment->Code + ")";
    names->Controls->Add(makeLabel(user->getFullName(), Ui::semibold(10.5f), Ui::Ink, 0, 1));
    names->Controls->Add(makeLabel(role, Ui::font(9.0f), Ui::Muted, 1, 23));
    auto chevron = gcnew Label();
    chevron->Text = L"\uE70D";
    chevron->Font = Widgets::iconFont(10);
    chevron->ForeColor = Ui::Ink;
    chevron->Size = Drawing::Size(24, 44);
    chevron->TextAlign = ContentAlignment::MiddleCenter;
    who->Controls->Add(avatar);
    who->Controls->Add(names);
    who->Controls->Add(chevron);
    top->Controls->Add(who);

    // Menu under the name: profile, change password, log out
    userMenu = gcnew Windows::Forms::ContextMenuStrip();
    userMenu->Font = Ui::font(10.0f);
    userMenu->Items->Add("My profile", nullptr, gcnew EventHandler(this, &MainForm::onProfile));
    userMenu->Items->Add("Change password", nullptr, gcnew EventHandler(this, &MainForm::onChangePassword));
    userMenu->Items->Add("Appearance...", nullptr, gcnew EventHandler(this, &MainForm::onAppearance));
    if (AuthService::getInstance()->can(Permission::ManageSettings, nullptr))
        userMenu->Items->Add("Institution...", nullptr, gcnew EventHandler(this, &MainForm::onInstitution));
    userMenu->Items->Add(gcnew ToolStripSeparator());
    userMenu->Items->Add("Log out", nullptr, gcnew EventHandler(this, &MainForm::onLogout));
    for each (Control^ c in gcnew array<Control^>{who, avatar, names, chevron})
        c->Click += gcnew EventHandler(this, &MainForm::onUserClick);
    for each (Control^ c in names->Controls)
        c->Click += gcnew EventHandler(this, &MainForm::onUserClick);

    content = gcnew Panel();
    content->Dock = DockStyle::Fill;
    content->BackColor = Ui::Light;

    Controls->Add(content);
    Controls->Add(top);
    Controls->Add(sidebar);

    // "-" starts a heading
    for each (String^ entry in menuFor(user))
    {
        if (entry->StartsWith("-"))
            addMenuHeading(entry->Substring(1));
        else
            addMenu(entry);
    }
    show(String::IsNullOrEmpty(startPage) ? "Dashboard" : startPage);
}

array<String^>^ MainForm::menuFor(Person^ user)
{
    Role role = user->getRole();
    if (role == Role::Student)
        return gcnew array<String^>{"Dashboard", "My profile", "-Studies", "My courses", "My transcript", "My fees"};
    if (role == Role::HeadOfDepartment)
        return gcnew array<String^>{"Dashboard", "My profile", "-Teaching", "My classes", "Course requests",
                                    "Approvals"};
    if (role == Role::Lecturer)
        return gcnew array<String^>{"Dashboard", "My profile", "-Teaching", "My classes", "Course requests"};
    return gcnew array<String^>{"Dashboard", "My profile", "-People", "Students", "Register student", "Faculty",
                                "Admin staff", "User accounts", "-Catalogue", "Departments", "Programmes", "Courses",
                                "Semesters", "Course offerings", "-Records", "Enrollments", "Fee items", "Payments",
                                "Reports", "Audit log"};
}

String^ MainForm::subtitleFor(String^ page)
{
    if (page == "Students") return "Manage student records across all programmes. Double-click a student to edit.";
    if (page == "Faculty") return "Lecturers, their departments, ranks and qualifications.";
    if (page == "Admin staff") return "Registry and administration staff.";
    if (page == "User accounts") return "Logins for students, lecturers and staff.";
    if (page == "Departments") return "Academic departments and their heads.";
    if (page == "Programmes") return "Degree programmes and their curricula.";
    if (page == "Courses") return "The course catalogue, credits and prerequisites.";
    if (page == "Semesters") return "The academic calendar and registration windows.";
    if (page == "Course offerings") return "Courses taught each semester, with lecturers and seats.";
    if (page == "Enrollments") return "Course requests, approvals and registrations (Figure 7).";
    if (page == "Fee items") return "What each programme is billed per semester.";
    if (page == "Payments") return "Fee payments recorded by the Registry.";
    if (page == "Audit log") return "Who changed what, and when.";
    if (page == "My courses") return "Your course requests and registrations.";
    if (page == "My transcript") return "Your grades, semester GPA and CGPA.";
    if (page == "My fees") return "What you have been billed and have paid each semester.";
    if (page == "My classes") return "The courses you teach. Open one to see the class list and enter grades.";
    if (page == "Course requests") return "Request courses for students and follow their status.";
    if (page == "Approvals") return "Requests waiting for your decision as head of department.";
    return "";
}

void MainForm::addMenuHeading(String^ text)
{
    auto l = gcnew Label();
    l->Text = text->ToUpperInvariant();
    l->ForeColor = Ui::mix(Ui::OnNavy, Ui::Navy, 0.4f);
    l->Font = Ui::semibold(8.5f);
    l->Margin = Windows::Forms::Padding(14, 12, 0, 4);
    l->AutoSize = true;
    menu->Controls->Add(l);
}

void MainForm::addMenu(String^ text)
{
    auto b = gcnew Button();
    b->Text = text; // also read by screen readers; the button is drawn in onMenuPaint
    b->Tag = text;
    b->Size = Drawing::Size(Ui::SidebarWidth - 30, Ui::MenuItemHeight);
    b->FlatStyle = FlatStyle::Flat;
    b->FlatAppearance->BorderSize = 0;
    b->BackColor = Ui::Navy;
    b->ForeColor = Ui::OnNavy;
    b->Cursor = Cursors::Hand;
    b->Margin = Windows::Forms::Padding(0, 2, 0, 2);
    b->Click += gcnew EventHandler(this, &MainForm::onMenuClick);
    b->Paint += gcnew PaintEventHandler(this, &MainForm::onMenuPaint);
    b->MouseEnter += gcnew EventHandler(this, &MainForm::onMenuHover);
    b->MouseLeave += gcnew EventHandler(this, &MainForm::onMenuHover);
    menu->Controls->Add(b);
}

void MainForm::onMenuPaint(Object^ sender, PaintEventArgs^ e)
{
    auto b = safe_cast<Button^>(sender);
    String^ page = safe_cast<String^>(b->Tag);
    bool active = page->Equals(currentPage);
    bool hover = b->ClientRectangle.Contains(b->PointToClient(Control::MousePosition));
    Graphics^ g = e->Graphics;
    g->SmoothingMode = SmoothingMode::AntiAlias;
    g->Clear(Ui::Navy);
    if (active || hover)
        g->FillRectangle(gcnew SolidBrush(Ui::mix(Ui::Navy, Ui::OnNavy, active ? 0.18f : 0.09f)), b->ClientRectangle);
    Color fore = active ? Ui::OnNavy : Ui::mix(Ui::OnNavy, Ui::Navy, 0.15f);
    TextRenderer::DrawText(g, Widgets::iconFor(page), Widgets::iconFont(12), Rectangle(14, 0, 26, b->Height), fore,
                           TextFormatFlags::VerticalCenter | TextFormatFlags::HorizontalCenter);
    TextRenderer::DrawText(g, b->Text, (active ? Ui::semibold(10.5f) : Ui::font(10.5f)),
                           Rectangle(50, 0, b->Width - 54, b->Height), fore,
                           TextFormatFlags::VerticalCenter | TextFormatFlags::Left | TextFormatFlags::EndEllipsis);
}

void MainForm::onMenuHover(Object^ sender, EventArgs^)
{
    safe_cast<Control^>(sender)->Invalidate();
}

void MainForm::onMenuClick(Object^ sender, EventArgs^)
{
    show(safe_cast<String^>(safe_cast<Button^>(sender)->Tag));
}

void MainForm::onUserClick(Object^ sender, EventArgs^)
{
    auto c = safe_cast<Control^>(sender);
    userMenu->Show(c, Point(0, c->Height));
}

void MainForm::onAppearance(Object^, EventArgs^)
{
    auto d = gcnew AppearanceDialog();
    if (d->ShowDialog(this) != Windows::Forms::DialogResult::OK)
        return;
    Theme::save(d->SchemeName, d->MainColour, d->AccentColour);
    // Pages read the colours when they are built, so the window is rebuilt (see main.cpp).
    ReopenPage = currentPage;
    DialogResult = Windows::Forms::DialogResult::Yes;
    Close();
}

/// The institution name printed on reports, shared by everyone using this database.
void MainForm::onInstitution(Object^, EventArgs^)
{
    try
    {
        auto auth = AuthService::getInstance();
        auth->demand(Permission::ManageSettings, nullptr);
        String^ old = AppSettings::institutionName();
        auto d = gcnew FieldDialog("Institution");
        d->addText("name", "Institution name *", old);
        d->addNote("Printed at the top of transcripts and every report.");
        while (d->showOk())
        {
            try
            {
                AppSettings::setInstitutionName(d->text("name"));
                Ui::audit("UPDATE", "app_settings", 0, old, AppSettings::institutionName());
                return;
            }
            catch (Exception^ e)
            {
                Ui::error(e);
            }
        }
    }
    catch (Exception^ e)
    {
        Ui::error(e);
    }
}

void MainForm::onProfile(Object^, EventArgs^)
{
    show("My profile");
}

void MainForm::onSearch(Object^, KeyEventArgs^ e)
{
    if (e->KeyCode != Keys::Enter)
        return;
    e->SuppressKeyPress = true;
    show("Students");
    auto page = content->Controls->Count > 0 ? dynamic_cast<StudentsPage^>(content->Controls[0]) : nullptr;
    if (page != nullptr)
        page->searchFor(searchBox->Text->Trim());
}

void MainForm::showPage(String^ page)
{
    show(page);
}

void MainForm::show(String^ page)
{
    Cursor = Cursors::WaitCursor;
    try
    {
        Control^ control = createPage(page);
        for each (Control^ old in content->Controls)
            delete old; // pages are recreated each time so they always show fresh data
        content->Controls->Clear();
        content->Controls->Add(control);
        auto grid = dynamic_cast<GridPage^>(control);
        if (grid != nullptr)
        {
            grid->setSubtitle(subtitleFor(page));
            grid->safeReload();
        }
        currentPage = page;
        for each (Control^ c in menu->Controls)
            c->Invalidate();
    }
    catch (Exception^ e)
    {
        Ui::error(e);
    }
    finally
    {
        Cursor = Cursors::Default;
    }
}

Control^ MainForm::createPage(String^ page)
{
    Person^ me = AuthService::getInstance()->currentPerson();
    if (page == "Dashboard")
        return gcnew DashboardPage(me);
    if (page == "My profile")
        return gcnew ProfilePage(me);
    if (page == "My courses")
        return gcnew MyCoursesPage(safe_cast<Student^>(me));
    if (page == "My transcript")
        return gcnew TranscriptPage(safe_cast<Student^>(me));
    if (page == "My fees")
        return gcnew MyFeesPage(safe_cast<Student^>(me));
    if (page == "My classes")
        return gcnew MyClassesPage(safe_cast<Faculty^>(me));
    if (page == "Course requests")
        return gcnew EnrollmentsPage(EnrollmentView::Lecturer);
    if (page == "Approvals")
        return gcnew EnrollmentsPage(EnrollmentView::Approvals);
    if (page == "Students")
        return gcnew StudentsPage();
    if (page == "Register student")
        return gcnew StudentRegistrationPage();
    if (page == "Faculty")
        return gcnew FacultyPage();
    if (page == "Admin staff")
        return gcnew AdminStaffPage();
    if (page == "User accounts")
        return gcnew AccountsPage();
    if (page == "Departments")
        return gcnew DepartmentsPage();
    if (page == "Programmes")
        return gcnew ProgrammesPage();
    if (page == "Courses")
        return gcnew CoursesPage();
    if (page == "Semesters")
        return gcnew SemestersPage();
    if (page == "Course offerings")
        return gcnew OfferingsPage();
    if (page == "Enrollments")
        return gcnew EnrollmentsPage(EnrollmentView::Registry);
    if (page == "Fee items")
        return gcnew FeeItemsPage();
    if (page == "Payments")
        return gcnew PaymentsPage();
    if (page == "Reports")
        return gcnew ReportsPage();
    if (page == "Audit log")
        return gcnew AuditPage();
    throw gcnew ArgumentException("Unknown page " + page);
}

void MainForm::onChangePassword(Object^, EventArgs^)
{
    auto d = gcnew FieldDialog("Change password");
    d->addPassword("old", "Current password");
    d->addPassword("new", "New password");
    d->addPassword("again", "New password again");
    d->addNote("At least 6 characters, with a letter and a digit.");
    while (d->showOk())
    {
        try
        {
            String^ fresh = d->text("new");
            if (!String::Equals(fresh, d->text("again")))
                throw gcnew ValidationException("The two new passwords are different.");
            AuthService::getInstance()->changePassword(d->text("old"), fresh);
            Ui::info("Your password has been changed.");
            return;
        }
        catch (Exception^ e)
        {
            Ui::error(e);
        }
    }
}

void MainForm::onLogout(Object^, EventArgs^)
{
    DialogResult = Windows::Forms::DialogResult::Retry;
    Close();
}

// 
// ProfilePage (UC02)
// 
ProfilePage::ProfilePage(Person^ person)
{
    Dock = DockStyle::Fill;
    BackColor = Ui::Light;
    Padding = Windows::Forms::Padding(28, 18, 28, 18);
    AutoScroll = true;

    auto header = gcnew Panel();
    header->Dock = DockStyle::Top;
    header->Height = 82;
    header->Controls->Add(makeLabel("My profile", Ui::bold(Ui::TitleSize), Ui::Ink, 0, 0));
    header->Controls->Add(makeLabel("Your personal and academic details. To correct any of them, contact the Registry.",
                                    Ui::font(10), Ui::Muted, 3, 46));

    // Identity card: initials, name and role
    auto identity = gcnew Card();
    identity->Dock = DockStyle::Top;
    identity->Height = 140;
    auto avatar = gcnew Avatar(person->getFullName(), 92);
    avatar->Location = Point(24, 24);
    identity->Controls->Add(avatar);
    identity->Controls->Add(makeLabel(person->getFullName(), Ui::bold(Ui::TitleSize),
                                      Ui::Ink, 132, 30));
    auto pill = gcnew Label();
    pill->Text = EnumText::toText(person->getRole());
    pill->Font = Ui::semibold(9.5f);
    pill->ForeColor = Ui::Navy;
    pill->BackColor = Ui::Tint;
    pill->AutoSize = true;
    pill->Padding = Windows::Forms::Padding(10, 4, 10, 4);
    pill->Location = Point(136, 80);
    identity->Controls->Add(pill);

    // Details card: the lines from the virtual displayProfile (Student, Faculty,
    // HeadOfDepartment and AdminStaff each add their own after the Person part).
    auto text = gcnew System::Text::StringBuilder();
    person->displayProfile(text);
    auto details = gcnew Card();
    details->Dock = DockStyle::Top;
    details->Padding = Windows::Forms::Padding(24, 18, 24, 18);
    auto table = gcnew TableLayoutPanel();
    table->Dock = DockStyle::Top;
    table->AutoSize = true;
    table->ColumnCount = 2;
    table->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Absolute, 220));
    table->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 100));
    table->BackColor = Color::White;
    auto labelFont = Ui::font(10);
    auto valueFont = Ui::semibold(10);
    for each (String^ line in text->ToString()->Split(gcnew array<wchar_t>{'\n'}))
    {
        String^ l = line->TrimEnd();
        if (l->Length <= 24)
            continue;
        String^ label = l->Substring(0, 24)->Trim();
        if (label == "Name" || label == "Role")
            continue; // already on the identity card
        int row = table->RowCount++;
        table->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 34));
        Label^ a = makeLabel(label, labelFont, Ui::Muted, 0, 0);
        Label^ b = makeLabel(l->Substring(24)->Trim(), valueFont, Ui::Ink, 0, 0);
        a->Anchor = AnchorStyles::Left;
        b->Anchor = AnchorStyles::Left;
        table->Controls->Add(a, 0, row);
        table->Controls->Add(b, 1, row);
    }
    details->Controls->Add(table);
    details->Height = table->RowCount * 34 + details->Padding.Vertical + 6;

    auto gap = gcnew Panel();
    gap->Dock = DockStyle::Top;
    gap->Height = 16;
    Controls->Add(details);
    Controls->Add(gap);
    Controls->Add(identity);
    Controls->Add(header);
}
} // namespace UARMS
