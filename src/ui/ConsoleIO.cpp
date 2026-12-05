#include "ui/ConsoleIO.h"

#include "core/TextTable.h"

#include <cctype>
#include <iostream>

#ifdef _WIN32
#include <conio.h>
#include <cstdio>
#include <io.h>
#endif

namespace uarms::io
{

namespace
{
std::string trim(const std::string& s)
{
    const auto first = s.find_first_not_of(" \t\r\n");
    if (first == std::string::npos)
        return "";
    const auto last = s.find_last_not_of(" \t\r\n");
    return s.substr(first, last - first + 1);
}

bool parseInt(const std::string& line, int& value)
{
    try
    {
        std::size_t used = 0;
        value = std::stoi(line, &used);
        return used == line.size();
    }
    catch (const std::exception&)
    {
        return false;
    }
}

bool parseDouble(const std::string& line, double& value)
{
    try
    {
        std::size_t used = 0;
        value = std::stod(line, &used);
        return used == line.size();
    }
    catch (const std::exception&)
    {
        return false;
    }
}

std::string withCurrent(const std::string& prompt, const std::string& current)
{
    // "Email: " -> "Email [a@b.com]: "
    std::string p = prompt;
    const auto colon = p.rfind(':');
    const std::string shown = current.empty() ? "-" : current;
    if (colon != std::string::npos)
        p.insert(colon, " [" + shown + "]");
    else
        p += " [" + shown + "] ";
    return p;
}
} // namespace

std::string readLine(const std::string& prompt)
{
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line))
        throw EndOfInput{};
    return trim(line);
}

std::string readRequired(const std::string& prompt)
{
    while (true)
    {
        std::string v = readLine(prompt);
        if (!v.empty())
            return v;
        std::cout << "  This field is required.\n";
    }
}

std::string readWithDefault(const std::string& prompt, const std::string& current)
{
    const std::string v = readLine(withCurrent(prompt, current));
    return v.empty() ? current : v;
}

int readInt(const std::string& prompt, int min, int max)
{
    while (true)
    {
        int value = 0;
        if (parseInt(readLine(prompt), value) && value >= min && value <= max)
            return value;
        std::cout << "  Please enter a number between " << min << " and " << max << ".\n";
    }
}

int readIntWithDefault(const std::string& prompt, int min, int max, int current)
{
    while (true)
    {
        const std::string line = readLine(withCurrent(prompt, std::to_string(current)));
        if (line.empty())
            return current;
        int value = 0;
        if (parseInt(line, value) && value >= min && value <= max)
            return value;
        std::cout << "  Please enter a number between " << min << " and " << max << ".\n";
    }
}

int readOptionalInt(const std::string& prompt, int min, int max)
{
    while (true)
    {
        const std::string line = readLine(prompt);
        if (line.empty())
            return 0;
        int value = 0;
        if (parseInt(line, value) && value >= min && value <= max)
            return value;
        std::cout << "  Please enter a number between " << min << " and " << max << ", or press Enter.\n";
    }
}

double readDouble(const std::string& prompt, double min, double max)
{
    while (true)
    {
        double value = 0.0;
        if (parseDouble(readLine(prompt), value) && value >= min && value <= max)
            return value;
        std::cout << "  Please enter a number between " << min << " and " << max << ".\n";
    }
}

double readDoubleWithDefault(const std::string& prompt, double min, double max, double current)
{
    while (true)
    {
        const std::string line = readLine(withCurrent(prompt, TextTable::fixed(current)));
        if (line.empty())
            return current;
        double value = 0.0;
        if (parseDouble(line, value) && value >= min && value <= max)
            return value;
        std::cout << "  Please enter a number between " << min << " and " << max << ".\n";
    }
}

unsigned int readId(const std::string& prompt)
{
    while (true)
    {
        const std::string line = readLine(prompt);
        if (line.empty())
            return 0;
        int value = 0;
        if (parseInt(line, value) && value > 0)
            return static_cast<unsigned int>(value);
        std::cout << "  Please enter a positive id, or press Enter to cancel.\n";
    }
}

bool isValidDate(const std::string& s)
{
    if (s.size() != 10 || s[4] != '-' || s[7] != '-')
        return false;
    for (std::size_t i : {0u, 1u, 2u, 3u, 5u, 6u, 8u, 9u})
        if (!std::isdigit(static_cast<unsigned char>(s[i])))
            return false;
    const int y = std::stoi(s.substr(0, 4));
    const int m = std::stoi(s.substr(5, 2));
    const int d = std::stoi(s.substr(8, 2));
    if (y < 1900 || y > 2100 || m < 1 || m > 12 || d < 1)
        return false;
    static const int daysIn[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    const bool leap = (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
    const int maxDay = (m == 2 && leap) ? 29 : daysIn[m - 1];
    return d <= maxDay;
}

std::string readDate(const std::string& prompt, bool optional, const std::string& current)
{
    while (true)
    {
        const std::string line = readLine(optional ? withCurrent(prompt, current) : prompt);
        if (line.empty() && optional)
            return current;
        if (isValidDate(line))
            return line;
        std::cout << "  Please enter a real date as YYYY-MM-DD.\n";
    }
}

std::string readChoice(const std::string& prompt, const std::vector<std::string>& options,
                       const std::string& current)
{
    for (std::size_t i = 0; i < options.size(); ++i)
        std::cout << "    " << i + 1 << ". " << options[i] << '\n';
    while (true)
    {
        const std::string line = readLine(current.empty() ? prompt : withCurrent(prompt, current));
        if (line.empty() && !current.empty())
            return current;
        int n = 0;
        if (parseInt(line, n) && n >= 1 && n <= static_cast<int>(options.size()))
            return options[static_cast<std::size_t>(n - 1)];
        std::cout << "  Pick a number from 1 to " << options.size() << ".\n";
    }
}

bool confirm(const std::string& question)
{
    while (true)
    {
        std::string a = readLine(question + " (y/n): ");
        for (auto& c : a)
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        if (a == "y" || a == "yes")
            return true;
        if (a == "n" || a == "no")
            return false;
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
        if (ch == 3 || ch == 26) // Ctrl+C / Ctrl+Z
            throw EndOfInput{};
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
    TextTable table(columns);
    for (const auto& row : rows)
    {
        std::vector<std::string> cells;
        for (const auto& col : columns)
            cells.push_back(colText(row, col));
        table.addRow(std::move(cells));
    }
    table.print(std::cout);
}

void printSuccess(const std::string& message)
{
    std::cout << "  [OK] " << message << '\n';
}

void printError(const std::string& message)
{
    std::cout << "  [!] " << message << '\n';
}

void pause()
{
    readLine("\nPress Enter to continue...");
}

} // namespace uarms::io
