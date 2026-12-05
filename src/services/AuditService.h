#pragma once
/**
 * @file AuditService.h
 * @brief Writes and reads the audit_log table (who changed what, and when).
 *
 * Every sensitive action (logins, grade changes, payments, deletions of people)
 * is recorded, so unauthorised changes to grades can be traced.
 */
#include "db/Database.h"

#include <string>

namespace uarms
{

class AuditService
{
  public:
    explicit AuditService(Database& db) : db_(db) {}

    /// @param userId     user_accounts.user_id of the actor (0 = system)
    /// @param action     CREATE / UPDATE / DELETE / LOGIN / ...
    void log(unsigned int userId, const std::string& action, const std::string& table,
             const std::string& recordId, const std::string& details = "");

    /// Most recent entries first: logged_at, username, action, table_name, record_id, details.
    ResultSet recent(unsigned int limit = 50);

  private:
    Database& db_;
};

} // namespace uarms
