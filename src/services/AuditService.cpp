#include "services/AuditService.h"

namespace uarms
{

void AuditService::log(unsigned int userId, const std::string& action, const std::string& table,
                       const std::string& recordId, const std::string& details)
{
    db_.execute("INSERT INTO audit_log (user_id, action, table_name, record_id, details) VALUES (?, ?, ?, ?, ?)",
                {SqlParam::idOrNull(userId), action, table, SqlParam::textOrNull(recordId),
                 SqlParam::textOrNull(details.substr(0, 500))});
}

ResultSet AuditService::recent(unsigned int limit)
{
    return db_.query("SELECT a.logged_at, COALESCE(u.username, '-') AS username, a.action, a.table_name, "
                     "a.record_id, a.details FROM audit_log a LEFT JOIN user_accounts u ON u.user_id = a.user_id "
                     "ORDER BY a.log_id DESC LIMIT ?",
                     {limit});
}

} // namespace uarms
