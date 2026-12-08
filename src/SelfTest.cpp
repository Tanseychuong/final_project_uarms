#include "SelfTest.h"
#include "core/Exceptions.h"
#include "data/DatabaseManager.h"
#include "data/Repositories.h"
#include "reports/Reports.h"
#include "services/AuthService.h"
#include "ui/Forms.h"
#include "ui/Theme.h"

using namespace System;
using namespace System::Windows::Forms;

namespace UARMS
{
namespace
{
int failures = 0;

/// shouldWork: 1 = must succeed, 0 = must be refused, -1 = only report what happened.
void report(String^ name, int shouldWork, Exception^ error)
{
    bool worked = error == nullptr;
    String^ detail = worked ? "" : "  [" + error->GetType()->Name + ": " + error->Message + "]";
    if (shouldWork < 0)
        Console::WriteLine("INFO " + name + (worked ? "  [ok]" : detail));
    else if (worked == (shouldWork == 1))
        Console::WriteLine("PASS " + name + detail);
    else
    {
        Console::WriteLine("FAIL " + name + (worked ? "  [it was allowed]" : detail));
        ++failures;
    }
}

#define STEP(name, shouldWork, ...)                                                                                    \
    try                                                                                                                \
    {                                                                                                                  \
        __VA_ARGS__;                                                                                                   \
        report(name, shouldWork, nullptr);                                                                             \
    }                                                                                                                  \
    catch (Exception ^ stepError)                                                                                      \
    {                                                                                                                  \
        report(name, shouldWork, stepError);                                                                           \
    }

Person^ as(String^ username, String^ password)
{
    AuthService::getInstance()->logout();
    Person^ p = AuthService::getInstance()->login(username, password);
    Console::WriteLine("-- logged in as " + username + " (" + EnumText::toText(p->getRole()) + ")");
    return p;
}

Enrollment^ enrollment(int id)
{
    return (gcnew EnrollmentRepository())->getById(id);
}

UserAccount^ me()
{
    return AuthService::getInstance()->currentUser();
}
} // namespace

int SelfTest::run(String^ connectionString, array<String^>^ args)
{
    auto builder = gcnew MySql::Data::MySqlClient::MySqlConnectionStringBuilder(connectionString);
    if (args->Length > 1 && !args[1]->StartsWith("--"))
        builder->Database = args[1];
    bool doWorkflow = Array::IndexOf(args, "--workflow") >= 0;
    if (doWorkflow && builder->Database->Equals("uarms", StringComparison::OrdinalIgnoreCase))
    {
        Console::WriteLine("--workflow changes data: run it on a scratch copy, not on 'uarms'.");
        return 2;
    }
    DatabaseManager::configure(builder->ConnectionString);
    Console::WriteLine("Database: " + builder->Database);

    failures = 0;
    int theme = Array::IndexOf(args, "--theme");
    if (theme >= 0 && theme + 1 < args->Length)
    {
        Drawing::Color m, a;
        if (!Theme::preset(args[theme + 1], m, a))
            throw gcnew ArgumentException("Unknown colour scheme: " + args[theme + 1]);
        Theme::apply(m, a);
    }
    int shots = Array::IndexOf(args, "--screenshots");
    if (shots >= 0 && shots + 1 < args->Length)
    {
        screenshots(args[shots + 1]);
        return 0;
    }
    pages();
    if (doWorkflow)
        workflow();
    AuthService::getInstance()->logout();
    Console::WriteLine(failures == 0 ? "ALL PASSED" : failures.ToString() + " FAILED");
    return failures == 0 ? 0 : 1;
}

int SelfTest::pages()
{
    auto auth = AuthService::getInstance();
    array<String^>^ logins = {"admin", "admin123", "kmensah", "faculty123", "easante", "faculty123",
                              "aowusu", "student123"};
    for (int i = 0; i < logins->Length; i += 2)
    {
        Person^ who;
        try
        {
            who = as(logins[i], logins[i + 1]);
        }
        catch (Exception^ e)
        {
            report("login " + logins[i], 1, e);
            continue;
        }
        auto host = gcnew Form();
        host->ShowInTaskbar = false;
        host->StartPosition = FormStartPosition::Manual;
        host->Location = Drawing::Point(-3000, -3000); // off screen
        host->Size = Drawing::Size(1200, 700);
        host->Show();
        for each (String^ page in MainForm::menuFor(who))
        {
            if (page->StartsWith("-"))
                continue;
            STEP("page " + page, 1, {
                Control^ control = MainForm::createPage(page);
                host->Controls->Clear();
                host->Controls->Add(control);
                auto grid = dynamic_cast<GridPage^>(control);
                if (grid != nullptr)
                    grid->reload();
            });
        }
        host->Close();
        auth->logout();
    }
    return failures;
}

namespace
{
void save(Form^ form, String^ path)
{
    auto bmp = gcnew Drawing::Bitmap(form->Width, form->Height);
    form->DrawToBitmap(bmp, Drawing::Rectangle(0, 0, form->Width, form->Height));
    bmp->Save(path, Drawing::Imaging::ImageFormat::Png);
    Console::WriteLine("saved " + path);
}

void offScreen(Form^ form)
{
    form->WindowState = FormWindowState::Normal;
    form->StartPosition = FormStartPosition::Manual;
    form->ShowInTaskbar = false;
    form->Location = Drawing::Point(-6000, -6000);
    form->Size = Drawing::Size(1600, 900);
}
} // namespace

void SelfTest::screenshots(String^ folder)
{
    IO::Directory::CreateDirectory(folder);
    auto login = gcnew LoginForm();
    offScreen(login);
    login->Show();
    Application::DoEvents();
    save(login, IO::Path::Combine(folder, "00_login.png"));
    login->Close();
    auto appearance = gcnew AppearanceDialog();
    appearance->StartPosition = FormStartPosition::Manual;
    appearance->Location = Drawing::Point(-6000, -6000);
    appearance->Show();
    Application::DoEvents();
    save(appearance, IO::Path::Combine(folder, "00_appearance.png"));
    appearance->Close();

    array<String^>^ logins = {"admin", "admin123", "kmensah", "faculty123", "aowusu", "student123"};
    for (int i = 0; i < logins->Length; i += 2)
    {
        Person^ who = as(logins[i], logins[i + 1]);
        auto main = gcnew MainForm(who);
        offScreen(main);
        main->Show();
        int n = 0;
        for each (String^ page in MainForm::menuFor(who))
        {
            if (page->StartsWith("-"))
                continue;
            main->showPage(page);
            Application::DoEvents();
            String^ name = String::Format("{0}_{1:00}_{2}.png", logins[i], ++n, page->Replace(" ", "_"));
            save(main, IO::Path::Combine(folder, name));
        }
        main->Close();
        AuthService::getInstance()->logout();
    }
}

int SelfTest::workflow()
{
    Console::WriteLine("== Course request life cycle (Figure 7) and access rules");
    auto students = gcnew StudentRepository();
    auto offerings = gcnew CourseOfferingRepository();

    // ---- student
    Person^ p = as("aowusu", "student123");
    STEP("student cannot request a course", 0,
         Enrollment::request(safe_cast<Student^>(p), offerings->getById(25), me()));
    STEP("student registers own Approved MATH221 (#50)", 1, enrollment(50)->register_());
    STEP("student cannot register another student's request (#52)", 0, enrollment(52)->register_());
    STEP("student drops MATH221 (#50)", 1, enrollment(50)->drop());
    String^ pdf = IO::Path::Combine(IO::Path::GetTempPath(), "uarms_selftest_transcript.pdf");
    STEP("student saves own transcript as PDF", 1, {
        auto own = gcnew TranscriptReport(safe_cast<Student^>(p));
        own->generate();
        own->exportToFile(pdf);
        if (!own->exportFilter()->StartsWith("Transcript PDF"))
            throw gcnew Exception("PDF is not the first export choice");
    });
    STEP("student cannot save another student's transcript as PDF", 0, {
        auto other = gcnew TranscriptReport(students->getByIndexNumber("2025-0002"));
        other->exportToFile(pdf);
    });
    IO::File::Delete(pdf);
    STEP("a Dropped course cannot be registered again (#50)", 0, enrollment(50)->register_());

    // ---- lecturer
    auto lecturer = safe_cast<Faculty^>(as("easante", "faculty123"));
    STEP("CS341 is allowed while the student is taking CS112 (passed or taking)", 1,
         lecturer->assignCourse(students->getByIndexNumber("2026-0001"), offerings->getById(25)));
    STEP("MATH221 without MATH141 is refused (prerequisite)", 0,
         lecturer->assignCourse(students->getByIndexNumber("2026-0001"), offerings->getById(27)));
    STEP("duplicate request for the same course and semester is refused", 0,
         lecturer->assignCourse(students->getByIndexNumber("2025-0003"), offerings->getById(28)));
    STEP("lecturer withdraws own Pending request (#61)", 1, lecturer->withdrawRequest(enrollment(61)));
    STEP("lecturer cannot withdraw someone else's request (#62)", 0, lecturer->withdrawRequest(enrollment(62)));
    STEP("a lecturer who is not HoD cannot approve (#59)", 0, enrollment(59)->approve(me()));

    // ---- head of department (CS)
    auto head = safe_cast<HeadOfDepartment^>(as("kmensah", "faculty123"));
    STEP("HoD of CS approves CS341 request (#59)", 1, head->approveRequest(enrollment(59)));
    STEP("the same request cannot be approved twice (#59)", 0, head->approveRequest(enrollment(59)));
    STEP("HoD of CS cannot approve a MATH request (#53)", 0, head->approveRequest(enrollment(53)));

    // ---- student registers, lecturer grades
    as("kadjei", "student123");
    STEP("student registers Approved CS415 (#52)", 1, enrollment(52)->register_());
    head = safe_cast<HeadOfDepartment^>(as("kmensah", "faculty123"));
    STEP("CS415 lecturer enters a score of 85 (#52)", 1, head->enterGrade(enrollment(52), 85));
    Grade^ g = enrollment(52)->EnrollmentGrade;
    report("85 is stored as letter A, 4.0 points", 1,
           g != nullptr && g->Letter == "A" && g->GradePoint == 4.0 ? nullptr
                                                                    : gcnew Exception(g == nullptr ? "no grade" : g->ToString()));
    STEP("a score of 120 is refused", 0, head->enterGrade(enrollment(52), 120));
    as("easante", "faculty123");
    STEP("a lecturer who does not teach CS415 cannot grade it", 0, Grade::record(enrollment(52), 50));

    // ---- registry
    p = as("admin", "admin123");
    STEP("Registry corrects the grade to 72 (#52)", 1, Grade::record(enrollment(52), 72));
    STEP("a graded course cannot be dropped (#52)", 0, enrollment(52)->drop());
    STEP("rejecting needs a reason (#62)", 0, enrollment(62)->reject(me(), " "));
    STEP("Registry rejects BA202 request with a reason (#62)", 1, enrollment(62)->reject(me(), "Clashes with CS213"));
    STEP("a Suspended student cannot be registered (2025-0005)", 0,
         Enrollment::registerDirectly(students->getByIndexNumber("2025-0005"), offerings->getById(32), me()));
    STEP("Registry registers 2026-0001 directly in MATH141", 1,
         Enrollment::registerDirectly(students->getByIndexNumber("2026-0001"), offerings->getById(32), me()));
    STEP("transcript report for 2025-0002", 1,
         safe_cast<AdminStaff^>(p)->generateTranscript(students->getByIndexNumber("2025-0002")));
    STEP("graduating list report", 1, safe_cast<AdminStaff^>(p)->generateGraduatingList(0, nullptr));

    Object^ audited = DatabaseManager::getInstance()->scalar(
        "SELECT COUNT(*) FROM audit_log WHERE action IN ('APPROVE','REGISTER','DROP','WITHDRAW','GRADE_ENTERED',"
        "'GRADE_CHANGED') AND logged_at >= NOW() - INTERVAL 10 MINUTE");
    Console::WriteLine("INFO audit rows written by this run: " + audited->ToString());
    return failures;
}
} // namespace UARMS
