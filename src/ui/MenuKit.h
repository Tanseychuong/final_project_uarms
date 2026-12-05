#pragma once
/**
 * @file MenuKit.h
 * @brief Building blocks shared by every menu: a numbered menu loop with
 *        central error handling, and pickers for choosing records.
 *
 * Error handling lives here once: any ValidationError, AccessDeniedError or
 * DatabaseError thrown by an action is turned into a friendly message and the
 * menu carries on. The application never crashes because of bad input.
 */
#include "db/Database.h"
#include "models/Student.h"

#include <functional>
#include <optional>
#include <string>
#include <vector>

namespace uarms
{

class Report;

/// One numbered entry in a menu.
struct MenuItem
{
    std::string label;
    std::function<void()> action;
};

namespace ui
{

/// Shows title + numbered items + "0. <backLabel>" until the user picks 0.
/// @param before optional callback run before each display (e.g. to print a summary).
void runMenuLoop(const std::string& title, const std::vector<MenuItem>& items,
                 const std::string& backLabel = "Back", const std::function<void()>& before = {});

/// Runs action and converts known exceptions into messages on the console.
void guarded(const std::function<void()>& action);

/// Translates MySQL error codes into advice a registry clerk can act on.
std::string friendlyDbError(const DatabaseError& e);

/// Generates the report, prints it, and offers to export it to exports/ as .txt or .csv.
void showReport(Report& report);

// --- Pickers: list choices and return an id, or 0 if the user cancels ------------
unsigned int pickDepartment(Database& db, const std::string& prompt = "Department id: ");
unsigned int pickProgramme(Database& db, const std::string& prompt = "Programme id: ");
unsigned int pickSemester(Database& db, const std::string& prompt = "Semester id: ");
unsigned int pickCourse(Database& db, const std::string& prompt = "Course id: ");
unsigned int pickOffering(Database& db, unsigned int semesterId, const std::string& prompt = "Offering id: ");
/// Lists lecturers (optionally all) and returns a person id; 0 = none/cancel.
unsigned int pickFaculty(Database& db, const std::string& prompt = "Lecturer id (Enter = none): ");
/// Finds a student by exact number or by searching name/email. nullopt = cancelled.
std::optional<Student> pickStudent(Database& db);

} // namespace ui
} // namespace uarms
