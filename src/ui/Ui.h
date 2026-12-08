#pragma once
// =============================================================================
// Shared pieces of the Windows Forms user interface:
//   Ui           - message boxes, colours and small helpers
//   FieldDialog  - a data-entry dialog built from a list of fields
//   GridPage     - a page with a title, a toolbar of actions and a table
//   ReportViewer - shows any ReportGenerator, with Print and Export
// The forms are written in code (no designer files) so every line can be read
// and explained.
// =============================================================================

namespace UARMS
{
ref class ReportGenerator;

public ref class Ui abstract sealed
{
  public:
    // Colours of the visual design. Theme::apply sets them from the chosen colour scheme
    // (default: indigo and gold); pages read them when they are built.
    static System::Drawing::Color Navy = System::Drawing::Color::FromArgb(41, 48, 145);   ///< indigo: sidebar, main buttons
    static System::Drawing::Color Ink = System::Drawing::Color::FromArgb(25, 32, 84);     ///< headings and strong text
    static System::Drawing::Color Gold = System::Drawing::Color::FromArgb(242, 180, 60);  ///< accent
    static System::Drawing::Color Light = System::Drawing::Color::FromArgb(245, 246, 250); ///< page background
    static System::Drawing::Color Border = System::Drawing::Color::FromArgb(228, 231, 240);
    static System::Drawing::Color Muted = System::Drawing::Color::FromArgb(125, 131, 155); ///< secondary text
    static System::Drawing::Color Tint = System::Drawing::Color::FromArgb(234, 236, 252);  ///< selection, avatars
    static System::Drawing::Color Maroon = System::Drawing::Color::FromArgb(196, 48, 48);  ///< errors
    static System::Drawing::Color OnNavy = System::Drawing::Color::White; ///< text drawn on the main colour

    // ---------------------------------------------------------------- look of the app
    // Change a number here to restyle every window (rebuild and run). Colours are above;
    // the user can also change colours at run time (user menu -> Appearance).
    static System::String^ FontName = "Segoe UI"; ///< every text in the app
    static float TextSize = 9.75f;    ///< table cells
    static float TitleSize = 20.0f;   ///< page titles ("Students", "My transcript", ...)
    static int SidebarWidth = 250;    ///< the coloured menu on the left
    static int MenuItemHeight = 40;   ///< one entry in that menu
    static int TopBarHeight = 74;     ///< the white bar with the search box and your name
    static int RowHeight = 42;        ///< one row in a table
    static int HeaderHeight = 46;     ///< the column titles of a table
    static int CardRadius = 12;       ///< how round the corners of the white cards are (0 = square)
    static int CardPadding = 16;      ///< space inside a card
    static int ButtonHeight = 38;     ///< main (filled) buttons
    static int ButtonMinWidth = 120;
    static int SmallButtonHeight = 34; ///< secondary (outlined) buttons
    static int SmallButtonMinWidth = 90;
    static int StatusBoxWidth = 96;   ///< the outlined box around Status and Grade values
    static int StatusBoxHeight = 24;

    /// Fonts in FontName: regular, bold, and semibold (bold when the font has no semibold).
    static System::Drawing::Font^ font(float size) { return gcnew System::Drawing::Font(FontName, size); }
    static System::Drawing::Font^ bold(float size)
    {
        return gcnew System::Drawing::Font(FontName, size, System::Drawing::FontStyle::Bold);
    }
    static System::Drawing::Font^ semibold(float size)
    {
        auto f = gcnew System::Drawing::Font(FontName + " Semibold", size);
        return f->Name == FontName + " Semibold" ? f : bold(size);
    }

    /// Blends a towards b: t = 0 gives a, t = 1 gives b.
    static System::Drawing::Color mix(System::Drawing::Color a, System::Drawing::Color b, float t)
    {
        return System::Drawing::Color::FromArgb((int)(a.R + (b.R - a.R) * t), (int)(a.G + (b.G - a.G) * t),
                                                (int)(a.B + (b.B - a.B) * t));
    }

    /// Shows an exception the right way: rule broken / not allowed = warning, other = error.
    static void error(System::Exception^ e);
    static void info(System::String^ message);
    static bool confirm(System::String^ question);
    /// Asks for one line of text; returns nullptr when cancelled.
    static System::String^ prompt(System::String^ title, System::String^ label, System::String^ initial);

    static System::String^ date(System::Nullable<System::DateTime> d);
    static System::String^ dateTime(System::Nullable<System::DateTime> d);
    /// Writes one audit_log row as the current user (UC26).
    static void audit(System::String^ action, System::String^ table, int id, System::String^ oldValue,
                      System::String^ newValue);
    /// Opens a report in the viewer (the report must already be generated).
    static void showReport(ReportGenerator^ report);
};

/// A dialog made of labelled fields, optionally on tabs. Read the values back by key.
/// The caller shows it in a loop: while (dlg->ShowDialog() == OK) { try { save; break; } catch ... }
public ref class FieldDialog : public System::Windows::Forms::Form
{
  public:
    FieldDialog(System::String^ title);

    /// Starts a new tab; fields added afterwards go on it.
    void addTab(System::String^ title);
    void addNote(System::String^ text);
    System::Windows::Forms::TextBox^ addText(System::String^ key, System::String^ label, System::String^ value);
    System::Windows::Forms::TextBox^ addMultiline(System::String^ key, System::String^ label, System::String^ value);
    System::Windows::Forms::TextBox^ addPassword(System::String^ key, System::String^ label);
    /// Fixed list of strings (e.g. enum text).
    System::Windows::Forms::ComboBox^ addChoice(System::String^ key, System::String^ label,
                                                 array<System::String^>^ items, System::String^ selected);
    /// List of objects shown by ToString(); selected is matched by ToString(). allowNone adds "(none)".
    System::Windows::Forms::ComboBox^ addLookup(System::String^ key, System::String^ label,
                                                 System::Collections::IEnumerable^ items, System::Object^ selected,
                                                 bool allowNone);
    /// optional = the date has a tick box and may be left empty.
    System::Windows::Forms::DateTimePicker^ addDate(System::String^ key, System::String^ label,
                                                     System::Nullable<System::DateTime> value, bool optional);
    System::Windows::Forms::NumericUpDown^ addNumber(System::String^ key, System::String^ label, System::Decimal value,
                                                      System::Decimal min, System::Decimal max, int decimals);
    System::Windows::Forms::CheckBox^ addCheck(System::String^ key, System::String^ label, bool value);
    /// A list with tick boxes (e.g. prerequisites); items whose ToString() is in ticked start ticked.
    System::Windows::Forms::CheckedListBox^ addCheckList(System::String^ key, System::String^ label,
                                                          System::Collections::IEnumerable^ items,
                                                          System::Collections::Generic::List<System::String^>^ ticked);

    System::String^ text(System::String^ key);      ///< trimmed; nullptr when empty
    System::String^ choice(System::String^ key);    ///< selected text; nullptr when empty
    System::Object^ lookup(System::String^ key);    ///< selected object; nullptr for "(none)"
    System::Nullable<System::DateTime> date(System::String^ key);
    System::Decimal number(System::String^ key);
    bool isChecked(System::String^ key);
    System::Collections::Generic::List<System::Object^>^ ticked(System::String^ key);

    bool showOk() { return ShowDialog() == System::Windows::Forms::DialogResult::OK; }

    /// Turns the dialog into a borderless panel for a page: the OK button becomes okText and runs onOk,
    /// the Cancel button becomes cancelText and runs onCancel. Add it to the page, then call Show().
    void embed(System::String^ okText, System::EventHandler^ onOk, System::String^ cancelText,
               System::EventHandler^ onCancel);

  private:
    void addRow(System::String^ label, System::Windows::Forms::Control^ control, int height);
    System::Windows::Forms::Control^ field(System::String^ key);

    System::Windows::Forms::TabControl^ tabs;
    System::Windows::Forms::TableLayoutPanel^ current;
    System::Windows::Forms::Panel^ body;
    System::Windows::Forms::Button^ ok;
    System::Windows::Forms::Button^ cancel;
    System::Collections::Generic::Dictionary<System::String^, System::Windows::Forms::Control^>^ fields;
};

/// A page shown in the main window: title, toolbar of actions, optional filters and a table.
/// Subclasses override reload() to fill the table, and add actions bound to their own methods.
public ref class GridPage : public System::Windows::Forms::UserControl
{
  public:
    GridPage(System::String^ title);
    /// Fills the table again from the database.
    virtual void reload() {}
    /// Reloads and shows any error instead of throwing.
    void safeReload();
    /// The grey line under the title (set by the main window for each menu entry).
    void setSubtitle(System::String^ text) { subtitle->Text = text; }

  protected:
    /// Adds a toolbar button that runs action; errors are shown and the table is reloaded afterwards.
    System::Windows::Forms::Button^ addAction(System::String^ text, System::Action^ action);
    /// Like addAction, but shown as the page's main (indigo) button at the top right.
    System::Windows::Forms::Button^ addPrimaryAction(System::String^ text, System::Action^ action);
    /// Adds a labelled drop-down to the toolbar; changing it reloads the table.
    System::Windows::Forms::ComboBox^ addFilter(System::String^ label, System::Collections::IEnumerable^ items,
                                                 int width);
    /// Adds a search box to the toolbar; Enter reloads the table.
    System::Windows::Forms::TextBox^ addSearch(System::String^ hint);
    /// The action run by double-clicking a row.
    void setDefaultAction(System::Action^ action) { defaultAction = action; }

    /// Building the table: beginRows(columns...), addRow(item, cells...) per row, endRows().
    void beginRows(... array<System::String^>^ columns);
    void addRow(System::Object^ item, ... array<System::Object^>^ cells);
    void endRows();

    /// The object behind the selected row, or nullptr.
    System::Object^ selected();
    /// Like selected(), but throws "Select a ... first." when nothing is selected.
    System::Object^ requireSelected(System::String^ what);
    void setStatus(System::String^ text) { status->Text = text; }
    void addBottom(System::Windows::Forms::Control^ c);

    System::Windows::Forms::DataGridView^ grid;
    System::Windows::Forms::FlowLayoutPanel^ toolbar;

  private:
    void onActionClick(System::Object^ sender, System::EventArgs^ e);
    void onFilterChanged(System::Object^ sender, System::EventArgs^ e);
    void onSearchKey(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e);
    void onRowDoubleClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e);
    void onToolbarResize(System::Object^ sender, System::EventArgs^ e);
    void onCellPainting(System::Object^ sender, System::Windows::Forms::DataGridViewCellPaintingEventArgs^ e);
    System::Windows::Forms::Label^ subtitle;
    System::Windows::Forms::FlowLayoutPanel^ primaryBar;
    System::Windows::Forms::Panel^ toolbarCard;
    System::Windows::Forms::Panel^ gridCard;
    void run(System::Action^ action);

    System::Windows::Forms::Label^ status;
    System::Data::DataTable^ table;
    System::Action^ defaultAction;
    bool loading;
};

/// Shows a generated report as text, with Print (preview) and Export buttons.
public ref class ReportViewer : public System::Windows::Forms::Form
{
  public:
    ReportViewer(ReportGenerator^ report);

  private:
    void onPrint(System::Object^ sender, System::EventArgs^ e);
    void onExport(System::Object^ sender, System::EventArgs^ e);
    ReportGenerator^ report;
};
} // namespace UARMS
