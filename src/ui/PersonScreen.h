#pragma once
/**
 * @file PersonScreen.h
 * @brief Generic admin screen for managing any kind of Person (class template).
 *
 * Students, lecturers and admin staff are managed the same way: list, search,
 * view, add, edit, delete, create a login. PersonScreen<T> implements all of
 * that once. Subclasses only describe what is different about their type:
 * the extra form fields, the list columns, and any extra menu actions.
 *
 * OOP used here: class template, abstract base with pure virtual hooks,
 * protected helpers reused by every subclass, and the shared base-class form
 * (fillPersonFields takes a Person&, so it works for every subtype).
 */
#include "core/Errors.h"
#include "core/TextTable.h"
#include "repositories/PersonRepository.h"
#include "services/AuditService.h"
#include "services/AuthService.h"
#include "ui/ConsoleIO.h"
#include "ui/MenuKit.h"

#include <utility>

#include <iostream>
#include <optional>
#include <string>
#include <vector>

namespace uarms
{

template <typename T>
class PersonScreen
{
  public:
    PersonScreen(Database& db, const Session& session, std::string title)
        : db_(db), session_(session), title_(std::move(title))
    {
    }
    virtual ~PersonScreen() = default;
    PersonScreen(const PersonScreen&) = delete;
    PersonScreen& operator=(const PersonScreen&) = delete;

    /// Shows the screen until the user goes back.
    void run()
    {
        std::vector<MenuItem> items{
            {"List all", [this] { list(); }},
            {"Search", [this] { search(); }},
            {"View full profile", [this] { view(); }},
            {"Add new", [this] { add(); }},
            {"Edit", [this] { edit(); }},
            {"Delete", [this] { remove(); }},
            {"Create login account", [this] { createLogin(); }},
        };
        addExtraItems(items);
        ui::runMenuLoop(title_, items, "Back", [this] {
            std::cout << "  " << repo().count() << " record(s) on file.\n\n";
        });
    }

  protected:
    // --- Hooks ----------------------------------------------------------------------
    virtual PersonRepository<T>& repo() = 0;
    /// Prompts for the subtype's own fields (current values shown as defaults).
    virtual void fillDetails(T& item, bool isNew) = 0;
    virtual std::vector<std::string> columns() const = 0;
    virtual std::vector<std::string> cells(const T& item) const = 0;
    /// Lets a subclass add menu entries (e.g. "Change status" for students).
    virtual void addExtraItems(std::vector<MenuItem>& /*items*/) {}

    // --- Shared helpers -------------------------------------------------------------
    /// Asks for id, or text to search; returns the chosen record.
    std::optional<T> choose()
    {
        const std::string in = io::readLine("Id, number or name (Enter = cancel): ");
        if (in.empty())
            return std::nullopt;
        if (in.find_first_not_of("0123456789") == std::string::npos)
        {
            auto found = repo().findById(static_cast<unsigned int>(std::stoul(in)));
            if (!found)
                io::printError("No record with id " + in + ".");
            return found;
        }
        auto matches = repo().search(in);
        if (matches.empty())
        {
            io::printError("Nothing matches '" + in + "'.");
            return std::nullopt;
        }
        if (matches.size() == 1)
            return matches.front();
        printList(matches);
        const unsigned int id = io::readId("Pick an id: ");
        for (auto& m : matches)
            if (m.getId() == id)
                return m;
        return std::nullopt;
    }

    void printList(const std::vector<T>& people) const
    {
        std::vector<std::string> headers{"ID"};
        for (const auto& c : columns())
            headers.push_back(c);
        TextTable table(headers);
        for (const auto& p : people)
        {
            std::vector<std::string> row{std::to_string(p.getId())};
            for (auto& c : cells(p))
                row.push_back(std::move(c));
            table.addRow(std::move(row));
        }
        table.print(std::cout);
    }

    /// Form for the fields every Person has. Works for any subtype (takes the base class).
    /// New records show grey examples in each box; edit forms show the current value,
    /// which the user can keep (Enter) or simply type over.
    static void fillPersonFields(Person& p)
    {
        p.setFirstName(requiredWithDefault("First name: ", p.getFirstName(), "e.g. Kwame"));
        p.setMiddleName(io::readWithDefault("Middle name: ", p.getMiddleName(), "optional"));
        p.setLastName(requiredWithDefault("Last name: ", p.getLastName(), "e.g. Mensah"));
        p.setDateOfBirth(io::readDate("Date of birth (YYYY-MM-DD, Enter = skip): ", true, p.getDateOfBirth()));
        p.setGender(io::readChoice("Gender: ", {"Male", "Female", "Other"}, p.getGender()));
        p.setNationality(io::readWithDefault("Nationality: ", p.getNationality(), "e.g. Ghanaian"));
        while (true)
        {
            try
            {
                p.setEmail(requiredWithDefault("Email: ", p.getEmail(), "e.g. kmensah@ashesi.edu.gh"));
                break;
            }
            catch (const ValidationError& e)
            {
                io::printError(e.what());
                p.setEmail("");
            }
        }
        p.setPhone(io::readWithDefault("Phone: ", p.getPhone(), "e.g. +233 24 123 4567"));
        p.setAddress(io::readWithDefault("Address: ", p.getAddress(), "e.g. 1 University Ave, Berekuso"));
    }

    /// Required field: on a new record shows the example hint; on an edit, the current value.
    static std::string requiredWithDefault(const std::string& prompt, const std::string& current,
                                           const std::string& example = "")
    {
        return current.empty() ? io::readRequired(prompt, example) : io::readWithDefault(prompt, current);
    }

    void audit(const std::string& action, unsigned int id, const std::string& details)
    {
        AuditService(db_).log(session_.userId, action, "persons", std::to_string(id), details);
    }

    Database& db_;
    const Session& session_;

  private:
    // --- Standard actions ---------------------------------------------------------
    void list()
    {
        const unsigned int pageSize = 20;
        unsigned int page = 0;
        while (true)
        {
            auto people = repo().findPage(page * pageSize, pageSize);
            printList(people);
            std::cout << "  Page " << page + 1 << ".  n = next, p = previous, Enter = done\n";
            const std::string cmd = io::readLine("> ");
            if (cmd == "n" && people.size() == pageSize)
                ++page;
            else if (cmd == "p" && page > 0)
                --page;
            else if (cmd.empty())
                return;
        }
    }

    void search()
    {
        const std::string text = io::readRequired("Search for: ");
        printList(repo().search(text));
    }

    void view()
    {
        if (auto p = choose())
        {
            std::cout << '\n';
            p->display(std::cout); // polymorphic: Student/Faculty/AdminStaff print their own fields
            if (auto acc = AuthService(db_).findAccountByPerson(p->getId()))
                std::cout << "Login       : " << acc->username << (acc->isActive ? "" : " (disabled)") << '\n';
            else
                std::cout << "Login       : (none)\n";
        }
    }

    void add()
    {
        T item;
        std::cout << "Enter the details from the application form.\n";
        fillPersonFields(item);
        fillDetails(item, true);
        const unsigned int id = repo().create(item); // validates; one transaction for both tables
        audit("CREATE", id, item.getFullName());
        io::printSuccess("Saved " + item.getFullName() + " with id " + std::to_string(id) + ".");
        if (io::confirm("Create a login account now?"))
            createLoginFor(id, item.getFullName());
    }

    void edit()
    {
        auto item = choose();
        if (!item)
            return;
        std::cout << (io::isInteractive() ? "Each box shows the current value: press Enter to keep it, or just type the new one.\n"
                                          : "Press Enter to keep the value in [brackets].\n");
        fillPersonFields(*item);
        fillDetails(*item, false);
        repo().update(*item);
        audit("UPDATE", item->getId(), item->getFullName());
        io::printSuccess("Updated.");
    }

    void remove()
    {
        auto item = choose();
        if (!item)
            return;
        item->display(std::cout);
        if (!io::confirm("Delete this record and its login permanently?"))
            return;
        if (repo().remove(item->getId()))
        {
            audit("DELETE", item->getId(), item->getFullName());
            io::printSuccess("Deleted.");
        }
    }

    void createLogin()
    {
        if (auto item = choose())
            createLoginFor(item->getId(), item->getFullName());
    }

    void createLoginFor(unsigned int personId, const std::string& name)
    {
        AuthService auth(db_);
        if (auto acc = auth.findAccountByPerson(personId))
        {
            io::printError(name + " already has the login '" + acc->username + "'.");
            return;
        }
        const std::string username = io::readRequired("Username: ", "e.g. kmensah");
        const std::string pw = io::readPassword("Initial password (6+ chars, letter and digit): ");
        if (io::readPassword("Repeat password: ") != pw)
            throw ValidationError("The passwords do not match.");
        const unsigned int userId = auth.createAccount(personId, username, pw);
        AuditService(db_).log(session_.userId, "CREATE", "user_accounts", std::to_string(userId), username);
        io::printSuccess("Login '" + username + "' created for " + name + ".");
    }

    std::string title_;
};

} // namespace uarms
