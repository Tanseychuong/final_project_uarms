#pragma once
// =============================================================================
// A very small PDF writer (no external library): A4 pages, Helvetica and
// Helvetica-Bold (built into every PDF viewer), lines and grey boxes.
// Coordinates are points (1/72 inch) from the bottom-left of the page.
// =============================================================================

namespace UARMS
{
public ref class PdfDocument
{
  public:
    literal double PageWidth = 595.28;  ///< A4 width in points
    literal double PageHeight = 841.89; ///< A4 height in points

    PdfDocument(System::String^ title);

    /// Starts a new page; later drawing goes onto it.
    void newPage();
    int pageCount() { return pages->Count; }
    /// Makes an existing page (0-based) the drawing target again, e.g. to add footers.
    void selectPage(int index);

    void text(double x, double y, System::String^ s, double size, bool bold);
    void textRight(double rightX, double y, System::String^ s, double size, bool bold);
    void textCenter(double centerX, double y, System::String^ s, double size, bool bold);
    void line(double x1, double y1, double x2, double y2, double width);
    /// Filled rectangle; gray 0 = black, 1 = white.
    void fillRect(double x, double y, double w, double h, double gray);

    /// Width of s in points at the given size.
    static double textWidth(System::String^ s, double size, bool bold);
    /// Shortens s with "..." so it fits in maxWidth.
    static System::String^ fit(System::String^ s, double maxWidth, double size, bool bold);

    void save(System::String^ path);

  private:
    System::Text::StringBuilder^ current();
    static System::String^ num(double v);
    static System::String^ escape(System::String^ s);

    System::String^ title;
    System::Collections::Generic::List<System::Text::StringBuilder^>^ pages;
    int currentPage;
};
} // namespace UARMS
