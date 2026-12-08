// =============================================================================
// UARMS - University Academic Records Management System
// Entry point: read the database settings, then show the login window and,
// after a successful login, the main window for that user's role. Logging
// out returns to the login window.
// =============================================================================
#include "core/Exceptions.h"
#include "data/DatabaseManager.h"
#include "data/Repositories.h"
#include "services/AuthService.h"
#include "SelfTest.h"
#include "ui/Forms.h"
#include "ui/Theme.h"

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
        // config/db.ini holds host, port, database, user and password.
        String^ cs = DatabaseManager::loadConnectionString(DatabaseManager::findConfigFile());
        if (args->Length > 0 && args[0] == "--selftest")
            return SelfTest::run(cs, args); // developer check, see SelfTest.h
        DatabaseManager::configure(cs);
    }
    catch (Exception^ e)
    {
        MessageBox::Show("Cannot read the database settings.\n\n" + e->Message +
                             "\n\nCopy config/db.example.ini to config/db.ini and fill in your MySQL details.",
                         "UARMS", MessageBoxButtons::OK, MessageBoxIcon::Error);
        return 1;
    }

    Theme::load(); // the colour scheme saved on this computer (user menu -> Appearance)
    auto auth = AuthService::getInstance();
    while (true)
    {
        auto login = gcnew LoginForm();
        if (login->ShowDialog() != DialogResult::OK)
            break; // login window closed: quit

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
