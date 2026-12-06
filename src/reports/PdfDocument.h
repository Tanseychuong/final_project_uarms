#pragma once
/**
 * @file PdfDocument.h
 * @brief A very small PDF writer (no external library needed).
 *
 * Supports exactly what UARMS reports need: A4 pages, text in Helvetica and
 * Helvetica-Bold (built into every PDF viewer, so no fonts are embedded),
 * lines and grey boxes. Coordinates are in points (1/72 inch) measured from
 * the bottom-left corner of the page, as in the PDF specification.
 *
 * @code
 *   PdfDocument pdf("Transcript");
 *   pdf.newPage();
 *   pdf.text(50, 800, "Hello", 12, true);
 *   pdf.save("exports/hello.pdf");
 * @endcode
 */
#include <string>
#include <utility>
#include <vector>

namespace uarms
{

class PdfDocument
{
  public:
    static constexpr double kPageWidth = 595.28;  ///< A4 width in points
    static constexpr double kPageHeight = 841.89; ///< A4 height in points

    explicit PdfDocument(std::string title) : title_(std::move(title)) {}

    /// Starts a new page; later drawing goes onto it.
    void newPage();
    int pageCount() const { return static_cast<int>(pages_.size()); }
    /// Makes an existing page (0-based) the drawing target again, e.g. to add footers.
    void selectPage(int index);

    void text(double x, double y, const std::string& s, double size, bool bold = false);
    void textRight(double rightX, double y, const std::string& s, double size, bool bold = false);
    void textCenter(double centerX, double y, const std::string& s, double size, bool bold = false);
    void line(double x1, double y1, double x2, double y2, double width = 0.5);
    /// Filled rectangle; gray 0 = black, 1 = white.
    void fillRect(double x, double y, double w, double h, double gray);

    /// Width of s in points when drawn at the given size.
    static double textWidth(const std::string& s, double size, bool bold = false);
    /// Shortens s with "..." so it fits in maxWidth.
    static std::string fit(const std::string& s, double maxWidth, double size, bool bold = false);

    /// Writes the finished document. @throws std::runtime_error if the file cannot be written.
    void save(const std::string& path) const;

  private:
    /// UTF-8 -> WinAnsi (Windows-1252), the encoding of the standard fonts.
    static std::string toWinAnsi(const std::string& utf8);
    static std::string escape(const std::string& winAnsi);
    std::string& current();

    std::string title_;
    std::vector<std::string> pages_; ///< one content stream per page
    int current_ = -1;
};

} // namespace uarms
