#pragma once
/**
 * @file ConsoleIO.h
 * @brief Small helpers for safe console input and simple table output.
 *
 * Every reader keeps prompting until the input is valid, so the menus never
 * have to deal with bad input themselves. The "current" parameter used by the
 * edit helpers is shown in brackets; pressing Enter keeps it.
 */
#include "db/Database.h"

#include <string>
#include <vector>

namespace uarms::io
{

/// Thrown when standard input is closed (Ctrl+Z / end of a piped script).
/// Deliberately not a std::exception, so menus' error handlers don't swallow it;
/// main() catches it and exits cleanly.
struct EndOfInput
{
};

/// Prompt and read a whole line (never leaves junk in std::cin). Surrounding spaces are trimmed.
std::string readLine(const std::string& prompt);

/// Like readLine but refuses an empty answer.
std::string readRequired(const std::string& prompt);

/// Edit helper: shows "[current]" and returns current if the user just presses Enter.
std::string readWithDefault(const std::string& prompt, const std::string& current);

/// Prompt until the user enters an integer in [min, max].
int readInt(const std::string& prompt, int min, int max);

/// Edit helper for integers; Enter keeps current.
int readIntWithDefault(const std::string& prompt, int min, int max, int current);

/// Prompt for an optional integer in [min, max]; Enter returns 0.
int readOptionalInt(const std::string& prompt, int min, int max);

/// Prompt until the user enters a number in [min, max]. Enter keeps current if allowEmpty.
double readDouble(const std::string& prompt, double min, double max);
double readDoubleWithDefault(const std::string& prompt, double min, double max, double current);

/// Prompt for a positive record id. Returns 0 if the user presses Enter (cancel).
unsigned int readId(const std::string& prompt);

/// Prompt for a date in YYYY-MM-DD form. If optional, Enter returns current (may be "").
std::string readDate(const std::string& prompt, bool optional, const std::string& current = "");

/// Numbered pick-list; returns the chosen option. Enter keeps current (if not empty).
std::string readChoice(const std::string& prompt, const std::vector<std::string>& options,
                       const std::string& current = "");

/// Asks a yes/no question. Returns true for y/yes.
bool confirm(const std::string& question);

/// Read a password without echoing it to the screen (Windows), falls back to plain input.
std::string readPassword(const std::string& prompt);

void printHeader(const std::string& title);

/// Print rows as an aligned table using the given columns (in order).
void printTable(const ResultSet& rows, const std::vector<std::string>& columns);

void printSuccess(const std::string& message);
void printError(const std::string& message);

void pause();

/// True if s is a valid calendar date written as YYYY-MM-DD.
bool isValidDate(const std::string& s);

} // namespace uarms::io
