#include "FirstRun.h"
#include "core/Exceptions.h"
#include "data/AppSettings.h"
#include "data/DatabaseManager.h"
#include "data/Repositories.h"
#include "ui/Ui.h"

using namespace System;
using namespace System::IO;
using namespace System::Windows::Forms;
using namespace MySql::Data::MySqlClient;

namespace UARMS
{
// -----------------------------------------------------------------------------
// Steps 1 and 2: the MySQL server on this computer and the UARMS database
// -----------------------------------------------------------------------------
String^ FirstRun::prepareDatabase()
{
    String^ ini = DatabaseManager::findConfigFile();
    auto b = gcnew MySqlConnectionStringBuilder(DatabaseManager::loadConnectionString(ini));
    if (String::IsNullOrWhiteSpace(b->Database))
        b->Database = "uarms";

    bool asked = false;
    for (String^ problem = tryServer(b); problem != nullptr; problem = tryServer(b))
    {
        if (!askLogin(b, problem))
            return nullptr;
        asked = true;
    }
    if (asked || !File::Exists(ini))
        DatabaseManager::saveConfig(ini, b->ConnectionString);

    return ensureSchema(b) ? b->ConnectionString : nullptr;
}

/// nullptr when the server accepts the login, otherwise what went wrong in plain words.
String^ FirstRun::tryServer(MySqlConnectionStringBuilder^ b)
{
    auto server = gcnew MySqlConnectionStringBuilder(b->ConnectionString);
    server->Database = ""; // the database may not exist yet
    try
    {
        auto c = gcnew MySqlConnection(server->ConnectionString);
        c->Open();
        c->Close();
        return nullptr;
    }
    catch (MySqlException^ e)
    {
        if (e->Number == 1045)
            return "MySQL did not accept the user name or password.";
        if (e->Number == 1042 || e->Number == 0)
            return "No MySQL server answered on this computer (port " + b->Port.ToString() +
                   "). Install MySQL 8 and make sure it is running, then try again.";
        return "MySQL said: " + e->Message;
    }
}

bool FirstRun::askLogin(MySqlConnectionStringBuilder^ b, String^ problem)
{
    auto d = gcnew FieldDialog("Connect to MySQL on this computer");
    d->addNote(problem);
    d->addNote("UARMS keeps its data in a MySQL server on this computer (" + b->Server +
               "). Enter a MySQL login that may create databases, for example root.");
    d->addNumber("port", "Port", Decimal(b->Port), 1, 65535, 0)->ThousandsSeparator = false;
    d->addText("user", "MySQL user", b->UserID);
    d->addPassword("password", "MySQL password");
    if (!d->showOk())
        return false;
    b->Port = Decimal::ToUInt32(d->number("port"));
    b->UserID = d->text("user") == nullptr ? "root" : d->text("user");
    b->Password = d->text("password") == nullptr ? "" : d->text("password");
    return true;
}

/// Creates the database when it is missing or empty; adds the grading rules when they are missing.
bool FirstRun::ensureSchema(MySqlConnectionStringBuilder^ b)
{
    String^ name = b->Database;
    if (!Text::RegularExpressions::Regex::IsMatch(name, "^[A-Za-z0-9_]+$"))
        throw gcnew DatabaseException("The database name '" + name + "' in config\\db.ini may only use letters, "
                                      "digits and _.");

    auto server = gcnew MySqlConnectionStringBuilder(b->ConnectionString);
    server->Database = "";
    auto c = gcnew MySqlConnection(server->ConnectionString);
    c->Open();
    try
    {
        auto count = gcnew MySqlCommand("SELECT COUNT(*) FROM information_schema.TABLES WHERE TABLE_SCHEMA = @db", c);
        count->Parameters->AddWithValue("@db", name);
        int tables = Convert::ToInt32(count->ExecuteScalar());

        if (tables == 0)
        {
            if (MessageBox::Show("UARMS has not been set up on this computer yet.\n\n"
                                 "Create the database '" + name + "' in your local MySQL server now? "
                                 "It starts empty: you will create the first administrator next.",
                                 "UARMS setup", MessageBoxButtons::OKCancel, MessageBoxIcon::Information) !=
                DialogResult::OK)
                return false;
            (gcnew MySqlScript(c, readScript("schema.sql", name)))->Execute();
            (gcnew MySqlScript(c, readScript("setup.sql", name)))->Execute();
            return true;
        }

        count->CommandText = "SELECT COUNT(*) FROM information_schema.TABLES WHERE TABLE_SCHEMA = @db "
                             "AND TABLE_NAME IN ('user_accounts', 'grading_scale')";
        if (Convert::ToInt32(count->ExecuteScalar()) < 2)
            throw gcnew DatabaseException("The database '" + name + "' already exists in MySQL but is not a UARMS "
                                          "database. Choose another name in config\\db.ini.");

        // Databases made before app_settings existed get the table now.
        (gcnew MySqlCommand("CREATE TABLE IF NOT EXISTS `" + name + "`.app_settings ("
                            "setting_key VARCHAR(50) PRIMARY KEY, setting_value VARCHAR(255) NOT NULL) ENGINE=InnoDB",
                            c))->ExecuteNonQuery();

        auto rules = gcnew MySqlCommand("SELECT COUNT(*) FROM `" + name + "`.grading_scale", c);
        if (Convert::ToInt32(rules->ExecuteScalar()) == 0)
            (gcnew MySqlScript(c, readScript("setup.sql", name)))->Execute();
        return true;
    }
    finally
    {
        c->Close();
    }
}

/// A script from database\ next to uarms.exe (or in the repository when run from bin\<Configuration>),
/// with the database name swapped in when config\db.ini uses another one.
String^ FirstRun::readScript(String^ file, String^ database)
{
    String^ exeDir = Path::GetDirectoryName(Reflection::Assembly::GetExecutingAssembly()->Location);
    array<String^>^ candidates = {
        Path::Combine(exeDir, "database", file),
        Path::GetFullPath(Path::Combine(exeDir, "..", "..", "database", file)),
    };
    for each (String^ path in candidates)
    {
        if (!File::Exists(path))
            continue;
        String^ sql = File::ReadAllText(path);
        if (database != "uarms")
            sql = Text::RegularExpressions::Regex::Replace(sql, "\\buarms\\b", database);
        return sql;
    }
    throw gcnew DatabaseException("database\\" + file + " is missing. It should be in the 'database' folder next "
                                  "to uarms.exe; download the release again.");
}

// -----------------------------------------------------------------------------
// Step 3: the first administrator
// -----------------------------------------------------------------------------
bool FirstRun::ensureAdministrator()
{
    auto db = DatabaseManager::getInstance();
    if (Convert::ToInt32(db->scalar("SELECT COUNT(*) FROM user_accounts")) > 0)
        return true;

    auto d = gcnew FieldDialog("Create the first administrator");
    d->addNote("There are no logins yet. Enter your institution and the Registry administrator who will "
               "add the departments, programmes, courses, staff and students.");
    d->addText("institution", "Institution name *", nullptr);
    d->addText("first", "First name *", nullptr);
    d->addText("last", "Last name *", nullptr);
    d->addText("email", "Email *", nullptr);
    d->addText("staff", "Staff ID *", "ADM-001");
    d->addText("job", "Job title", "Registrar");
    d->addText("username", "Username *", "admin");
    d->addPassword("password", "Password *");
    d->addPassword("again", "Password again *");
    d->addNote("At least 6 characters, with a letter and a digit.");
    while (d->showOk())
    {
        try
        {
            if (!String::Equals(d->text("password"), d->text("again")))
                throw gcnew ValidationException("The two passwords are different.");

            auto a = gcnew AdminStaff();
            a->FirstName = d->text("first");
            a->LastName = d->text("last");
            a->Email = d->text("email");
            a->StaffId = d->text("staff");
            a->JobTitle = d->text("job");
            a->Unit = AdminUnit::Registry;
            if (!a->validate())
                throw gcnew ValidationException(a->getValidationError());

            auto u = gcnew UserAccount();
            u->Username = d->text("username");
            u->AccountRole = Role::Admin;
            u->setPassword(d->text("password")); // checks the strength before anything is saved

            DbTransaction tx;
            AppSettings::setInstitutionName(d->text("institution"));
            (gcnew AdminStaffRepository())->create(a);
            u->AdminKey = a->PersonId;
            (gcnew UserAccountRepository())->create(u);
            (gcnew AuditRepository())->logAs(u->UserId, "CREATE", "user_accounts", u->UserId, nullptr,
                                             u->Username + " (first administrator)");
            tx.commit();
            Ui::info("Administrator '" + u->Username + "' created. Log in with it to set up UARMS.");
            return true;
        }
        catch (Exception^ e)
        {
            Ui::error(e);
        }
    }
    return false;
}
} // namespace UARMS
