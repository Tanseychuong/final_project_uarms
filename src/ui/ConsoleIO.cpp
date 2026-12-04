#include "ui/ConsoleIO.h"

#include <algorithm>
#include <iomanip>
#include <iostream>

#ifdef _WIN32
#include <conio.h>
#include <io.h>
#include <cstdio>
#endif

namespace uarms::io
{

std::string readLine(const std::string& prompt)
{
    std::cout << prompt;
    std::string line;
    std::getline(std::cin, line);
    return line;
}

int readInt(const std::string& prompt, int min, int max)
{
    while (true)
    {
        const std::string line = readLine(prompt);
        try
        {
            std::size_t used = 0;
            const int value = std::stoi(line, &used);
            if (used == line.size() && value >= min && value <= max)
                return value;
        }
        catch (const std::exception&)
        {
        }
        std::cout << "  Please enter a number between " << min << " and " << max << ".\n";
    }
}

std::string readPassword(const std::string& prompt)
{
#ifdef _WIN32
    if (!_isatty(_fileno(stdin))) // input is piped/redirected: no console to mask
        return readLine(prompt);
    std::cout << prompt;
    std::string pw;
    for (int ch = _getch(); ch != '\r' && ch != '\n'; ch = _getch())
    {
        if (ch == '\b')
        {
            if (!pw.empty())
            {
                pw.pop_back();
                std::cout << "\b \b";
            }
        }
        else if (ch >= 32 && ch < 127)
        {
            pw.push_back(static_cast<char>(ch));
            std::cout << '*';
        }
    }
    std::cout << '\n';
    return pw;
#else
    return readLine(prompt);
#endif
}

void printHeader(const std::string& title)
{
    const std::string bar(title.size() + 8, '=');
    std::cout << '\n' << bar << "\n    " << title << "\n" << bar << '\n';
}

void printTable(const ResultSet& rows, const std::vector<std::string>& columns)
{
    if (rows.empty())
    {
        std::cout << "  (no records)\n";
        return;
    }
    std::vector<std::size_t> widths;
    for (const auto& col : columns)
    {
        std::size_t w = col.size();
        for (const auto& row : rows)
            if (auto it = row.find(col); it != row.end())
                w = std::max(w, it->second.size());
        widths.push_back(w + 2);
    }
    for (std::size_t i = 0; i < columns.size(); ++i)
        std::cout << std::left << std::setw(static_cast<int>(widths[i])) << columns[i];
    std::cout << '\n';
    for (auto w : widths)
        std::cout << std::string(w - 1, '-') << ' ';
    std::cout << '\n';
    for (const auto& row : rows)
    {
        for (std::size_t i = 0; i < columns.size(); ++i)
        {
            auto it = row.find(columns[i]);
            std::cout << std::left << std::setw(static_cast<int>(widths[i]))
                      << (it != row.end() ? it->second : "");
        }
        std::cout << '\n';
    }
}

void pause()
{
    readLine("\nPress Enter to continue...");
}

} // namespace uarms::io
