#include "core/TextTable.h"

#include <algorithm>
#include <iomanip>
#include <ostream>
#include <sstream>

namespace uarms
{

void TextTable::addRow(std::vector<std::string> cells)
{
    if (cells.empty())
        cells.emplace_back(); // keep "empty vector" reserved for separators
    rows_.push_back(std::move(cells));
}

void TextTable::addSeparator()
{
    rows_.emplace_back();
}

void TextTable::print(std::ostream& out) const
{
    if (rows_.empty())
    {
        out << "  (no records)\n";
        return;
    }

    std::size_t cols = headers_.size();
    for (const auto& r : rows_)
        cols = std::max(cols, r.size());

    std::vector<std::size_t> widths(cols, 0);
    for (std::size_t i = 0; i < headers_.size(); ++i)
        widths[i] = headers_[i].size();
    for (const auto& r : rows_)
        for (std::size_t i = 0; i < r.size(); ++i)
            widths[i] = std::max(widths[i], r[i].size());

    auto printCells = [&](const std::vector<std::string>& cells) {
        for (std::size_t i = 0; i < cols; ++i)
        {
            const std::string& cell = i < cells.size() ? cells[i] : std::string();
            out << std::left << std::setw(static_cast<int>(widths[i] + 2)) << cell;
        }
        out << '\n';
    };
    auto printRule = [&] {
        for (auto w : widths)
            out << std::string(w, '-') << "  ";
        out << '\n';
    };

    if (!headers_.empty())
    {
        printCells(headers_);
        printRule();
    }
    for (const auto& r : rows_)
    {
        if (r.empty())
            printRule();
        else
            printCells(r);
    }
}

std::string TextTable::csvCell(const std::string& cell)
{
    if (cell.find_first_of(",\"\n\r") == std::string::npos)
        return cell;
    std::string quoted = "\"";
    for (char c : cell)
    {
        if (c == '"')
            quoted += '"';
        quoted += c;
    }
    return quoted + '"';
}

void TextTable::writeCsv(std::ostream& out) const
{
    auto writeLine = [&](const std::vector<std::string>& cells) {
        for (std::size_t i = 0; i < cells.size(); ++i)
            out << (i ? "," : "") << csvCell(cells[i]);
        out << '\n';
    };
    if (!headers_.empty())
        writeLine(headers_);
    for (const auto& r : rows_)
        if (!r.empty())
            writeLine(r);
}

std::string TextTable::fixed(double value, int decimals)
{
    std::ostringstream s;
    s << std::fixed << std::setprecision(decimals) << value;
    return s.str();
}

} // namespace uarms
