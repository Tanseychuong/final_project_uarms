#include "reports/Report.h"

#include <ctime>
#include <filesystem>
#include <fstream>
#include <ostream>
#include <stdexcept>

namespace uarms
{

void Report::generate()
{
    headerLines_.clear();
    footerLines_.clear();
    table_ = TextTable();

    char buf[32];
    const std::time_t now = std::time(nullptr);
    std::strftime(buf, sizeof buf, "%Y-%m-%d %H:%M", std::localtime(&now));
    generatedAt_ = buf;

    build(); // the subclass-specific part
}

void Report::print(std::ostream& out) const
{
    const std::string rule(72, '=');
    out << rule << '\n'
        << "  ASHESI UNIVERSITY - " << title() << '\n'
        << "  Generated " << generatedAt_ << " by UARMS\n"
        << rule << '\n';
    for (const auto& line : headerLines_)
        out << "  " << line << '\n';
    if (!headerLines_.empty())
        out << '\n';
    table_.print(out);
    if (!footerLines_.empty())
        out << '\n';
    for (const auto& line : footerLines_)
        out << "  " << line << '\n';
    out << rule << '\n';
}

std::string Report::exportTo(const std::string& folder, Format format) const
{
    namespace fs = std::filesystem;
    fs::create_directories(folder);

    std::string stem = fileStem();
    for (auto& c : stem) // keep file names portable
        if (c == '/' || c == '\\' || c == ':' || c == ' ')
            c = '_';
    const fs::path path = fs::path(folder) / (stem + (format == Format::Csv ? ".csv" : ".txt"));

    std::ofstream out(path);
    if (!out)
        throw std::runtime_error("Cannot write " + path.string());

    if (format == Format::Csv)
    {
        // Header/footer lines become comment-like rows so the CSV still opens cleanly in Excel.
        out << title() << '\n';
        for (const auto& line : headerLines_)
            out << '"' << line << "\"\n";
        table_.writeCsv(out);
        for (const auto& line : footerLines_)
            out << '"' << line << "\"\n";
    }
    else
    {
        print(out);
    }
    return path.string();
}

} // namespace uarms
