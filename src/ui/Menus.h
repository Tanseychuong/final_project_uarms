#pragma once
/**
 * @file Menus.h
 * @brief Role-specific menus. Each role sees only what it is allowed to do.
 *
 * Polymorphism: main() holds a std::unique_ptr<Menu> and calls run() without
 * knowing which concrete menu it got. Menu::forSession() is a factory that
 * picks AdminMenu, FacultyMenu or StudentMenu from the logged-in user's role.
 *
 * The menus only collect input and show results. Every rule (who may grade,
 * when a student may register, ...) is enforced again in the services, so a
 * mistake in a menu cannot bypass security.
 */
#include "db/Database.h"
#include "services/AuthService.h"
#include "ui/MenuKit.h"

#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace uarms
{

class Menu
{
  public:
    Menu(Database& db, Session session) : db_(db), session_(std::move(session)) {}
    virtual ~Menu() = default;
    Menu(const Menu&) = delete;
    Menu& operator=(const Menu&) = delete;

    /// Shows the main menu until the user logs out.
    void run();

    /// Factory: returns the right menu for the logged-in user's role.
    static std::unique_ptr<Menu> forSession(Database& db, const Session& session);

  protected:
    /// Heading of the main menu.
    virtual std::string title() const = 0;
    /// The role's own main-menu entries ("Change my password" is added by run()).
    virtual std::vector<MenuItem> mainItems() = 0;

    void changeMyPassword();

    Database& db_;
    Session session_;
};

// =============================================================================
class AdminMenu : public Menu
{
  public:
    using Menu::Menu;

  protected:
    std::string title() const override { return "ADMIN MENU - " + session_.fullName; }
    std::vector<MenuItem> mainItems() override;

  private:
    // AdminMenu.cpp
    void manageAccounts();
    void auditLog();
    // AdminAcademicMenu.cpp
    void manageDepartments();
    void manageProgrammes();
    void manageCourses();
    void manageSemesters();
    void manageOfferings();
    void manageRegistrations();
    void manageApprovals();
    // AdminFinanceMenu.cpp
    void manageFees();
    void reports();
};

// =============================================================================
class FacultyMenu : public Menu
{
  public:
    using Menu::Menu;

  protected:
    std::string title() const override { return "FACULTY MENU - " + session_.fullName; }
    std::vector<MenuItem> mainItems() override;

  private:
    void myProfile();
    void myCourses();
    void classList();
    void enterGrades();
    void removeGrade();
    void assignCourses();
    void myAssignments();
    /// Head of department only: approve or reject courses assigned to students.
    void reviewApprovals();
    /// Lists the lecturer's offerings and lets them pick one of their own. 0 = cancel.
    unsigned int pickMyOffering();
};

// =============================================================================
class StudentMenu : public Menu
{
  public:
    using Menu::Menu;

  protected:
    std::string title() const override { return "STUDENT MENU - " + session_.fullName; }
    std::vector<MenuItem> mainItems() override;

  private:
    void myProfile();
    void myTranscript();
    void myApprovals();
    void registerCourses();
    void myRegistrations();
    void dropCourse();
    void feeBalance();
};

} // namespace uarms
