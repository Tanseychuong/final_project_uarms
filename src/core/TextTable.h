#pragma once
/**
 * @file TextTable.h
 * @brief A simple grid of text that can print itself aligned or as CSV.
 *
 * Used by the console screens and by the reports, so a report looks the same
 * on screen and in its exported .txt file.
 */
#include <iosfwd>
#include <string>
#include <utility>
#include <vector>

namespace uarms
{

class TextTable
{
  public:
    TextTable() = default;
    explicit TextTable(std::vector<std::string> headers) : headers_(std::move(headers)) {}

    void setHeaders(std::vector<std::string> headers) { headers_ = std::move(headers); }
    /// Adds one row; short rows are padded with empty cells.
    void addRow(std::vector<std::string> cells);
    /// Adds a horizontal rule (printed as dashes, skipped in CSV).
    void addSeparator();

    bool empty() const { return rows_.empty(); }
    std::size_t rowCount() const { return rows_.size(); }

    /// Column-aligned text with a dashed line under the headers.
    void print(std::ostream& out) const;
    /// RFC 4180 CSV: cells containing commas, quotes or newlines are quoted.
    void writeCsv(std::ostream& out) const;

    /// Formats a number with a fixed number of decimals (e.g. 3.5 -> "3.50").
    static std::string fixed(double value, int decimals = 2);

  private:
    static std::string csvCell(const std::string& cell);

    std::vector<std::string> headers_;
    std::vector<std::vector<std::string>> rows_; ///< an empty vector marks a separator
};

} // namespace uarms
