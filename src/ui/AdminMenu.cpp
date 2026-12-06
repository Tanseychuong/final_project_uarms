/**
 * @file AdminMenu.cpp
 * @brief Admin main menu, people management, login accounts and the audit log.
 *        Academic screens are in AdminAcademicMenu.cpp; fees/reports in AdminFinanceMenu.cpp.
 */
#include "core/Errors.h"
#include "core/TextTable.h"
#include "services/AuditService.h"
#include "ui/ConsoleIO.h"
#include "ui/Menus.h"
#include "ui/PersonScreens.h"

#include <iostream>

namespace uarms
{

std::vector<MenuItem> AdminMenu::mainItems()
{
    return {
        {"Students (admission records)", [this] { StudentScreen(db_, session_).run(); }},
        {"Faculty (academic staff records)", [this] { FacultyScreen(db_, session_).run(); }},
        {"Admin staff", [this] { AdminStaffScreen(db_, session_).run(); }},
        {"User accounts (logins)", [this] { manageAccounts(); }},
        {"Departments", [this] { manageDepartments(); }},
        {"Programmes", [this] { manageProgrammes(); }},
        {"Courses and curricula", [this] { manageCourses(); }},
        {"Semesters (open/close registration)", [this] { manageSemesters(); }},
        {"Course offerings (classes and lecturers)", [this] { manageOfferings(); }},
        {"Course approvals (assigned by lecturers, approved by heads)", [this] { manageApprovals(); }},
        {"Register / drop courses for a student", [this] { manageRegistrations(); }},
        {"Fees and payments", [this] { manageFees(); }},
        {"Reports (transcript + PDF, graduating list, fees, class list)", [this] { reports(); }},
        {"Audit log", [this] { auditLog(); }},
    };
}

// =============================================================================
// User accounts
// =============================================================================
void AdminMenu::manageAccounts()
{
    AuthService auth(db_);
    auto listAccounts = [&] {
        TextTable t({"User ID", "Username", "Role", "Name", "Active", "Last login"});
        for (const auto& a : auth.listAccounts())
            t.addRow({std::to_string(a.id), a.username, toString(a.role), a.fullName, a.isActive ? "yes" : "NO",
                      a.lastLogin});
        t.print(std::cout);
        std::cout << "  (Create logins from the Students / Faculty / Admin staff screens.)\n\n";
    };
    auto audit = [&](const std::string& action, unsigned int id, const std::string& details) {
        AuditService(db_).log(session_.userId, action, "user_accounts", std::to_string(id), details);
    };

    ui::runMenuLoop(
        "USER ACCOUNTS",
        {
            {"Reset a password",
             [&] {
                 const unsigned int id = io::readId("User id: ");
                 if (!id)
                     return;
                 const std::string pw = io::readPassword("New password: ");
                 auth.resetPassword(id, pw);
                 audit("PASSWORD", id, "reset by admin");
                 io::printSuccess("Password reset.");
             }},
            {"Disable / enable a login",
             [&] {
                 const unsigned int id = io::readId("User id: ");
                 if (!id)
                     return;
                 if (id == session_.userId)
                     throw ValidationError("You cannot disable your own account.");
                 const bool enable = io::confirm("Enable it? (n = disable)");
                 if (auth.setActive(id, enable))
                 {
                     audit("UPDATE", id, enable ? "enabled" : "disabled");
                     io::printSuccess(enable ? "Enabled." : "Disabled.");
                 }
                 else
                     io::printError("No such account.");
             }},
            {"Delete a login (the person's record is kept)",
             [&] {
                 const unsigned int id = io::readId("User id: ");
                 if (!id)
                     return;
                 if (id == session_.userId)
                     throw ValidationError("You cannot delete your own account.");
                 if (io::confirm("Delete login " + std::to_string(id) + "?") && auth.removeAccount(id))
                 {
                     audit("DELETE", id, "");
                     io::printSuccess("Deleted.");
                 }
             }},
        },
        "Back", listAccounts);
}

// =============================================================================
// Audit log
// =============================================================================
void AdminMenu::auditLog()
{
    io::printHeader("AUDIT LOG (latest 50)");
    io::printTable(AuditService(db_).recent(50),
                   {"logged_at", "username", "action", "table_name", "record_id", "details"});
    io::pause();
}

} // namespace uarms
