#include "ui/ConsoleIO.h"

#include "core/TextTable.h"

#include <cctype>
#include <cstdlib>
#include <filesystem>
#include <iostream>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <shellapi.h>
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

/// Splits "Code (e.g. CS313): " into label "Code: " and hint "e.g. CS313".
/// Prompts without a trailing "(...)" before the colon are returned unchanged.
void splitHint(const std::string& prompt, std::string& label, std::string& hint)
{
    label = prompt;
    hint.clear();
    const auto colon = prompt.rfind(':');
    if (colon == std::string::npos || prompt.find_first_not_of(' ', colon + 1) != std::string::npos)
        return;
    const auto close = prompt.find_last_not_of(' ', colon == 0 ? 0 : colon - 1);
    if (close == std::string::npos || prompt[close] != ')')
        return;
    int depth = 0;
    for (auto i = close + 1; i-- > 0;)
    {
        if (prompt[i] == ')')
            ++depth;
        else if (prompt[i] == '(' && --depth == 0)
        {
            hint = prompt.substr(i + 1, close - i - 1);
            std::string before = prompt.substr(0, i);
            before.erase(before.find_last_not_of(' ') + 1);
            label = before + prompt.substr(colon);
            return;
        }
    }
}

/// Fallback for piped input: "Email: " + "a@b.com" -> "Email [a@b.com]: ".
std::string withBrackets(const std::string& prompt, const std::string& shown)
{
    if (shown.empty())
        return prompt;
    std::string p = prompt;
    const auto colon = p.rfind(':');
    if (colon != std::string::npos)
        p.insert(colon, " [" + shown + "]");
    else
        p += " [" + shown + "] ";
    return p;
}

#ifdef _WIN32
/// Turns on ANSI colour/cursor codes in the Windows console (Windows 10+).
bool enableVirtualTerminal()
{
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (out == INVALID_HANDLE_VALUE || !GetConsoleMode(out, &mode))
        return false;
    if (mode & ENABLE_VIRTUAL_TERMINAL_PROCESSING)
        return true;
    return SetConsoleMode(out, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING) != 0;
}

/**
 * Reads one line from the console with a placeholder drawn in grey after the
 * cursor. The first typed character wipes the placeholder; deleting
 * everything brings it back. Esc clears what was typed.
 */
std::string editLine(const std::string& label, const std::string& placeholder)
{
    const auto showHint = [&] {
        if (!placeholder.empty())
            std::cout << "\x1b[90m" << placeholder << "\x1b[0m\x1b[" << placeholder.size() << 'D';
        std::cout.flush();
    };
    const auto hideHint = [] { std::cout << "\x1b[K"; };

    std::cout << label;
    std::string buf;
    showHint();
    while (true)
    {
        const int ch = _getch();
        if (ch == 0 || ch == 0xE0) // arrow / function keys come as two codes: ignore them
        {
            (void)_getch();
            continue;
        }
        if (ch == '\r' || ch == '\n')
        {
            if (buf.empty())
                hideHint();
            std::cout << '\n';
            return buf;
        }
        if (ch == 3 || ch == 26) // Ctrl+C / Ctrl+Z
        {
            std::cout << '\n';
            throw EndOfInput{};
        }
        if (ch == 27) // Esc: clear the typed text
        {
            if (!buf.empty())
            {
                std::cout << std::string(buf.size(), '\b') << "\x1b[K";
                buf.clear();
                showHint();
            }
            continue;
        }
        if (ch == '\b')
        {
            if (!buf.empty())
            {
                buf.pop_back();
                std::cout << "\b \b";
                if (buf.empty())
                    showHint();
                std::cout.flush();
            }
            continue;
        }
        if (ch < 32 || ch == 127)
            continue; // Tab and other control keys do nothing
        if (buf.empty())
            hideHint(); // first character replaces the placeholder
        buf.push_back(static_cast<char>(ch));
        std::cout << static_cast<char>(ch);
        std::cout.flush();
    }
}
#endif

/// Shows label + placeholder and reads one trimmed line, in either mode.
/// @param isDefault the placeholder is a value kept on Enter (shown in [brackets] when piped).
std::string ask(const std::string& prompt, const std::string& placeholder, bool isDefault = false)
{
    std::string label, hint;
    splitHint(prompt, label, hint);
    const std::string shown = placeholder.empty() ? hint : placeholder;
#ifdef _WIN32
    if (isInteractive())
        return trim(editLine(label, shown));
#endif
    // Piped input: keep the prompt as written and show a default value in brackets.
    std::cout << (isDefault ? withBrackets(label, placeholder) : prompt);
    std::string line;
    if (!std::getline(std::cin, line))
        throw EndOfInput{};
    return trim(line);
}
} // namespace

bool isInteractive()
{
#ifdef _WIN32
    static const bool interactive = _isatty(_fileno(stdin)) && _isatty(_fileno(stdout)) && enableVirtualTerminal();
    return interactive;
#else
    return false;
#endif
}

std::string readLine(const std::string& prompt, const std::string& placeholder)
{
    return ask(prompt, placeholder);
}

std::string readRequired(const std::string& prompt, const std::string& placeholder)
{
    while (true)
    {
        std::string v = ask(prompt, placeholder);
        if (!v.empty())
            return v;
        std::cout << "  This field is required.\n";
    }
}

std::string readWithDefault(const std::string& prompt, const std::string& current, const std::string& hint)
{
    if (current.empty())
        return ask(prompt, hint);
    const std::string v = ask(prompt, current, true);
    return v.empty() ? current : v;
}

int readInt(const std::string& prompt, int min, int max)
{
    while (true)
    {
        int value = 0;
        if (parseInt(ask(prompt, ""), value) && value >= min && value <= max)
            return value;
        std::cout << "  Please enter a number between " << min << " and " << max << ".\n";
    }
}

int readIntWithDefault(const std::string& prompt, int min, int max, int current)
{
    while (true)
    {
        const std::string line = ask(prompt, std::to_string(current), true);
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
        const std::string line = ask(prompt, "");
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
        if (parseDouble(ask(prompt, ""), value) && value >= min && value <= max)
            return value;
        std::cout << "  Please enter a number between " << min << " and " << max << ".\n";
    }
}

double readDoubleWithDefault(const std::string& prompt, double min, double max, double current)
{
    while (true)
    {
        const std::string line = ask(prompt, TextTable::fixed(current), true);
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
        const std::string line = ask(prompt, "");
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
    std::string label, hint;
    splitHint(prompt, label, hint);
    if (hint.empty())
        hint = "YYYY-MM-DD";
    while (true)
    {
        // The current date (edit forms) is the placeholder; otherwise the format is.
        const std::string line = optional && !current.empty() ? ask(label, current, true) : ask(prompt, hint);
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
    const std::string hint = "1-" + std::to_string(options.size());
    while (true)
    {
        const std::string line = current.empty() ? ask(prompt, hint) : ask(prompt, current, true);
        if (line.empty() && !current.empty())
            return current;
        int n = 0;
        if (parseInt(line, n) && n >= 1 && n <= static_cast<int>(options.size()))
            return options[static_cast<std::size_t>(n - 1)];
        // Typing the option itself (e.g. "Female") also works.
        for (const auto& o : options)
        {
            if (o.size() != line.size())
                continue;
            bool same = true;
            for (std::size_t i = 0; i < o.size() && same; ++i)
                same = std::tolower(static_cast<unsigned char>(o[i])) ==
                       std::tolower(static_cast<unsigned char>(line[i]));
            if (same)
                return o;
        }
        std::cout << "  Pick a number from 1 to " << options.size() << ".\n";
    }
}

bool confirm(const std::string& question)
{
    while (true)
    {
        std::string a = ask(question + " (y/n): ", "");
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
        return ask(prompt, "");
    std::cout << prompt;
    std::cout.flush();
    std::string pw;
    for (int ch = _getch(); ch != '\r' && ch != '\n'; ch = _getch())
    {
        if (ch == 3 || ch == 26) // Ctrl+C / Ctrl+Z
            throw EndOfInput{};
        if (ch == 0 || ch == 0xE0)
        {
            (void)_getch();
            continue;
        }
        if (ch == '\b')
        {
            if (!pw.empty())
            {
                pw.pop_back();
                std::cout << "\b \b";
                std::cout.flush();
            }
        }
        else if (ch >= 32 && ch < 127)
        {
            pw.push_back(static_cast<char>(ch));
            std::cout << '*';
            std::cout.flush();
        }
    }
    std::cout << '\n';
    return pw;
#else
    return ask(prompt, "");
#endif
}

bool openWithDefaultApp(const std::string& path)
{
#ifdef _WIN32
    const std::string full = std::filesystem::absolute(path).string();
    const auto result = reinterpret_cast<INT_PTR>(
        ShellExecuteA(nullptr, "open", full.c_str(), nullptr, nullptr, SW_SHOWNORMAL));
    return result > 32;
#else
    return std::system(("xdg-open '" + path + "' >/dev/null 2>&1 &").c_str()) == 0;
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
