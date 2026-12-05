#pragma once
/**
 * @file Report.h
 * @brief Abstract base class for every printable/exportable report.
 *
 * Polymorphism + Template Method: callers use a Report& and call generate(),
 * print() or exportTo() without knowing which report it is. generate() runs the
 * shared steps and calls the subclass's build() to fill in the content.
 *
 * Layout of every report:
 *     title
 *     header lines   (e.g. student name, programme)
 *     table          (TextTable)
 *     footer lines   (e.g. CGPA, totals)
 */
#include "core/TextTable.h"
#include "db/Database.h"

#include <iosfwd>
#include <string>
#include <vector>

namespace uarms
{

class Report
{
  public:
    enum class Format
    {
        Text, ///< aligned plain text (.txt), same as the screen
        Csv   ///< comma-separated values (.csv) for Excel
    };

    explicit Report(Database& db) : db_(db) {}
    virtual ~Report() = default;
    Report(const Report&) = delete;
    Report& operator=(const Report&) = delete;

    /// Report title, e.g. "Academic Transcript".
    virtual std::string title() const = 0;

    /// Runs the queries and fills the table. Call before print/export.
    void generate();

    /// Writes the whole report as aligned text.
    void print(std::ostream& out) const;

    /// Saves the report under folder (created if missing). @return the file path written.
    std::string exportTo(const std::string& folder, Format format) const;

    bool isEmpty() const { return table_.empty(); }

  protected:
    /// Subclasses fill headerLines_, table_ and footerLines_ here.
    virtual void build() = 0;
    /// File name without extension, e.g. "transcript_2023-0001".
    virtual std::string fileStem() const = 0;

    Database& db_;
    std::vector<std::string> headerLines_;
    TextTable table_;
    std::vector<std::string> footerLines_;

  private:
    std::string generatedAt_;
};

} // namespace uarms
