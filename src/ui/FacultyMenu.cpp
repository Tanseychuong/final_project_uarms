/**
 * @file FacultyMenu.cpp
 * @brief What a lecturer can do: see their classes, class lists, and enter grades.
 *
 * Every action goes through GradeService, which checks that the lecturer
 * teaches the offering. The offering id typed here is never trusted on its own.
 */
#include "core/Errors.h"
#include "core/TextTable.h"
#include "reports/Reports.h"
#include "repositories/FacultyRepository.h"
#include "services/GradeService.h"
#include "ui/ConsoleIO.h"
#include "ui/Menus.h"

#include <iostream>

namespace uarms
{

std::vector<MenuItem> FacultyMenu::mainItems()
{
    return {
        {"My profile", [this] { myProfile(); }},
        {"My course offerings", [this] { myCourses(); }},
        {"Class list (view / export)", [this] { classList(); }},
        {"Enter or update grades", [this] { enterGrades(); }},
        {"Remove a grade entered by mistake", [this] { removeGrade(); }},
    };
}

void FacultyMenu::myProfile()
{
    if (auto me = FacultyRepository(db_).findById(session_.personId))
    {
        std::cout << '\n';
        me->display(std::cout);
    }
    io::pause();
}

void FacultyMenu::myCourses()
{
    TextTable t({"ID", "Course", "Title", "Semester", "Sec", "Enrolled"});
    for (const auto& o : GradeService(db_).myOfferings(session_))
        t.addRow({std::to_string(o.id), o.courseCode, o.courseTitle, o.semesterLabel, o.section,
                  std::to_string(o.enrolledCount) + "/" + std::to_string(o.capacity)});
    io::printHeader("MY COURSES");
    t.print(std::cout);
    io::pause();
}

unsigned int FacultyMenu::pickMyOffering()
{
    TextTable t({"ID", "Course", "Title", "Semester", "Sec", "Enrolled"});
    for (const auto& o : GradeService(db_).myOfferings(session_))
        t.addRow({std::to_string(o.id), o.courseCode, o.courseTitle, o.semesterLabel, o.section,
                  std::to_string(o.enrolledCount)});
    t.print(std::cout);
    return io::readId("Offering id (Enter = cancel): ");
}

void FacultyMenu::classList()
{
    const unsigned int id = pickMyOffering();
    if (!id)
        return;
    GradeService(db_).classList(session_, id); // access check before showing anything
    ClassListReport r(db_, id);
    ui::showReport(r);
}

void FacultyMenu::enterGrades()
{
    const unsigned int offeringId = pickMyOffering();
    if (!offeringId)
        return;
    GradeService svc(db_);
    auto roster = svc.classList(session_, offeringId); // throws if not this lecturer's class

    io::printHeader("ENTER GRADES");
    io::printTable(roster, {"enrollment_id", "student_number", "student_name", "status", "score", "letter"});
    std::cout << "\n 1. Grade every student in turn (Enter skips a student)\n"
              << " 2. Grade one student by enrollment id\n";
    const int mode = io::readInt("Choice: ", 1, 2);

    auto gradeOne = [&](unsigned int enrollmentId, const std::string& label, const std::string& current) {
        const std::string prompt = "  " + label + (current.empty() ? "" : " [" + current + "]") + " score 0-100: ";
        while (true)
        {
            const std::string in = io::readLine(prompt);
            if (in.empty())
                return;
            try
            {
                const Grade g = svc.recordGrade(session_, enrollmentId, std::stod(in));
                io::printSuccess(TextTable::fixed(g.getScore()) + " -> " + g.getLetter());
                return;
            }
            catch (const std::invalid_argument&)
            {
                io::printError("Type a number, or press Enter to skip.");
            }
            catch (const ValidationError& e)
            {
                io::printError(e.what());
            }
        }
    };

    if (mode == 1)
    {
        for (const auto& row : roster)
            ui::guarded([&] {
                gradeOne(colUInt(row, "enrollment_id"),
                         colText(row, "student_number") + " " + colText(row, "student_name"), colText(row, "score"));
            });
    }
    else if (const unsigned int id = io::readId("Enrollment id: "))
    {
        gradeOne(id, "Enrollment " + std::to_string(id), "");
    }
}

void FacultyMenu::removeGrade()
{
    const unsigned int offeringId = pickMyOffering();
    if (!offeringId)
        return;
    io::printTable(GradeService(db_).classList(session_, offeringId),
                   {"enrollment_id", "student_number", "student_name", "score", "letter"});
    const unsigned int id = io::readId("Enrollment id whose grade to remove: ");
    if (id && io::confirm("Remove this grade?"))
    {
        GradeService(db_).removeGrade(session_, id);
        io::printSuccess("Grade removed; the student is back to 'Registered'.");
    }
}

} // namespace uarms
