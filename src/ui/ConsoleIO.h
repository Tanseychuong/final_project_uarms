#pragma once
/**
 * @file ConsoleIO.h
 * @brief Small helpers for safe console input and simple table output.
 */
#include "db/Database.h"

#include <string>
#include <vector>

namespace uarms::io
{

/// Prompt and read a whole line (never leaves junk in std::cin).
std::string readLine(const std::string& prompt);

/// Prompt until the user enters an integer in [min, max].
int readInt(const std::string& prompt, int min, int max);

/// Read a password without echoing it to the screen (Windows), falls back to plain input.
std::string readPassword(const std::string& prompt);

void printHeader(const std::string& title);

/// Print rows as an aligned table using the given columns (in order).
void printTable(const ResultSet& rows, const std::vector<std::string>& columns);

void pause();

} // namespace uarms::io
