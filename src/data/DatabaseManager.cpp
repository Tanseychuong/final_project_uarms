#include "data/DatabaseManager.h"
#include "core/Exceptions.h"

using namespace System;
using namespace System::Data;
using namespace System::IO;
using namespace MySql::Data::MySqlClient;

namespace UARMS
{
// -----------------------------------------------------------------------------
// Singleton
// -----------------------------------------------------------------------------
DatabaseManager::DatabaseManager(String^ cs) : connectionString(cs), transactionDepth(0) {}

void DatabaseManager::configure(String^ cs)
{
    configuredConnectionString = cs;
    instance = nullptr; // the next getInstance() uses the new settings
}

DatabaseManager^ DatabaseManager::getInstance()
{
    if (instance == nullptr)
    {
        if (configuredConnectionString == nullptr)
            throw gcnew DatabaseException("DatabaseManager::configure() was not called.");
        instance = gcnew DatabaseManager(configuredConnectionString);
    }
    return instance;
}

String^ DatabaseManager::findConfigFile()
{
    String^ exeDir = Path::GetDirectoryName(Reflection::Assembly::GetExecutingAssembly()->Location);
    array<String^>^ candidates = {
        Path::Combine(Environment::CurrentDirectory, "config", "db.ini"),
        Path::Combine(exeDir, "config", "db.ini"),
        Path::GetFullPath(Path::Combine(exeDir, "..", "..", "config", "db.ini")), // bin\Debug -> repo root
    };
    for each (String^ c in candidates)
        if (File::Exists(c))
            return c;
    // None yet: a fresh download. Use the MySQL server on this computer; the
    // first-run setup writes this file once a login works.
    return Path::Combine(exeDir, "config", "db.ini");
}

void DatabaseManager::saveConfig(String^ iniPath, String^ cs)
{
    auto b = gcnew MySqlConnectionStringBuilder(cs);
    Directory::CreateDirectory(Path::GetDirectoryName(iniPath));
    array<String^>^ lines = {
        "# UARMS database settings, written by the first-run setup.",
        "# The data lives in MySQL on this computer (localhost).",
        "host=" + b->Server,
        "port=" + b->Port.ToString(),
        "user=" + b->UserID,
        "password=" + b->Password,
        "database=" + b->Database,
    };
    File::WriteAllLines(iniPath, lines);
}

String^ DatabaseManager::loadConnectionString(String^ iniPath)
{
    auto b = gcnew MySqlConnectionStringBuilder();
    b->Server = "127.0.0.1";
    b->Port = 3306;
    b->UserID = "root";
    b->Database = "uarms";
    array<String^>^ lines = File::Exists(iniPath) ? File::ReadAllLines(iniPath) : gcnew array<String^>(0);
    for each (String^ raw in lines)
    {
        String^ line = raw->Trim();
        int eq = line->IndexOf('=');
        if (line->Length == 0 || line->StartsWith("#") || line->StartsWith(";") || eq < 0)
            continue;
        String^ key = line->Substring(0, eq)->Trim()->ToLowerInvariant();
        String^ value = line->Substring(eq + 1)->Trim();
        if (key == "host") b->Server = value;
        else if (key == "port") b->Port = UInt32::Parse(value);
        else if (key == "user") b->UserID = value;
        else if (key == "password") b->Password = value;
        else if (key == "database") b->Database = value;
    }
    b->CharacterSet = "utf8mb4";
    b->AllowUserVariables = true; // the app sets @uarms_user_id for the triggers
    b->SslMode = MySqlSslMode::Preferred;
    return b->ConnectionString;
}

// -----------------------------------------------------------------------------
// Connection and transactions
// -----------------------------------------------------------------------------
MySqlConnection^ DatabaseManager::getConnection()
{
    if (connection == nullptr)
        connection = gcnew MySqlConnection(connectionString);
    if (connection->State != ConnectionState::Open)
    {
        try
        {
            connection->Open();
        }
        catch (MySqlException^ e)
        {
            throw gcnew DatabaseException("Cannot connect to MySQL: " + e->Message, e);
        }
    }
    return connection;
}

MySqlTransaction^ DatabaseManager::beginTransaction()
{
    if (transactionDepth++ == 0)
        transaction = getConnection()->BeginTransaction();
    return transaction;
}

void DatabaseManager::commit()
{
    if (transactionDepth == 0)
        return;
    if (--transactionDepth == 0)
    {
        transaction->Commit();
        transaction = nullptr;
    }
}

void DatabaseManager::rollback()
{
    if (transactionDepth == 0)
        return;
    transactionDepth = 0;
    if (transaction != nullptr)
    {
        try { transaction->Rollback(); }
        finally { transaction = nullptr; }
    }
}

// -----------------------------------------------------------------------------
// Commands
// -----------------------------------------------------------------------------
MySqlCommand^ DatabaseManager::makeCommand(String^ sql, array<Object^>^ args)
{
    auto cmd = gcnew MySqlCommand(sql, getConnection());
    if (transaction != nullptr)
        cmd->Transaction = transaction;
    if (args != nullptr)
        for (int i = 0; i < args->Length; ++i)
            cmd->Parameters->AddWithValue("@p" + i.ToString(), args[i] == nullptr ? DBNull::Value : args[i]);
    return cmd;
}

Exception^ DatabaseManager::translate(MySqlException^ e)
{
    switch (e->Number)
    {
    case 1062: // duplicate key
        return gcnew ValidationException("That value is already used by another record. " + e->Message);
    case 1451: // row is referenced by a foreign key
        return gcnew ValidationException("This record is still in use by other records, so it cannot be deleted. "
                                         "(Retire or deactivate it instead.)");
    case 1452: // referenced row does not exist
        return gcnew ValidationException("A linked record does not exist. " + e->Message);
    case 1644: // SIGNAL from a trigger
        return gcnew ValidationException(e->Message);
    case 3819: // CHECK constraint
        return gcnew ValidationException("A value is out of range: " + e->Message);
    default:
        return gcnew DatabaseException("Database error " + e->Number.ToString() + ": " + e->Message, e);
    }
}

DataTable^ DatabaseManager::query(String^ sql, ... array<Object^>^ args)
{
    try
    {
        auto table = gcnew DataTable();
        auto adapter = gcnew MySqlDataAdapter(makeCommand(sql, args));
        adapter->Fill(table);
        return table;
    }
    catch (MySqlException^ e)
    {
        throw translate(e);
    }
}

int DatabaseManager::execute(String^ sql, ... array<Object^>^ args)
{
    try
    {
        return makeCommand(sql, args)->ExecuteNonQuery();
    }
    catch (MySqlException^ e)
    {
        throw translate(e);
    }
}

Object^ DatabaseManager::scalar(String^ sql, ... array<Object^>^ args)
{
    try
    {
        Object^ v = makeCommand(sql, args)->ExecuteScalar();
        return (v == nullptr || v == DBNull::Value) ? nullptr : v;
    }
    catch (MySqlException^ e)
    {
        throw translate(e);
    }
}

int DatabaseManager::lastInsertId()
{
    return Convert::ToInt32(scalar("SELECT LAST_INSERT_ID()"));
}

void DatabaseManager::setSessionUser(int userId)
{
    if (userId > 0)
        execute("SET @uarms_user_id = @p0", userId);
    else
        execute("SET @uarms_user_id = NULL");
}

String^ DatabaseManager::serverVersion()
{
    return getConnection()->ServerVersion;
}

// -----------------------------------------------------------------------------
// Db value helpers
// -----------------------------------------------------------------------------
bool Db::isNull(DataRow^ row, String^ column)
{
    return row->IsNull(column);
}
String^ Db::text(DataRow^ row, String^ column)
{
    if (row->IsNull(column))
        return "";
    Object^ v = row[column];
    if (v->GetType() == DateTime::typeid)
        return safe_cast<DateTime>(v).ToString("yyyy-MM-dd");
    return v->ToString();
}
int Db::toInt(DataRow^ row, String^ column)
{
    return row->IsNull(column) ? 0 : Convert::ToInt32(row[column]);
}
double Db::toDouble(DataRow^ row, String^ column)
{
    return row->IsNull(column) ? 0.0 : Convert::ToDouble(row[column]);
}
bool Db::toBool(DataRow^ row, String^ column)
{
    return row->IsNull(column) ? false : Convert::ToBoolean(row[column]);
}
Nullable<DateTime> Db::toDate(DataRow^ row, String^ column)
{
    if (row->IsNull(column))
        return Nullable<DateTime>();
    return Nullable<DateTime>(Convert::ToDateTime(row[column]));
}
Object^ Db::orNull(String^ s)
{
    return String::IsNullOrWhiteSpace(s) ? nullptr : s->Trim();
}
Object^ Db::idOrNull(int id)
{
    return id > 0 ? (Object^)id : nullptr;
}
Object^ Db::dateOrNull(Nullable<DateTime> d)
{
    return d.HasValue ? (Object^)d.Value.Date : nullptr;
}
} // namespace UARMS
