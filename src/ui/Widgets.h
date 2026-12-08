#pragma once
// =============================================================================
// Small drawing helpers and controls for the visual style (based on the
// EduTrack dashboard design): rounded white cards, status pills, a bar chart,
// initials avatars and Segoe icon glyphs. Everything is drawn with GDI+ so no
// extra chart or UI library is needed.
// =============================================================================

namespace UARMS
{
/// A white panel with rounded corners and a thin border (a "card" in the design).
public ref class Card : public System::Windows::Forms::Panel
{
  public:
    Card();

  protected:
    virtual void OnPaint(System::Windows::Forms::PaintEventArgs^ e) override;
    virtual void OnResize(System::EventArgs^ e) override;
};

/// A vertical bar chart: one bar per label, value printed above each bar.
public ref class BarChart : public System::Windows::Forms::Control
{
  public:
    BarChart();
    /// valueFormat is a .NET number format, e.g. "0", "0.00" or "#,0".
    void setData(array<System::String^>^ labels, array<double>^ values, System::String^ valueFormat);

  protected:
    virtual void OnPaint(System::Windows::Forms::PaintEventArgs^ e) override;

  private:
    array<System::String^>^ labels;
    array<double>^ values;
    System::String^ format;
};

/// A circle with a person's initials (stands in for a profile photo).
public ref class Avatar : public System::Windows::Forms::Control
{
  public:
    Avatar(System::String^ name, int size);
    /// "Mrs Ama Boateng" -> "AB" (titles such as Mr, Dr and Prof are skipped).
    static System::String^ initials(System::String^ name);

  protected:
    virtual void OnPaint(System::Windows::Forms::PaintEventArgs^ e) override;

  private:
    System::String^ letters;
};

public ref class Widgets abstract sealed
{
  public:
    /// A rectangle with rounded corners, for filling, outlining or clipping.
    static System::Drawing::Drawing2D::GraphicsPath^ rounded(System::Drawing::RectangleF r, float radius);
    /// Colours of the pill for a status or grade text; false when the text gets no pill.
    static bool pillColours(System::String^ text, System::Drawing::Color% back, System::Drawing::Color% fore);
    /// Draws text as a rounded pill, vertically centred in cell.
    static void drawPill(System::Drawing::Graphics^ g, System::Drawing::Rectangle cell, System::String^ text,
                         System::Drawing::Font^ font);
    /// Icon glyph for a menu entry (font "Segoe MDL2 Assets", part of Windows 10 and 11).
    static System::String^ iconFor(System::String^ page);
    static System::Drawing::Font^ iconFont(float size);
    /// Flat indigo button (main action) and white outlined button (other actions).
    static void stylePrimary(System::Windows::Forms::Button^ b);
    static void styleSecondary(System::Windows::Forms::Button^ b);
    /// A borderless text box inside a rounded, outlined panel (the design's input fields).
    static System::Windows::Forms::Panel^ inputFrame(System::Windows::Forms::TextBox^ box, int width);
    /// Grey hint text shown in an empty text box.
    static void setPlaceholder(System::Windows::Forms::TextBox^ box, System::String^ hint);
    /// "5 minutes ago", "2 days ago", ...
    static System::String^ timeAgo(System::DateTime when);
};
} // namespace UARMS
