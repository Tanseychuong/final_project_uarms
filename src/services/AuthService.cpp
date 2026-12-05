#include "services/AuthService.h"

#include "core/Errors.h"
#include "services/AuditService.h"

#include <algorithm>
#include <cctype>
#include <random>

namespace uarms
{

namespace
{
Role roleFromText(const std::string& role)
{
    return role == "Admin" ? Role::Admin : role == "Faculty" ? Role::Faculty : Role::Student;
}
} // namespace

std::optional<Session> AuthService::login(const std::string& username, const std::string& password)
{
    auto rows = db_.query(
        "SELECT u.user_id, u.person_id, u.username, u.role, "
        "       CONCAT(p.first_name, ' ', p.last_name) AS full_name "
        "FROM user_accounts u JOIN persons p ON p.person_id = u.person_id "
        "WHERE u.username = ? AND u.is_active = 1 "
        "  AND u.password_hash = SHA2(CONCAT(u.password_salt, ?), 256)",
        {username, password});

    if (rows.empty())
    {
        AuditService(db_).log(0, "LOGIN_FAIL", "user_accounts", "", "username=" + username);
        return std::nullopt;
    }

    const Row& r = rows.front();
    Session s;
    s.userId = colUInt(r, "user_id");
    s.personId = colUInt(r, "person_id");
    s.username = colText(r, "username");
    s.fullName = colText(r, "full_name");
    s.role = roleFromText(colText(r, "role"));

    db_.execute("UPDATE user_accounts SET last_login = NOW() WHERE user_id = ?", {s.userId});
    AuditService(db_).log(s.userId, "LOGIN", "user_accounts", std::to_string(s.userId));
    return s;
}

void AuthService::checkPasswordStrength(const std::string& password)
{
    const bool hasLetter = std::any_of(password.begin(), password.end(),
                                       [](unsigned char c) { return std::isalpha(c) != 0; });
    const bool hasDigit = std::any_of(password.begin(), password.end(),
                                      [](unsigned char c) { return std::isdigit(c) != 0; });
    if (password.size() < 6 || !hasLetter || !hasDigit)
        throw ValidationError("Password must be at least 6 characters and contain a letter and a digit.");
}

std::string AuthService::makeSalt()
{
    static const char* hex = "0123456789abcdef";
    std::random_device rd;
    std::uniform_int_distribution<int> pick(0, 15);
    std::string salt;
    for (int i = 0; i < 32; ++i)
        salt += hex[pick(rd)];
    return salt;
}

unsigned int AuthService::createAccount(unsigned int personId, const std::string& username,
                                        const std::string& password)
{
    if (username.size() < 3)
        throw ValidationError("Username must be at least 3 characters.");
    checkPasswordStrength(password);

    auto person = db_.query("SELECT person_type FROM persons WHERE person_id = ?", {personId});
    if (person.empty())
        throw ValidationError("No person with id " + std::to_string(personId) + ".");
    if (findAccountByPerson(personId))
        throw ValidationError("This person already has a login.");

    const std::string salt = makeSalt();
    db_.execute("INSERT INTO user_accounts (person_id, username, password_salt, password_hash, role) "
                "VALUES (?, ?, ?, SHA2(CONCAT(?, ?), 256), ?)",
                {personId, username, salt, salt, password, colText(person.front(), "person_type")});
    return static_cast<unsigned int>(db_.lastInsertId());
}

void AuthService::setPassword(unsigned int userId, const std::string& newPassword)
{
    checkPasswordStrength(newPassword);
    const std::string salt = makeSalt(); // new salt on every change
    if (db_.execute("UPDATE user_accounts SET password_salt = ?, password_hash = SHA2(CONCAT(?, ?), 256) "
                    "WHERE user_id = ?",
                    {salt, salt, newPassword, userId}) == 0)
        throw ValidationError("No such user account.");
}

void AuthService::changePassword(unsigned int userId, const std::string& oldPassword,
                                 const std::string& newPassword)
{
    auto ok = db_.query("SELECT 1 AS ok FROM user_accounts WHERE user_id = ? "
                        "AND password_hash = SHA2(CONCAT(password_salt, ?), 256)",
                        {userId, oldPassword});
    if (ok.empty())
        throw AccessDeniedError("The current password is wrong.");
    setPassword(userId, newPassword);
}

void AuthService::resetPassword(unsigned int userId, const std::string& newPassword)
{
    setPassword(userId, newPassword);
}

bool AuthService::setActive(unsigned int userId, bool active)
{
    return db_.execute("UPDATE user_accounts SET is_active = ? WHERE user_id = ?", {active, userId}) > 0;
}

bool AuthService::removeAccount(unsigned int userId)
{
    return db_.execute("DELETE FROM user_accounts WHERE user_id = ?", {userId}) > 0;
}

UserAccount AuthService::fromRow(const Row& row)
{
    UserAccount a;
    a.id = colUInt(row, "user_id");
    a.personId = colUInt(row, "person_id");
    a.username = colText(row, "username");
    a.role = roleFromText(colText(row, "role"));
    a.isActive = colBool(row, "is_active");
    a.lastLogin = colText(row, "last_login");
    a.fullName = colText(row, "full_name");
    return a;
}

std::vector<UserAccount> AuthService::listAccounts()
{
    std::vector<UserAccount> out;
    for (const auto& row : db_.query("SELECT u.user_id, u.person_id, u.username, u.role, u.is_active, u.last_login, "
                                     "CONCAT(p.first_name, ' ', p.last_name) AS full_name "
                                     "FROM user_accounts u JOIN persons p ON p.person_id = u.person_id "
                                     "ORDER BY u.role, u.username"))
        out.push_back(fromRow(row));
    return out;
}

std::optional<UserAccount> AuthService::findAccountByPerson(unsigned int personId)
{
    auto rows = db_.query("SELECT u.user_id, u.person_id, u.username, u.role, u.is_active, u.last_login, "
                          "CONCAT(p.first_name, ' ', p.last_name) AS full_name "
                          "FROM user_accounts u JOIN persons p ON p.person_id = u.person_id WHERE u.person_id = ?",
                          {personId});
    if (rows.empty())
        return std::nullopt;
    return fromRow(rows.front());
}

} // namespace uarms
