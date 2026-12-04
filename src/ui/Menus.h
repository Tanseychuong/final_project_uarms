#pragma once
/**
 * @file Menus.h
 * @brief Role-specific menus. Each role sees only what it is allowed to do.
 *
 * Polymorphism: main() holds a std::unique_ptr<Menu> and calls run() without
 * knowing which concrete menu it got.
 */
#include "db/Database.h"
#include "services/AuthService.h"

#include <memory>
#include <utility>

namespace uarms
{

class Menu
{
  public:
    Menu(Database& db, Session session) : db_(db), session_(std::move(session)) {}
    virtual ~Menu() = default;
    virtual void run() = 0;

    /// Factory: returns the right menu for the logged-in user's role.
    static std::unique_ptr<Menu> forSession(Database& db, const Session& session);

  protected:
    Database& db_;
    Session session_;
};

class AdminMenu : public Menu
{
  public:
    using Menu::Menu;
    void run() override;

  private:
    void manageDepartments();
    void transcriptReport();
    void graduatingListReport();
};

class FacultyMenu : public Menu
{
  public:
    using Menu::Menu;
    void run() override;

  private:
    void myCourses();
};

class StudentMenu : public Menu
{
  public:
    using Menu::Menu;
    void run() override;

  private:
    void myTranscript();
    void feeBalance();
};

} // namespace uarms
