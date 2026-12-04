#include "services/AuthService.h"

namespace uarms
{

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
        return std::nullopt;

    const Row& r = rows.front();
    Session s;
    s.userId = static_cast<unsigned int>(std::stoul(r.at("user_id")));
    s.personId = static_cast<unsigned int>(std::stoul(r.at("person_id")));
    s.username = r.at("username");
    s.fullName = r.at("full_name");
    const std::string& role = r.at("role");
    s.role = role == "Admin" ? Role::Admin : role == "Faculty" ? Role::Faculty : Role::Student;

    db_.execute("UPDATE user_accounts SET last_login = NOW() WHERE user_id = ?", {s.userId});
    db_.execute("INSERT INTO audit_log (user_id, action, table_name, record_id) VALUES (?, 'LOGIN', "
                "'user_accounts', ?)",
                {s.userId, std::to_string(s.userId)});
    return s;
}

} // namespace uarms
