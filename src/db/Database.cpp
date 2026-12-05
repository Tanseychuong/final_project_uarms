#include "db/Database.h"

#include <mysql.h>

namespace uarms
{

Database::Database(const DbConfig& cfg)
{
    conn_ = mysql_init(nullptr);
    if (!conn_)
        throw DatabaseError("mysql_init failed (out of memory)", 0);

    if (!mysql_real_connect(conn_, cfg.host.c_str(), cfg.user.c_str(), cfg.password.c_str(),
                            cfg.database.c_str(), cfg.port, nullptr, 0))
    {
        const std::string msg = mysql_error(conn_);
        const unsigned int code = mysql_errno(conn_);
        mysql_close(conn_);
        conn_ = nullptr;
        throw DatabaseError("Could not connect to MySQL: " + msg, code);
    }
    mysql_set_character_set(conn_, "utf8mb4");
}

Database::~Database()
{
    if (conn_)
        mysql_close(conn_);
}

std::string Database::escape(const std::string& raw) const
{
    std::string out(raw.size() * 2 + 1, '\0');
    const unsigned long len =
        mysql_real_escape_string(conn_, out.data(), raw.c_str(), static_cast<unsigned long>(raw.size()));
    out.resize(len);
    return out;
}

std::string Database::bind(const std::string& sql, const std::vector<SqlParam>& params) const
{
    std::string out;
    out.reserve(sql.size() + params.size() * 8);
    std::size_t next = 0;
    char inQuote = 0; // don't treat '?' inside string literals as placeholders

    for (char c : sql)
    {
        if (inQuote)
        {
            out += c;
            if (c == inQuote)
                inQuote = 0;
            continue;
        }
        if (c == '\'' || c == '"')
        {
            inQuote = c;
            out += c;
            continue;
        }
        if (c != '?')
        {
            out += c;
            continue;
        }
        if (next >= params.size())
            throw DatabaseError("Not enough parameters for query: " + sql, 0);

        const SqlParam& p = params[next++];
        if (p.isNull())
            out += "NULL";
        else if (p.isQuoted())
            out += "'" + escape(p.text()) + "'";
        else
            out += p.text();
    }
    if (next != params.size())
        throw DatabaseError("Too many parameters for query: " + sql, 0);
    return out;
}

void Database::run(const std::string& sql)
{
    if (mysql_real_query(conn_, sql.c_str(), static_cast<unsigned long>(sql.size())) != 0)
        fail("Query failed");
}

void Database::fail(const std::string& context) const
{
    throw DatabaseError(context + ": " + mysql_error(conn_), mysql_errno(conn_));
}

ResultSet Database::query(const std::string& sql, const std::vector<SqlParam>& params)
{
    run(bind(sql, params));

    MYSQL_RES* res = mysql_store_result(conn_);
    if (!res)
    {
        if (mysql_field_count(conn_) == 0)
            return {}; // statement returned no result set
        fail("Reading result failed");
    }

    const unsigned int numFields = mysql_num_fields(res);
    MYSQL_FIELD* fields = mysql_fetch_fields(res);

    ResultSet rows;
    rows.reserve(static_cast<std::size_t>(mysql_num_rows(res)));
    while (MYSQL_ROW r = mysql_fetch_row(res))
    {
        unsigned long* lengths = mysql_fetch_lengths(res);
        Row row;
        for (unsigned int i = 0; i < numFields; ++i)
            row[fields[i].name] = r[i] ? std::string(r[i], lengths[i]) : std::string();
        rows.push_back(std::move(row));
    }
    mysql_free_result(res);
    return rows;
}

std::uint64_t Database::execute(const std::string& sql, const std::vector<SqlParam>& params)
{
    run(bind(sql, params));
    return mysql_affected_rows(conn_);
}

std::uint64_t Database::lastInsertId() const
{
    return mysql_insert_id(conn_);
}

void Database::beginTransaction() { run("START TRANSACTION"); }
void Database::commit() { run("COMMIT"); }
void Database::rollback() { run("ROLLBACK"); }

std::string Database::serverVersion() const
{
    return mysql_get_server_info(conn_);
}

// --- Row helpers -----------------------------------------------------------------
std::string colText(const Row& row, const std::string& col)
{
    auto it = row.find(col);
    return it == row.end() ? std::string() : it->second;
}

unsigned int colUInt(const Row& row, const std::string& col)
{
    const std::string v = colText(row, col);
    return v.empty() ? 0u : static_cast<unsigned int>(std::stoul(v));
}

int colInt(const Row& row, const std::string& col)
{
    const std::string v = colText(row, col);
    return v.empty() ? 0 : std::stoi(v);
}

double colDouble(const Row& row, const std::string& col)
{
    const std::string v = colText(row, col);
    return v.empty() ? 0.0 : std::stod(v);
}

bool colBool(const Row& row, const std::string& col)
{
    return colText(row, col) == "1";
}

} // namespace uarms
