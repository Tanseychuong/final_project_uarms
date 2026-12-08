#include "ui/Ui.h"
#include "ui/Widgets.h"
#include "core/Exceptions.h"
#include "data/Repositories.h"
#include "reports/Reports.h"

using namespace System;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace System::Collections;
using namespace System::Collections::Generic;

namespace UARMS
{
// =============================================================================
// Ui
// =============================================================================
void Ui::error(Exception^ e)
{
    if (dynamic_cast<ValidationException^>(e) != nullptr)
        MessageBox::Show(e->Message, "Cannot do that", MessageBoxButtons::OK, MessageBoxIcon::Warning);
    else if (dynamic_cast<AccessDeniedException^>(e) != nullptr)
        MessageBox::Show(e->Message, "Not allowed", MessageBoxButtons::OK, MessageBoxIcon::Stop);
    else if (dynamic_cast<DatabaseException^>(e) != nullptr)
        MessageBox::Show(e->Message, "Database error", MessageBoxButtons::OK, MessageBoxIcon::Error);
    else
        MessageBox::Show(e->GetType()->Name + ": " + e->Message, "Unexpected error", MessageBoxButtons::OK,
                         MessageBoxIcon::Error);
}

void Ui::info(String^ message)
{
    MessageBox::Show(message, "UARMS", MessageBoxButtons::OK, MessageBoxIcon::Information);
}

bool Ui::confirm(String^ question)
{
    return MessageBox::Show(question, "Please confirm", MessageBoxButtons::YesNo, MessageBoxIcon::Question) ==
           DialogResult::Yes;
}

String^ Ui::prompt(String^ title, String^ label, String^ initial)
{
    auto dlg = gcnew FieldDialog(title);
    dlg->addText("value", label, initial);
    return dlg->showOk() ? dlg->text("value") : nullptr;
}

String^ Ui::date(Nullable<DateTime> d)
{
    return d.HasValue ? d.Value.ToString("dd MMM yyyy") : "";
}

String^ Ui::dateTime(Nullable<DateTime> d)
{
    return d.HasValue ? d.Value.ToString("dd MMM yyyy HH:mm") : "";
}

void Ui::audit(String^ action, String^ table, int id, String^ oldValue, String^ newValue)
{
    (gcnew AuditRepository())->log(action, table, id, oldValue, newValue);
}

void Ui::showReport(ReportGenerator^ report)
{
    (gcnew ReportViewer(report))->ShowDialog();
}

// =============================================================================
// FieldDialog
// =============================================================================
FieldDialog::FieldDialog(String^ title)
{
    fields = gcnew Dictionary<String^, Control^>();
    Text = title;
    FormBorderStyle = Windows::Forms::FormBorderStyle::FixedDialog;
    StartPosition = FormStartPosition::CenterParent;
    MaximizeBox = false;
    MinimizeBox = false;
    ShowInTaskbar = false;
    Font = gcnew Drawing::Font("Segoe UI", 9.5f);
    AutoScaleMode = Windows::Forms::AutoScaleMode::Font;
    ClientSize = Drawing::Size(560, 200);
    BackColor = Color::White;

    auto buttons = gcnew FlowLayoutPanel();
    buttons->Dock = DockStyle::Bottom;
    buttons->FlowDirection = FlowDirection::RightToLeft;
    buttons->Height = 56;
    buttons->Padding = Windows::Forms::Padding(10);
    buttons->BackColor = Ui::Light;
    cancel = gcnew Button();
    cancel->Text = "Cancel";
    cancel->DialogResult = Windows::Forms::DialogResult::Cancel;
    cancel->Size = Drawing::Size(96, 30);
    Widgets::styleSecondary(cancel);
    cancel->AutoSize = false;
    cancel->Size = Drawing::Size(100, 36);
    ok = gcnew Button();
    ok->Text = "OK";
    ok->DialogResult = Windows::Forms::DialogResult::OK;
    Widgets::stylePrimary(ok);
    ok->AutoSize = false;
    ok->MinimumSize = Drawing::Size(0, 0);
    ok->Size = Drawing::Size(110, 36);
    buttons->Controls->Add(cancel);
    buttons->Controls->Add(ok);
    AcceptButton = ok;
    CancelButton = cancel;

    body = gcnew Panel();
    body->Dock = DockStyle::Fill;
    body->Padding = Windows::Forms::Padding(10);
    body->AutoScroll = true;
    Controls->Add(body);
    Controls->Add(buttons);
}

void FieldDialog::embed(String^ okText, EventHandler^ onOk, String^ cancelText, EventHandler^ onCancel)
{
    TopLevel = false;
    FormBorderStyle = Windows::Forms::FormBorderStyle::None;
    AcceptButton = nullptr;
    CancelButton = nullptr;
    ok->DialogResult = Windows::Forms::DialogResult::None;
    ok->Text = okText;
    ok->Width = 150;
    ok->BackColor = Ui::Navy;
    ok->ForeColor = Ui::OnNavy;
    ok->FlatStyle = FlatStyle::Flat;
    ok->Click += onOk;
    cancel->DialogResult = Windows::Forms::DialogResult::None;
    cancel->Text = cancelText;
    cancel->Click += onCancel;
}

void FieldDialog::addTab(String^ title)
{
    if (tabs == nullptr)
    {
        tabs = gcnew TabControl();
        tabs->Dock = DockStyle::Fill;
        body->Controls->Add(tabs);
        if (current != nullptr) // fields added before the first tab go on a "General" tab
        {
            body->Controls->Remove(current);
            auto general = gcnew TabPage("General");
            general->BackColor = Color::White;
            general->Padding = Windows::Forms::Padding(8);
            general->AutoScroll = true;
            general->Controls->Add(current);
            tabs->TabPages->Add(general);
        }
    }
    auto page = gcnew TabPage(title);
    page->BackColor = Color::White;
    page->Padding = Windows::Forms::Padding(8);
    page->AutoScroll = true;
    tabs->TabPages->Add(page);
    current = gcnew TableLayoutPanel();
    current->ColumnCount = 2;
    current->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Absolute, 170));
    current->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 100));
    current->Dock = DockStyle::Top;
    current->AutoSize = true;
    page->Controls->Add(current);
}

void FieldDialog::addRow(String^ label, Control^ control, int height)
{
    if (current == nullptr)
    {
        current = gcnew TableLayoutPanel();
        current->ColumnCount = 2;
        current->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Absolute, 170));
        current->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 100));
        current->Dock = DockStyle::Top;
        current->AutoSize = true;
        body->Controls->Add(current);
    }
    auto l = gcnew Label();
    l->Text = label;
    l->AutoSize = false;
    l->Dock = DockStyle::Fill;
    l->TextAlign = ContentAlignment::MiddleLeft;
    control->Dock = DockStyle::Fill;
    control->Margin = Windows::Forms::Padding(3, 4, 3, 4);
    int row = current->RowCount;
    current->RowCount = row + 1;
    current->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, (float)height));
    current->Controls->Add(l, 0, row);
    current->Controls->Add(control, 1, row);

    // Grow the dialog with its content (up to a sensible height; beyond that it scrolls).
    int wanted = current->PreferredSize.Height + 48 + 30 + (tabs != nullptr ? 40 : 0);
    if (wanted > ClientSize.Height)
        ClientSize = Drawing::Size(ClientSize.Width, Math::Min(wanted, 640));
}

void FieldDialog::addNote(String^ text)
{
    auto l = gcnew Label();
    l->Text = text;
    l->ForeColor = Color::DimGray;
    addRow("", l, 40);
}

TextBox^ FieldDialog::addText(String^ key, String^ label, String^ value)
{
    auto box = gcnew TextBox();
    box->Text = value == nullptr ? "" : value;
    fields[key] = box;
    addRow(label, box, 32);
    return box;
}

TextBox^ FieldDialog::addMultiline(String^ key, String^ label, String^ value)
{
    auto box = gcnew TextBox();
    box->Multiline = true;
    box->ScrollBars = ScrollBars::Vertical;
    box->Text = value == nullptr ? "" : value;
    fields[key] = box;
    addRow(label, box, 70);
    return box;
}

TextBox^ FieldDialog::addPassword(String^ key, String^ label)
{
    auto box = gcnew TextBox();
    box->UseSystemPasswordChar = true;
    fields[key] = box;
    addRow(label, box, 32);
    return box;
}

ComboBox^ FieldDialog::addChoice(String^ key, String^ label, array<String^>^ items, String^ selected)
{
    auto combo = gcnew ComboBox();
    combo->DropDownStyle = ComboBoxStyle::DropDownList;
    for each (String^ s in items)
        combo->Items->Add(s);
    int index = selected == nullptr ? -1 : Array::IndexOf(items, selected);
    combo->SelectedIndex = index >= 0 ? index : (items->Length > 0 ? 0 : -1);
    fields[key] = combo;
    addRow(label, combo, 32);
    return combo;
}

ComboBox^ FieldDialog::addLookup(String^ key, String^ label, System::Collections::IEnumerable^ items, Object^ selected, bool allowNone)
{
    auto combo = gcnew ComboBox();
    combo->DropDownStyle = ComboBoxStyle::DropDownList;
    if (allowNone)
        combo->Items->Add("(none)");
    String^ wanted = selected == nullptr ? nullptr : selected->ToString();
    for each (Object^ item in items)
    {
        int i = combo->Items->Add(item);
        if (wanted != nullptr && item->ToString() == wanted)
            combo->SelectedIndex = i;
    }
    if (combo->SelectedIndex < 0 && combo->Items->Count > 0 && (allowNone || selected == nullptr))
        combo->SelectedIndex = 0;
    fields[key] = combo;
    addRow(label, combo, 32);
    return combo;
}

DateTimePicker^ FieldDialog::addDate(String^ key, String^ label, Nullable<DateTime> value, bool optional)
{
    auto picker = gcnew DateTimePicker();
    picker->Format = DateTimePickerFormat::Custom;
    picker->CustomFormat = "dd MMM yyyy";
    picker->ShowCheckBox = optional;
    picker->Value = value.HasValue ? value.Value : DateTime::Today;
    if (optional)
        picker->Checked = value.HasValue;
    fields[key] = picker;
    addRow(label, picker, 32);
    return picker;
}

NumericUpDown^ FieldDialog::addNumber(String^ key, String^ label, Decimal value, Decimal min, Decimal max, int decimals)
{
    auto num = gcnew NumericUpDown();
    num->DecimalPlaces = decimals;
    num->Minimum = min;
    num->Maximum = max;
    num->Increment = decimals > 0 ? Decimal(0.5) : Decimal(1);
    num->ThousandsSeparator = max > Decimal(9999);
    num->Value = Math::Max(min, Math::Min(max, value));
    fields[key] = num;
    addRow(label, num, 32);
    return num;
}

CheckBox^ FieldDialog::addCheck(String^ key, String^ label, bool value)
{
    auto box = gcnew CheckBox();
    box->Text = "";
    box->Checked = value;
    fields[key] = box;
    addRow(label, box, 30);
    return box;
}

CheckedListBox^ FieldDialog::addCheckList(String^ key, String^ label, System::Collections::IEnumerable^ items, List<String^>^ tickedNames)
{
    auto list = gcnew CheckedListBox();
    list->CheckOnClick = true;
    for each (Object^ item in items)
    {
        int i = list->Items->Add(item);
        if (tickedNames != nullptr && tickedNames->Contains(item->ToString()))
            list->SetItemChecked(i, true);
    }
    fields[key] = list;
    addRow(label, list, 220);
    return list;
}

Control^ FieldDialog::field(String^ key)
{
    Control^ c;
    if (!fields->TryGetValue(key, c))
        throw gcnew ArgumentException("No field called " + key);
    return c;
}

String^ FieldDialog::text(String^ key)
{
    String^ s = field(key)->Text->Trim();
    return s->Length == 0 ? nullptr : s;
}

String^ FieldDialog::choice(String^ key)
{
    auto combo = safe_cast<ComboBox^>(field(key));
    return combo->SelectedItem == nullptr ? nullptr : combo->SelectedItem->ToString();
}

Object^ FieldDialog::lookup(String^ key)
{
    auto combo = safe_cast<ComboBox^>(field(key));
    Object^ item = combo->SelectedItem;
    return (item == nullptr || dynamic_cast<String^>(item) == "(none)") ? nullptr : item;
}

Nullable<DateTime> FieldDialog::date(String^ key)
{
    auto picker = safe_cast<DateTimePicker^>(field(key));
    if (picker->ShowCheckBox && !picker->Checked)
        return Nullable<DateTime>();
    return Nullable<DateTime>(picker->Value.Date);
}

Decimal FieldDialog::number(String^ key)
{
    return safe_cast<NumericUpDown^>(field(key))->Value;
}

bool FieldDialog::isChecked(String^ key)
{
    return safe_cast<CheckBox^>(field(key))->Checked;
}

List<Object^>^ FieldDialog::ticked(String^ key)
{
    auto result = gcnew List<Object^>();
    for each (Object^ item in safe_cast<CheckedListBox^>(field(key))->CheckedItems)
        result->Add(item);
    return result;
}

// =============================================================================
// GridPage
// =============================================================================
GridPage::GridPage(String^ title) : loading(false)
{
    Dock = DockStyle::Fill;
    BackColor = Ui::Light;
    Padding = Windows::Forms::Padding(28, 18, 28, 18);

    // Header: big title, grey subtitle, main action on the right
    auto header = gcnew Panel();
    header->Dock = DockStyle::Top;
    header->Height = 82;
    auto heading = gcnew Label();
    heading->Text = title;
    heading->Font = gcnew Drawing::Font("Segoe UI", 20.0f, FontStyle::Bold);
    heading->ForeColor = Ui::Ink;
    heading->AutoSize = true;
    heading->Location = Point(0, 0);
    subtitle = gcnew Label();
    subtitle->Font = gcnew Drawing::Font("Segoe UI", 10.0f);
    subtitle->ForeColor = Ui::Muted;
    subtitle->AutoSize = true;
    subtitle->Location = Point(3, 46);
    primaryBar = gcnew FlowLayoutPanel();
    primaryBar->Dock = DockStyle::Right;
    primaryBar->FlowDirection = FlowDirection::RightToLeft;
    primaryBar->AutoSize = true;
    primaryBar->WrapContents = false;
    primaryBar->Padding = Windows::Forms::Padding(0, 6, 0, 0);
    header->Controls->Add(primaryBar);
    header->Controls->Add(heading);
    header->Controls->Add(subtitle);

    // Card with the filters, search box and other actions (hidden until something is added)
    toolbarCard = gcnew Card();
    toolbarCard->Dock = DockStyle::Top;
    toolbarCard->Padding = Windows::Forms::Padding(12, 10, 12, 8);
    toolbarCard->Visible = false;
    toolbar = gcnew FlowLayoutPanel();
    toolbar->Dock = DockStyle::Top;
    toolbar->AutoSize = true;
    toolbar->WrapContents = true;
    toolbar->BackColor = Color::White;
    toolbar->SizeChanged += gcnew EventHandler(this, &GridPage::onToolbarResize);
    toolbarCard->Controls->Add(toolbar);
    auto gap = gcnew Panel();
    gap->Dock = DockStyle::Top;
    gap->Height = 14;

    // Card with the table
    gridCard = gcnew Card();
    gridCard->Dock = DockStyle::Fill;
    gridCard->Padding = Windows::Forms::Padding(10, 6, 10, 4);

    grid = gcnew DataGridView();
    grid->Dock = DockStyle::Fill;
    grid->ReadOnly = true;
    grid->AllowUserToAddRows = false;
    grid->AllowUserToDeleteRows = false;
    grid->AllowUserToResizeRows = false;
    grid->MultiSelect = false;
    grid->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
    grid->RowHeadersVisible = false;
    grid->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
    grid->BackgroundColor = Color::White;
    grid->BorderStyle = Windows::Forms::BorderStyle::None;
    grid->CellBorderStyle = DataGridViewCellBorderStyle::SingleHorizontal;
    grid->GridColor = Color::FromArgb(236, 238, 244);
    grid->EnableHeadersVisualStyles = false;
    grid->ColumnHeadersBorderStyle = DataGridViewHeaderBorderStyle::None;
    grid->ColumnHeadersHeightSizeMode = DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
    grid->ColumnHeadersHeight = 46;
    grid->ColumnHeadersDefaultCellStyle->BackColor = Color::White;
    grid->ColumnHeadersDefaultCellStyle->ForeColor = Ui::Ink;
    grid->ColumnHeadersDefaultCellStyle->SelectionBackColor = Color::White;
    grid->ColumnHeadersDefaultCellStyle->Font = gcnew Drawing::Font("Segoe UI Semibold", 9.75f);
    grid->ColumnHeadersDefaultCellStyle->Padding = Windows::Forms::Padding(6, 0, 6, 0);
    grid->ColumnHeadersDefaultCellStyle->WrapMode = DataGridViewTriState::False;
    grid->DefaultCellStyle->Font = gcnew Drawing::Font("Segoe UI", 9.75f);
    grid->DefaultCellStyle->ForeColor = Color::FromArgb(52, 58, 88);
    grid->DefaultCellStyle->SelectionBackColor = Ui::Tint;
    grid->DefaultCellStyle->SelectionForeColor = Ui::Ink;
    grid->DefaultCellStyle->Padding = Windows::Forms::Padding(6, 0, 6, 0);
    grid->RowTemplate->Height = 42;
    grid->CellPainting += gcnew DataGridViewCellPaintingEventHandler(this, &GridPage::onCellPainting);
    grid->CellDoubleClick += gcnew DataGridViewCellEventHandler(this, &GridPage::onRowDoubleClick);

    status = gcnew Label();
    status->Dock = DockStyle::Bottom;
    status->Height = 30;
    status->ForeColor = Ui::Muted;
    status->TextAlign = ContentAlignment::MiddleLeft;
    gridCard->Controls->Add(grid);
    gridCard->Controls->Add(status);

    Controls->Add(gridCard);
    Controls->Add(gap);
    Controls->Add(toolbarCard);
    Controls->Add(header);
}

void GridPage::onToolbarResize(Object^, EventArgs^)
{
    toolbarCard->Visible = toolbar->Controls->Count > 0;
    toolbarCard->Height = toolbar->Height + toolbarCard->Padding.Vertical;
}

void GridPage::onCellPainting(Object^, DataGridViewCellPaintingEventArgs^ e)
{
    // Status and grade values sit in a small box of the same size: no fill, thin black border.
    if (e->RowIndex < 0 || e->ColumnIndex < 0)
        return;
    String^ column = grid->Columns[e->ColumnIndex]->Name;
    array<String^>^ boxed = {"Status", "Grade", "Active", "Registration", "Employment", "Overall"};
    String^ text = e->FormattedValue == nullptr ? "" : e->FormattedValue->ToString();
    if (Array::IndexOf(boxed, column) < 0 || String::IsNullOrWhiteSpace(text))
        return;
    e->PaintBackground(e->CellBounds, true);
    const int width = 96, height = 24;
    Rectangle box(e->CellBounds.X + 8, e->CellBounds.Y + (e->CellBounds.Height - height) / 2, width, height);
    e->Graphics->DrawRectangle(Pens::Black, box);
    TextRenderer::DrawText(e->Graphics, text, e->CellStyle->Font, box, Color::Black,
                           TextFormatFlags::HorizontalCenter | TextFormatFlags::VerticalCenter |
                               TextFormatFlags::EndEllipsis);
    e->Handled = true;
}

void GridPage::addBottom(Control^ c)
{
    c->Dock = DockStyle::Bottom;
    Controls->Add(c);
    c->SendToBack();
    gridCard->BringToFront();
}

void GridPage::safeReload()
{
    try
    {
        loading = true;
        reload();
    }
    catch (Exception^ e)
    {
        Ui::error(e);
    }
    finally
    {
        loading = false;
    }
}

Button^ GridPage::addAction(String^ text, Action^ action)
{
    auto b = gcnew Button();
    b->Text = text;
    b->Tag = action;
    Widgets::styleSecondary(b);
    b->Margin = Windows::Forms::Padding(0, 3, 8, 3);
    b->Click += gcnew EventHandler(this, &GridPage::onActionClick);
    toolbar->Controls->Add(b);
    return b;
}

Button^ GridPage::addPrimaryAction(String^ text, Action^ action)
{
    auto b = gcnew Button();
    b->Text = text;
    b->Tag = action;
    Widgets::stylePrimary(b);
    b->Margin = Windows::Forms::Padding(10, 0, 0, 0);
    b->Click += gcnew EventHandler(this, &GridPage::onActionClick);
    primaryBar->Controls->Add(b);
    return b;
}

ComboBox^ GridPage::addFilter(String^ label, System::Collections::IEnumerable^ items, int width)
{
    auto l = gcnew Label();
    l->Text = label;
    l->AutoSize = true;
    l->ForeColor = Ui::Muted;
    l->Margin = Windows::Forms::Padding(8, 11, 2, 0);
    auto combo = gcnew ComboBox();
    combo->DropDownStyle = ComboBoxStyle::DropDownList;
    combo->FlatStyle = FlatStyle::Flat;
    combo->Font = gcnew Drawing::Font("Segoe UI", 10.0f);
    combo->Width = width;
    combo->Margin = Windows::Forms::Padding(2, 6, 8, 0);
    for each (Object^ item in items)
        combo->Items->Add(item);
    if (combo->Items->Count > 0)
        combo->SelectedIndex = 0;
    combo->SelectedIndexChanged += gcnew EventHandler(this, &GridPage::onFilterChanged);
    toolbar->Controls->Add(l);
    toolbar->Controls->Add(combo);
    return combo;
}

TextBox^ GridPage::addSearch(String^ hint)
{
    auto l = gcnew Label();
    l->Text = hint;
    l->AutoSize = true;
    l->ForeColor = Ui::Muted;
    l->Margin = Windows::Forms::Padding(8, 11, 2, 0);
    auto box = gcnew TextBox();
    box->Font = gcnew Drawing::Font("Segoe UI", 10.0f);
    box->KeyDown += gcnew KeyEventHandler(this, &GridPage::onSearchKey);
    Panel^ frame = Widgets::inputFrame(box, 280);
    frame->Margin = Windows::Forms::Padding(2, 0, 8, 0);
    toolbar->Controls->Add(l);
    toolbar->Controls->Add(frame);
    Widgets::setPlaceholder(box, "Type and press Enter");
    return box;
}

void GridPage::beginRows(... array<String^>^ columns)
{
    table = gcnew DataTable();
    table->Columns->Add("_item", Object::typeid);
    for each (String^ c in columns)
        table->Columns->Add(c, Object::typeid);
}

void GridPage::addRow(Object^ item, ... array<Object^>^ cells)
{
    array<Object^>^ values = gcnew array<Object^>(cells->Length + 1);
    values[0] = item;
    for (int i = 0; i < cells->Length; ++i)
        values[i + 1] = cells[i] == nullptr ? (Object^)"" : cells[i];
    table->Rows->Add(values);
}

void GridPage::endRows()
{
    grid->DataSource = table;
    if (grid->Columns->Contains("_item"))
        grid->Columns["_item"]->Visible = false;
    for each (DataGridViewColumn^ c in grid->Columns)
    {
        c->SortMode = DataGridViewColumnSortMode::Automatic;
        // Fill the width, but never squeeze a column below its content (then the table scrolls).
        c->MinimumWidth = Math::Max(60, Math::Min(420, c->GetPreferredWidth(DataGridViewAutoSizeColumnMode::AllCells, true)));
    }
    int n = table->Rows->Count;
    setStatus("Showing " + n.ToString() + (n == 1 ? " record" : " records"));
}

Object^ GridPage::selected()
{
    if (grid->CurrentRow == nullptr)
        return nullptr;
    auto view = dynamic_cast<DataRowView^>(grid->CurrentRow->DataBoundItem);
    return view == nullptr ? nullptr : view->Row["_item"];
}

Object^ GridPage::requireSelected(String^ what)
{
    Object^ item = selected();
    if (item == nullptr)
        throw gcnew ValidationException("Select " + what + " in the table first.");
    return item;
}

void GridPage::run(Action^ action)
{
    try
    {
        action();
    }
    catch (Exception^ e)
    {
        Ui::error(e);
    }
    safeReload();
}

void GridPage::onActionClick(Object^ sender, EventArgs^)
{
    run(safe_cast<Action^>(safe_cast<Button^>(sender)->Tag));
}

void GridPage::onFilterChanged(Object^, EventArgs^)
{
    if (!loading)
        safeReload();
}

void GridPage::onSearchKey(Object^, KeyEventArgs^ e)
{
    if (e->KeyCode == Keys::Enter)
    {
        e->SuppressKeyPress = true;
        safeReload();
    }
}

void GridPage::onRowDoubleClick(Object^, DataGridViewCellEventArgs^ e)
{
    if (e->RowIndex >= 0 && defaultAction != nullptr)
        run(defaultAction);
}

// =============================================================================
// ReportViewer
// =============================================================================
ReportViewer::ReportViewer(ReportGenerator^ r) : report(r)
{
    Text = r->Title;
    StartPosition = FormStartPosition::CenterParent;
    Size = Drawing::Size(980, 680);
    Font = gcnew Drawing::Font("Segoe UI", 9.5f);
    ShowInTaskbar = false;

    auto box = gcnew TextBox();
    box->Multiline = true;
    box->ReadOnly = true;
    box->ScrollBars = ScrollBars::Both;
    box->WordWrap = false;
    box->Font = gcnew Drawing::Font("Consolas", 10.0f);
    box->BackColor = Color::White;
    box->Dock = DockStyle::Fill;
    box->Text = r->toText()->Replace("\r\n", "\n")->Replace("\n", "\r\n");

    auto bar = gcnew FlowLayoutPanel();
    bar->Dock = DockStyle::Top;
    bar->Height = 56;
    bar->Padding = Windows::Forms::Padding(10);
    bar->BackColor = Ui::Light;
    auto print = gcnew Button();
    print->Text = "Print...";
    Widgets::styleSecondary(print);
    print->Click += gcnew EventHandler(this, &ReportViewer::onPrint);
    auto exportButton = gcnew Button();
    exportButton->Text = "Export...";
    Widgets::stylePrimary(exportButton);
    exportButton->Margin = Windows::Forms::Padding(0, 0, 8, 0);
    exportButton->Click += gcnew EventHandler(this, &ReportViewer::onExport);
    auto close = gcnew Button();
    close->Text = "Close";
    Widgets::styleSecondary(close);
    close->DialogResult = Windows::Forms::DialogResult::Cancel;
    CancelButton = close;
    bar->Controls->Add(print);
    bar->Controls->Add(exportButton);
    bar->Controls->Add(close);

    Controls->Add(box);
    Controls->Add(bar);
}

void ReportViewer::onPrint(Object^, EventArgs^)
{
    try
    {
        report->print();
    }
    catch (Exception^ e)
    {
        Ui::error(e);
    }
}

void ReportViewer::onExport(Object^, EventArgs^)
{
    try
    {
        auto dlg = gcnew SaveFileDialog();
        dlg->Filter = report->exportFilter();
        dlg->FileName = report->suggestedFileName();
        String^ exports = IO::Path::Combine(Environment::CurrentDirectory, "exports");
        IO::Directory::CreateDirectory(exports);
        dlg->InitialDirectory = exports;
        if (dlg->ShowDialog(this) != Windows::Forms::DialogResult::OK)
            return;
        report->exportToFile(dlg->FileName);
        if (Ui::confirm("Saved to\n" + dlg->FileName + "\n\nOpen it now?"))
            Diagnostics::Process::Start(dlg->FileName);
    }
    catch (Exception^ e)
    {
        Ui::error(e);
    }
}
} // namespace UARMS
