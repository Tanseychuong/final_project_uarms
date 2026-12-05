#include "ui/MenuKit.h"

#include "core/Errors.h"
#include "core/TextTable.h"
#include "reports/Report.h"
#include "repositories/CourseOfferingRepository.h"
#include "repositories/CourseRepository.h"
#include "repositories/DepartmentRepository.h"
#include "repositories/FacultyRepository.h"
#include "repositories/ProgrammeRepository.h"
#include "repositories/SemesterRepository.h"
#include "repositories/StudentRepository.h"
#include "ui/ConsoleIO.h"

#include <iostream>

namespace uarms::ui
{

void runMenuLoop(const std::string& title, const std::vector<MenuItem>& items, const std::string& backLabel,
                 const std::function<void()>& before)
{
    while (true)
    {
        io::printHeader(title);
        if (before)
            guarded(before);
        for (std::size_t i = 0; i < items.size(); ++i)
            std::cout << (i + 1 < 10 ? "  " : " ") << i + 1 << ". " << items[i].label << '\n';
        std::cout << "  0. " << backLabel << '\n';

        const int choice = io::readInt("Choice: ", 0, static_cast<int>(items.size()));
        if (choice == 0)
            return;
        guarded(items[static_cast<std::size_t>(choice - 1)].action);
    }
}

std::string friendlyDbError(const DatabaseError& e)
{
    switch (e.code())
    {
    case 1451: // ER_ROW_IS_REFERENCED_2
        return "This record is still in use (for example students are enrolled, or programmes/courses belong "
               "to it), so it cannot be deleted. Deactivate or retire it instead.";
    case 1062: // ER_DUP_ENTRY
        return "That value already exists (duplicate code, number, email or username). " + std::string(e.what());
    case 1452: // ER_NO_REFERENCED_ROW_2
        return "A linked record does not exist - check the id you entered.";
    case 3819: // check constraint
        return "A value is outside the allowed range.";
    case 1406: // data too long
        return "One of the values is too long.";
    case 1265:
    case 1366:
        return "One of the values is not valid for its field.";
    case 1644: // SIGNAL from a trigger: the message is already written for users
    {
        const std::string msg = e.what();
        const auto colon = msg.find(": ");
        return colon == std::string::npos ? msg : msg.substr(colon + 2);
    }
    case 2006:
    case 2013:
        return "Lost the connection to the MySQL server. Restart the application.";
    default:
        return std::string("Database error: ") + e.what();
    }
}

void guarded(const std::function<void()>& action)
{
    try
    {
        action();
    }
    catch (const ValidationError& e)
    {
        io::printError(e.what());
    }
    catch (const AccessDeniedError& e)
    {
        io::printError(std::string("Access denied: ") + e.what());
    }
    catch (const DatabaseError& e)
    {
        io::printError(friendlyDbError(e));
    }
    catch (const std::exception& e)
    {
        io::printError(e.what());
    }
}

void showReport(Report& report)
{
    report.generate();
    std::cout << '\n';
    report.print(std::cout);
    std::cout << "\nExport:  1. Text file (.txt)   2. Spreadsheet (.csv)   0. No\n";
    const int choice = io::readInt("Choice: ", 0, 2);
    if (choice == 0)
        return;
    const auto path = report.exportTo("exports", choice == 1 ? Report::Format::Text : Report::Format::Csv);
    io::printSuccess("Saved to " + path);
}

// --- Pickers ---------------------------------------------------------------------
unsigned int pickDepartment(Database& db, const std::string& prompt)
{
    for (const auto& d : DepartmentRepository(db).findAll())
        std::cout << "    [" << d.id << "] " << d.code << " - " << d.name << '\n';
    return io::readId(prompt);
}

unsigned int pickProgramme(Database& db, const std::string& prompt)
{
    for (const auto& p : ProgrammeRepository(db).findAll())
        std::cout << "    [" << p.id << "] " << p.code << " - " << p.degreeType << " " << p.name
                  << (p.isActive ? "" : " (inactive)") << '\n';
    return io::readId(prompt);
}

unsigned int pickSemester(Database& db, const std::string& prompt)
{
    for (const auto& s : SemesterRepository(db).findAll())
        std::cout << "    [" << s.id << "] " << s.label() << (s.registrationOpen ? "  (registration OPEN)" : "")
                  << '\n';
    return io::readId(prompt);
}

unsigned int pickCourse(Database& db, const std::string& prompt)
{
    for (const auto& c : CourseRepository(db).findAll())
        std::cout << "    [" << c.id << "] " << c.code << " - " << c.title << (c.isActive ? "" : " (retired)")
                  << '\n';
    return io::readId(prompt);
}

unsigned int pickOffering(Database& db, unsigned int semesterId, const std::string& prompt)
{
    TextTable t({"ID", "Course", "Title", "Sec", "Lecturer", "Enrolled"});
    for (const auto& o : CourseOfferingRepository(db).findBySemester(semesterId))
        t.addRow({std::to_string(o.id), o.courseCode, o.courseTitle, o.section, o.lecturerName,
                  std::to_string(o.enrolledCount) + "/" + std::to_string(o.capacity)});
    t.print(std::cout);
    return io::readId(prompt);
}

unsigned int pickFaculty(Database& db, const std::string& prompt)
{
    for (const auto& f : FacultyRepository(db).findAll())
        std::cout << "    [" << f.getId() << "] " << f.getFullName() << " (" << f.getStaffNumber() << ", "
                  << f.getDepartmentCode() << ")\n";
    return io::readId(prompt);
}

std::optional<Student> pickStudent(Database& db)
{
    StudentRepository repo(db);
    const std::string text = io::readLine("Student number, or part of a name/email (Enter = cancel): ");
    if (text.empty())
        return std::nullopt;
    if (auto exact = repo.findByNumber(text))
        return exact;

    auto matches = repo.search(text);
    if (matches.empty())
    {
        io::printError("No student matches '" + text + "'.");
        return std::nullopt;
    }
    if (matches.size() == 1)
        return matches.front();

    for (const auto& s : matches)
        std::cout << "    [" << s.getId() << "] " << s.getStudentNumber() << "  " << s.getFullName() << '\n';
    const unsigned int id = io::readId("Pick the student's id: ");
    for (const auto& s : matches)
        if (s.getId() == id)
            return s;
    return std::nullopt;
}

} // namespace uarms::ui
