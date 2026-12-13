#pragma once
//
// FirstRun: gets a new installation going on the user's own computer.
// It runs at every start-up and does nothing once everything is in place.
//   1. Connect   - UARMS keeps its data in MySQL on this computer (localhost).
//                  If the saved login does not work, ask for the MySQL user and
//                  password and save them in config\db.ini.
//   2. Database  - if the database does not exist (or is empty), create it from
//                  database\schema.sql and database\setup.sql, shipped next to uarms.exe.
//   3. First admin - if there are no logins yet, ask for the institution name and the
//                  first administrator.
// No sample people, courses or logins are ever created.
//

namespace UARMS
{
public ref class FirstRun abstract sealed
{
  public:
    /// Steps 1 and 2. Returns the connection string to use, or nullptr if the user gave up.
    static System::String^ prepareDatabase();
    /// Step 3 (after DatabaseManager::configure). Returns false if the user gave up.
    static bool ensureAdministrator();

  private:
    static System::String^ tryServer(MySql::Data::MySqlClient::MySqlConnectionStringBuilder^ b);
    static bool askLogin(MySql::Data::MySqlClient::MySqlConnectionStringBuilder^ b, System::String^ problem);
    static bool ensureSchema(MySql::Data::MySqlClient::MySqlConnectionStringBuilder^ b);
    static System::String^ readScript(System::String^ name, System::String^ database);
};
} // namespace UARMS
