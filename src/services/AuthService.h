#pragma once
/**
 * @file AuthService.h
 * @brief Logins and user accounts: verify passwords, create accounts, change passwords.
 *
 * Passwords are never stored or compared in plain text: the database keeps
 * SHA2(salt + password) with a random 32-character salt per account, and the
 * comparison happens inside MySQL.
 */
#include "db/Database.h"
#include "models/Person.h"
#include "models/UserAccount.h"

#include <optional>
#include <string>
#include <vector>

namespace uarms
{

/// Who is logged in. Passed to menus and services so they can enforce role-based access.
struct Session
{
    unsigned int userId = 0;
    unsigned int personId = 0;
    std::string username;
    std::string fullName;
    Role role = Role::Student;

    bool isAdmin() const { return role == Role::Admin; }
};

class AuthService
{
  public:
    explicit AuthService(Database& db) : db_(db) {}

    /// @return the session on success, std::nullopt on bad credentials or a disabled account.
    std::optional<Session> login(const std::string& username, const std::string& password);

    /// Creates a login for an existing person. The role is taken from persons.person_type.
    /// @throws ValidationError for weak passwords, duplicate usernames or people who already have a login.
    unsigned int createAccount(unsigned int personId, const std::string& username, const std::string& password);

    /// The user changes their own password (must know the old one).
    void changePassword(unsigned int userId, const std::string& oldPassword, const std::string& newPassword);

    /// Admin sets a new password for someone who forgot theirs.
    void resetPassword(unsigned int userId, const std::string& newPassword);

    /// Enables or disables a login without deleting it.
    bool setActive(unsigned int userId, bool active);

    bool removeAccount(unsigned int userId);

    std::vector<UserAccount> listAccounts();
    std::optional<UserAccount> findAccountByPerson(unsigned int personId);

    /// Minimum rules: at least 6 characters, with a letter and a digit.
    static void checkPasswordStrength(const std::string& password);

  private:
    /// 32 random hex characters from std::random_device.
    static std::string makeSalt();
    static UserAccount fromRow(const Row& row);
    void setPassword(unsigned int userId, const std::string& newPassword);

    Database& db_;
};

} // namespace uarms
