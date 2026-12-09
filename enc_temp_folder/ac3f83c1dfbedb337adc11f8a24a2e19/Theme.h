#pragma once
// =============================================================================
// Theme: the app's colour scheme, which the user can change (user menu ->
// Appearance...). A scheme is two colours, the main colour (sidebar, buttons,
// links) and the accent (logo, highlights); every other colour is worked
// out from them. The choice is saved per Windows user in
// %APPDATA%\UARMS\appearance.ini, so it is a setting of this computer and not
// part of the database.
// =============================================================================

namespace UARMS
{
public ref class Theme abstract sealed
{
  public:
    /// Names of the ready-made schemes; the first is the default.
    static array<System::String^>^ presetNames();
    /// The two colours of a ready-made scheme (false if the name is unknown).
    static bool preset(System::String^ name, System::Drawing::Color% main, System::Drawing::Color% accent);
    /// Sets every Ui colour from the main and accent colours.
    static void apply(System::Drawing::Color main, System::Drawing::Color accent);
    /// Reads the saved scheme and applies it (the default when nothing is saved or the file is unreadable).
    static void load();
    static void save(System::String^ name, System::Drawing::Color main, System::Drawing::Color accent);
    static System::String^ settingsFile();
    /// Name of the scheme in use ("Custom" when the colours were picked by hand).
    static property System::String^ CurrentName { System::String^ get() { return currentName; } }

  private:
    static System::String^ currentName = "Indigo and gold";
};

/// The Appearance dialog: pick a ready-made scheme or your own two colours.
public ref class AppearanceDialog : public System::Windows::Forms::Form
{
  public:
    AppearanceDialog();
    property System::String^ SchemeName { System::String^ get() { return schemeName; } }
    property System::Drawing::Color MainColour { System::Drawing::Color get() { return main; } }
    property System::Drawing::Color AccentColour { System::Drawing::Color get() { return accent; } }

  private:
    void onPresetClick(System::Object^ sender, System::EventArgs^ e);
    void onPickMain(System::Object^ sender, System::EventArgs^ e);
    void onPickAccent(System::Object^ sender, System::EventArgs^ e);
    void onTilePaint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e);
    void onPreviewPaint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e);
    void refresh();

    System::String^ schemeName;
    System::Drawing::Color main;
    System::Drawing::Color accent;
    System::Windows::Forms::FlowLayoutPanel^ tiles;
    System::Windows::Forms::Panel^ preview;
};
} // namespace UARMS
