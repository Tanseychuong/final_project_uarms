#include "ui/Menus.h"

#include "repositories/DepartmentRepository.h"
#include "ui/ConsoleIO.h"

#include <iostream>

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

// =============================================================================
// Admin
// =============================================================================
void AdminMenu::run()
{
    while (true)
    {
        io::printHeader("ADMIN MENU - " + session_.fullName);
        std::cout << " 1. Manage departments (CRUD example)\n"
                  << " 2. Manage students            [TODO]\n"
                  << " 3. Manage faculty             [TODO]\n"
                  << " 4. Manage programmes/courses  [TODO]\n"
                  << " 5. Manage semesters/offerings [TODO]\n"
                  << " 6. Record fee payment         [TODO]\n"
                  << " 7. Generate student transcript\n"
                  << " 8. Graduating list report\n"
                  << " 0. Log out\n";
        switch (io::readInt("Choice: ", 0, 8))
        {
        case 1: manageDepartments(); break;
        case 7: transcriptReport(); break;
        case 8: graduatingListReport(); break;
        case 0: return;
        default: std::cout << "Not implemented yet.\n"; break;
        }
    }
}

void AdminMenu::manageDepartments()
{
    DepartmentRepository repo(db_);
    while (true)
    {
        io::printHeader("DEPARTMENTS");
        for (const auto& d : repo.findAll())
            std::cout << "  [" << d.id << "] " << d.code << " - " << d.name << '\n';
        std::cout << "\n 1. Add  2. Rename  3. Delete  0. Back\n";
        const int choice = io::readInt("Choice: ", 0, 3);
        try
        {
            if (choice == 0)
                return;
            if (choice == 1)
            {
                Department d;
                d.code = io::readLine("Code: ");
                d.name = io::readLine("Name: ");
                std::cout << "Created department #" << repo.create(d) << '\n';
            }
            else if (choice == 2)
            {
                const auto id = static_cast<unsigned int>(io::readInt("Department id: ", 1, 1000000));
                if (auto d = repo.findById(id))
                {
                    d->name = io::readLine("New name: ");
                    repo.update(*d);
                    std::cout << "Updated.\n";
                }
                else
                    std::cout << "No such department.\n";
            }
            else if (choice == 3)
            {
                const auto id = static_cast<unsigned int>(io::readInt("Department id: ", 1, 1000000));
                std::cout << (repo.remove(id) ? "Deleted.\n" : "No such department.\n");
            }
        }
        catch (const DatabaseError& e)
        {
            // e.g. FK violation when programmes still belong to the department
            std::cout << "Database error: " << e.what() << '\n';
        }
    }
}

void AdminMenu::transcriptReport()
{
    const std::string number = io::readLine("Student number (e.g. 2023-0001): ");
    auto rows = db_.query("SELECT academic_year, term, course_code, course_title, credits, score, letter, "
                          "grade_point FROM v_transcript WHERE student_number = ? "
                          "ORDER BY academic_year, term, course_code",
                          {number});
    io::printHeader("TRANSCRIPT - " + number);
    io::printTable(rows, {"academic_year", "term", "course_code", "course_title", "credits", "letter",
                          "grade_point"});
    auto cgpa = db_.query("SELECT cgpa, credits_attempted FROM v_student_cgpa WHERE student_number = ?",
                          {number});
    if (!cgpa.empty())
        std::cout << "\nCredits: " << cgpa[0].at("credits_attempted") << "   CGPA: " << cgpa[0].at("cgpa")
                  << '\n';
    io::pause();
}

void AdminMenu::graduatingListReport()
{
    io::printHeader("GRADUATING LIST");
    io::printTable(db_.query("SELECT * FROM v_graduating_list"),
                   {"student_number", "student_name", "programme", "cgpa", "degree_class"});
    io::pause();
}

// =============================================================================
// Faculty
// =============================================================================
void FacultyMenu::run()
{
    while (true)
    {
        io::printHeader("FACULTY MENU - " + session_.fullName);
        std::cout << " 1. My course offerings\n"
                  << " 2. Enter / update grades  [TODO]\n"
                  << " 3. Class list             [TODO]\n"
                  << " 0. Log out\n";
        switch (io::readInt("Choice: ", 0, 3))
        {
        case 1: myCourses(); break;
        case 0: return;
        default: std::cout << "Not implemented yet.\n"; break;
        }
    }
}

void FacultyMenu::myCourses()
{
    // Faculty only ever see offerings they teach (access control in the WHERE clause).
    auto rows = db_.query("SELECT o.offering_id, c.code, c.title, s.academic_year, s.term, o.section, "
                          "  (SELECT COUNT(*) FROM enrollments e WHERE e.offering_id = o.offering_id "
                          "     AND e.status <> 'Dropped') AS enrolled "
                          "FROM course_offerings o "
                          "JOIN courses c ON c.course_id = o.course_id "
                          "JOIN semesters s ON s.semester_id = o.semester_id "
                          "WHERE o.faculty_id = ? ORDER BY s.start_date DESC, c.code",
                          {session_.personId});
    io::printHeader("MY COURSES");
    io::printTable(rows, {"offering_id", "code", "title", "academic_year", "term", "section", "enrolled"});
    io::pause();
}

// =============================================================================
// Student
// =============================================================================
void StudentMenu::run()
{
    while (true)
    {
        io::printHeader("STUDENT MENU - " + session_.fullName);
        std::cout << " 1. My transcript\n"
                  << " 2. Register for courses  [TODO]\n"
                  << " 3. My fee balance\n"
                  << " 0. Log out\n";
        switch (io::readInt("Choice: ", 0, 3))
        {
        case 1: myTranscript(); break;
        case 3: feeBalance(); break;
        case 0: return;
        default: std::cout << "Not implemented yet.\n"; break;
        }
    }
}

void StudentMenu::myTranscript()
{
    // Students can only query their OWN id - taken from the session, never typed in.
    auto rows = db_.query("SELECT academic_year, term, course_code, course_title, credits, letter, grade_point "
                          "FROM v_transcript WHERE student_id = ? ORDER BY academic_year, term, course_code",
                          {session_.personId});
    io::printHeader("MY TRANSCRIPT");
    io::printTable(rows, {"academic_year", "term", "course_code", "course_title", "credits", "letter",
                          "grade_point"});
    auto cgpa = db_.query("SELECT cgpa FROM v_student_cgpa WHERE student_id = ?", {session_.personId});
    if (!cgpa.empty())
        std::cout << "\nCGPA: " << cgpa[0].at("cgpa") << '\n';
    io::pause();
}

void StudentMenu::feeBalance()
{
    auto rows = db_.query("SELECT academic_year, term, billed, paid, billed - paid AS balance "
                          "FROM v_fee_balance WHERE student_id = ? AND billed > 0",
                          {session_.personId});
    io::printHeader("MY FEES");
    io::printTable(rows, {"academic_year", "term", "billed", "paid", "balance"});
    io::pause();
}

} // namespace uarms
