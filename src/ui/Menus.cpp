#include "ui/Menus.h"

#include "core/Errors.h"
#include "services/AuditService.h"
#include "ui/ConsoleIO.h"

namespace uarms
{

std::unique_ptr<Menu> Menu::forSession(Database& db, const Session& session)
{
    switch (session.role)
    {
    case Role::Admin: return std::make_unique<AdminMenu>(db, session);
    case Role::Faculty: return std::make_unique<FacultyMenu>(db, session);
    case Role::Student: return std::make_unique<StudentMenu>(db, session);
    }
    return nullptr;
}

void Menu::run()
{
    std::vector<MenuItem> items = mainItems(); // role-specific part (virtual)
    items.push_back({"Change my password", [this] { changeMyPassword(); }});
    ui::runMenuLoop(title(), items, "Log out");
    AuditService(db_).log(session_.userId, "LOGOUT", "user_accounts", std::to_string(session_.userId));
}

void Menu::changeMyPassword()
{
    const std::string oldPw = io::readPassword("Current password: ");
    const std::string newPw = io::readPassword("New password (6+ chars, letter and digit): ");
    if (io::readPassword("Repeat new password: ") != newPw)
        throw ValidationError("The new passwords do not match.");
    AuthService(db_).changePassword(session_.userId, oldPw, newPw);
    AuditService(db_).log(session_.userId, "PASSWORD", "user_accounts", std::to_string(session_.userId));
    io::printSuccess("Password changed.");
}

} // namespace uarms
