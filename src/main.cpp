// =============================================================================
// UARMS - University Academic Records Management System
// Entry point: set up / open the database (FirstRun), then show the login window and,
// after a successful login, the main window for that user's role. Logging
// out returns to the login window.
// =============================================================================
#include "core/Exceptions.h"
#include "data/AppSettings.h"
#include "data/DatabaseManager.h"
#include "FirstRun.h"
#include "data/Repositories.h"
#include "services/AuthService.h"
#include "SelfTest.h"
#include "ui/Forms.h"
#include "ui/Theme.h"
#include "ui/Ui.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace UARMS;

[STAThread]
int main(array<String^>^ args)
{
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);

    try
    {
        if (args->Length > 0 && args[0] == "--selftest") // developer check, see SelfTest.h
            return SelfTest::run(DatabaseManager::loadConnectionString(DatabaseManager::findConfigFile()), args);

        // MySQL on this computer: connect, create the database on the first run,
        // then make sure there is an administrator to log in with (see FirstRun.h).
        String^ cs = FirstRun::prepareDatabase();
        if (cs == nullptr)
            return 1;
        DatabaseManager::configure(cs);
        if (!FirstRun::ensureAdministrator())
            return 1;
    }
    catch (Exception^ e)
    {
        MessageBox::Show("UARMS could not open its database.\n\n" + e->Message, "UARMS", MessageBoxButtons::OK,
                         MessageBoxIcon::Error);
        return 1;
    }

    Theme::load(); // the colour scheme saved on this computer (user menu -> Appearance)
    auto auth = AuthService::getInstance();
    while (true)
    {
        auto login = gcnew LoginForm();
        if (login->ShowDialog() != DialogResult::OK)
            break; // login window closed: quit

        // A database from before the institution setting existed: let the Registry name it once.
        if (auth->can(Permission::ManageSettings, nullptr) && AppSettings::institutionName()->Length == 0)
        {
            String^ name = Ui::prompt("Institution", "Your institution's name (printed on reports):", "");
            if (name != nullptr)
            {
                try { AppSettings::setInstitutionName(name); }
                catch (Exception^ e) { Ui::error(e); }
            }
        }

        auto main = gcnew MainForm(auth->currentPerson());
        DialogResult result = main->ShowDialog();
        while (result == DialogResult::Yes) // colours changed: rebuild the window, same user and page
        {
            main = gcnew MainForm(auth->currentPerson(), main->ReopenPage);
            result = main->ShowDialog();
        }
        auth->logout();
        if (result != DialogResult::Retry)
            break; // main window closed (not "Log out"): quit
    }
    return 0;
}
