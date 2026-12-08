// LoginForm, MainForm and ProfilePage.
#include "ui/Forms.h"
#include "core/Exceptions.h"
#include "data/DatabaseManager.h"
#include "data/Repositories.h"
#include "services/AuthService.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace UARMS
{
// =============================================================================
// LoginForm (UC01)
// =============================================================================
LoginForm::LoginForm()
{
    Text = "UARMS - Log in";
    // Full screen, with the log-in card (420 x 330) kept in the middle.
    StartPosition = FormStartPosition::CenterScreen;
    Size = Drawing::Size(1280, 780);
    MinimumSize = Drawing::Size(520, 440);
    WindowState = FormWindowState::Maximized;
    Font = gcnew Drawing::Font("Segoe UI", 10.0f);
    BackColor = Ui::Light;

    card = gcnew Panel();
    card->Size = Drawing::Size(420, 330);
    card->BackColor = Color::White;
    card->BorderStyle = BorderStyle::FixedSingle;
    Controls->Add(card);
    Resize += gcnew EventHandler(this, &LoginForm::onResize);
    Shown += gcnew EventHandler(this, &LoginForm::onResize);

    auto banner = gcnew Panel();
    banner->Dock = DockStyle::Top;
    banner->Height = 92;
    banner->BackColor = Ui::Navy;
    auto name = gcnew Label();
    name->Text = "UARMS";
    name->Font = gcnew Drawing::Font("Segoe UI Semibold", 22.0f);
    name->ForeColor = Color::White;
    name->AutoSize = true;
    name->Location = Point(24, 12);
    auto subtitle = gcnew Label();
    subtitle->Text = "University Academic Records Management System";
    subtitle->ForeColor = Color::FromArgb(210, 220, 235);
    subtitle->AutoSize = true;
    subtitle->Location = Point(27, 58);
    banner->Controls->Add(name);
    banner->Controls->Add(subtitle);

    auto userLabel = gcnew Label();
    userLabel->Text = "Username";
    userLabel->AutoSize = true;
    userLabel->Location = Point(40, 112);
    username = gcnew TextBox();
    username->Location = Point(40, 134);
    username->Width = 340;

    auto passwordLabel = gcnew Label();
    passwordLabel->Text = "Password";
    passwordLabel->AutoSize = true;
    passwordLabel->Location = Point(40, 170);
    password = gcnew TextBox();
    password->Location = Point(40, 192);
    password->Width = 340;
    password->UseSystemPasswordChar = true;

    message = gcnew Label();
    message->ForeColor = Ui::Maroon;
    message->Location = Point(40, 226);
    message->Size = Drawing::Size(340, 40);

    auto login = gcnew Button();
    login->Text = "Log in";
    login->Location = Point(40, 272);
    login->Size = Drawing::Size(340, 36);
    login->BackColor = Ui::Navy;
    login->ForeColor = Color::White;
    login->FlatStyle = FlatStyle::Flat;
    login->Click += gcnew EventHandler(this, &LoginForm::onLogin);
    AcceptButton = login;

    card->Controls->Add(banner);
    card->Controls->Add(userLabel);
    card->Controls->Add(username);
    card->Controls->Add(passwordLabel);
    card->Controls->Add(password);
    card->Controls->Add(message);
    card->Controls->Add(login);
}

void LoginForm::onResize(Object^, EventArgs^)
{
    card->Location = Point(Math::Max(0, (ClientSize.Width - card->Width) / 2),
                           Math::Max(0, (ClientSize.Height - card->Height) / 2));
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

// =============================================================================
// MainForm
// =============================================================================
MainForm::MainForm(Person^ user)
{
    Text = "UARMS - " + user->getFullName() + " (" + EnumText::toText(user->getRole()) + ")";
    StartPosition = FormStartPosition::CenterScreen;
    Size = Drawing::Size(1280, 780);
    MinimumSize = Drawing::Size(980, 600);
    WindowState = FormWindowState::Maximized; // full screen, like the login window
    Font = gcnew Drawing::Font("Segoe UI", 9.5f);

    // Header: who is logged in, Change password, Log out
    auto header = gcnew Panel();
    header->Dock = DockStyle::Top;
    header->Height = 56;
    header->BackColor = Ui::Navy;
    auto title = gcnew Label();
    title->Text = "UARMS";
    title->Font = gcnew Drawing::Font("Segoe UI Semibold", 16.0f);
    title->ForeColor = Color::White;
    title->AutoSize = true;
    title->Location = Point(16, 12);
    auto who = gcnew Label();
    who->Text = user->getFullName() + "   |   " + EnumText::toText(user->getRole());
    auto head = dynamic_cast<HeadOfDepartment^>(user);
    if (head != nullptr && head->HeadedDepartment != nullptr)
        who->Text += " (" + head->HeadedDepartment->Code + ")";
    who->ForeColor = Color::FromArgb(210, 220, 235);
    who->AutoSize = true;
    who->Location = Point(120, 20);
    auto buttons = gcnew FlowLayoutPanel();
    buttons->Dock = DockStyle::Right;
    buttons->Width = 300;
    buttons->FlowDirection = FlowDirection::RightToLeft;
    buttons->Padding = Windows::Forms::Padding(0, 12, 12, 0);
    auto logout = gcnew Button();
    logout->Text = "Log out";
    logout->Size = Drawing::Size(100, 30);
    logout->BackColor = Color::White;
    logout->Click += gcnew EventHandler(this, &MainForm::onLogout);
    auto change = gcnew Button();
    change->Text = "Change password";
    change->Size = Drawing::Size(140, 30);
    change->BackColor = Color::White;
    change->Click += gcnew EventHandler(this, &MainForm::onChangePassword);
    buttons->Controls->Add(logout);
    buttons->Controls->Add(change);
    header->Controls->Add(buttons);
    header->Controls->Add(title);
    header->Controls->Add(who);

    // Menu on the left, page on the right
    menu = gcnew FlowLayoutPanel();
    menu->Dock = DockStyle::Left;
    menu->Width = 210;
    menu->FlowDirection = FlowDirection::TopDown;
    menu->WrapContents = false;
    menu->AutoScroll = true;
    menu->BackColor = Ui::Light;
    menu->Padding = Windows::Forms::Padding(8, 10, 8, 10);

    content = gcnew Panel();
    content->Dock = DockStyle::Fill;
    content->BackColor = Color::White;

    Controls->Add(content);
    Controls->Add(menu);
    Controls->Add(header);

    // The menu depends on the role (Figures 2a and 2b). "-" starts a heading.
    for each (String^ entry in menuFor(user))
    {
        if (entry->StartsWith("-"))
            addMenuHeading(entry->Substring(1));
        else
            addMenu(entry);
    }
    show(user->getRole() == Role::Student ? "My courses"
         : user->getRole() == Role::Admin ? "Students"
                                          : "My classes");
}

array<String^>^ MainForm::menuFor(Person^ user)
{
    Role role = user->getRole();
    if (role == Role::Student)
        return gcnew array<String^>{"My profile", "-Studies", "My courses", "My transcript", "My fees"};
    if (role == Role::HeadOfDepartment)
        return gcnew array<String^>{"My profile", "-Teaching", "My classes", "Course requests", "Approvals"};
    if (role == Role::Lecturer)
        return gcnew array<String^>{"My profile", "-Teaching", "My classes", "Course requests"};
    return gcnew array<String^>{"My profile", "-People", "Students", "Register student", "Faculty", "Admin staff", "User accounts",
                                "-Catalogue", "Departments", "Programmes", "Courses", "Semesters", "Course offerings",
                                "-Records", "Enrollments", "Fee items", "Payments", "Reports", "Audit log"};
}

void MainForm::addMenuHeading(String^ text)
{
    auto l = gcnew Label();
    l->Text = text->ToUpperInvariant();
    l->ForeColor = Color::Gray;
    l->Font = gcnew Drawing::Font("Segoe UI Semibold", 8.5f);
    l->Margin = Windows::Forms::Padding(6, 14, 0, 2);
    l->AutoSize = true;
    menu->Controls->Add(l);
}

void MainForm::addMenu(String^ text)
{
    auto b = gcnew Button();
    b->Text = text;
    b->Tag = text;
    b->Width = 188;
    b->Height = 34;
    b->TextAlign = ContentAlignment::MiddleLeft;
    b->FlatStyle = FlatStyle::Flat;
    b->FlatAppearance->BorderSize = 0;
    b->BackColor = Ui::Light;
    b->Margin = Windows::Forms::Padding(0, 1, 0, 1);
    b->Click += gcnew EventHandler(this, &MainForm::onMenuClick);
    menu->Controls->Add(b);
}

void MainForm::onMenuClick(Object^ sender, EventArgs^)
{
    show(safe_cast<String^>(safe_cast<Button^>(sender)->Tag));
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
            grid->safeReload();

        for each (Control^ c in menu->Controls)
        {
            auto b = dynamic_cast<Button^>(c);
            if (b == nullptr)
                continue;
            bool active = page->Equals(b->Tag);
            b->BackColor = active ? Ui::Navy : Ui::Light;
            b->ForeColor = active ? Color::White : Color::Black;
        }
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

// =============================================================================
// ProfilePage (UC02)
// =============================================================================
ProfilePage::ProfilePage(Person^ person)
{
    Dock = DockStyle::Fill;
    BackColor = Color::White;
    Padding = Windows::Forms::Padding(16, 12, 16, 12);

    auto heading = gcnew Label();
    heading->Text = "My profile";
    heading->Font = gcnew Drawing::Font("Segoe UI Semibold", 15.0f);
    heading->ForeColor = Ui::Navy;
    heading->Dock = DockStyle::Top;
    heading->Height = 40;

    // displayProfile is virtual: Student, Faculty, HeadOfDepartment and AdminStaff
    // each add their own lines after the shared Person part.
    auto text = gcnew System::Text::StringBuilder();
    person->displayProfile(text);

    auto box = gcnew TextBox();
    box->Multiline = true;
    box->ReadOnly = true;
    box->BorderStyle = Windows::Forms::BorderStyle::None;
    box->BackColor = Color::White;
    box->Font = gcnew Drawing::Font("Consolas", 10.5f);
    box->ScrollBars = ScrollBars::Vertical;
    box->Dock = DockStyle::Fill;
    box->Text = text->ToString()->Replace("\r\n", "\n")->Replace("\n", "\r\n");

    auto note = gcnew Label();
    note->Text = "To correct any of these details, contact the Registry.";
    note->ForeColor = Color::DimGray;
    note->Dock = DockStyle::Bottom;
    note->Height = 26;

    Controls->Add(box);
    Controls->Add(note);
    Controls->Add(heading);
}
} // namespace UARMS
