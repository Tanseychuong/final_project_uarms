#pragma once
/**
 * @file AuthService.h
 * @brief Verifies usernames/passwords and returns the logged-in user's session.
 *
 * Passwords are never stored or compared in plain text: the database keeps
 * SHA2(salt + password) and the comparison happens inside MySQL.
 */
#include "db/Database.h"
#include "models/Person.h"

#include <optional>
#include <string>

namespace uarms
{

/// Who is logged in. Passed to menus so they can enforce role-based access.
struct Session
{
    unsigned int userId = 0;
    unsigned int personId = 0;
    std::string username;
    std::string fullName;
    Role role = Role::Student;
};

class AuthService
{
  public:
    explicit AuthService(Database& db) : db_(db) {}

    /// @return the session on success, std::nullopt on bad credentials.
    std::optional<Session> login(const std::string& username, const std::string& password);

  private:
    Database& db_;
};

} // namespace uarms
