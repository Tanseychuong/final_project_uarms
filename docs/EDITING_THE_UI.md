# Editing the UARMS interface

Every window is built in code, so a change to the interface is a change to a few lines of C++.
This guide says where each part of the screen is built and shows the common edits.

**Finding code in Visual Studio:** press **Ctrl+,** (Go To All) and type a function name from the tables below, for example `LoginForm::LoginForm` or `StudentsPage::reload`. To find a piece of text you can see on screen (a button label, a title), press **Ctrl+Shift+F** and search for it.

After an edit, press **F5** to build and run. To check every page without clicking through them, run
`bin\Debug\uarms.exe --selftest uarms --screenshots C:\some\folder`. It saves a picture of each page for each role.

---

## 1. The look of the whole app: `src/ui/Ui.h`

Fonts, sizes and colours used everywhere are named settings at the top of the `Ui` class. Change a number, rebuild, and every window follows.

| Setting | What it changes | Default |
|---|---|---|
| `FontName` | the font of every text | `"Segoe UI"` |
| `TextSize` | text in table cells | `9.75` |
| `TitleSize` | page titles ("Students", "My transcript") | `20` |
| `SidebarWidth` | width of the coloured menu on the left | `250` |
| `MenuItemHeight` | height of one menu entry | `40` |
| `TopBarHeight` | the white bar with the search box and your name | `74` |
| `RowHeight` / `HeaderHeight` | a table row / the column titles of a table | `42` / `46` |
| `CardRadius` | roundness of the white cards (`0` = square corners) | `12` |
| `CardPadding` | space inside a card | `16` |
| `ButtonHeight`, `ButtonMinWidth` | filled (main) buttons | `38`, `120` |
| `SmallButtonHeight`, `SmallButtonMinWidth` | outlined (secondary) buttons | `34`, `90` |
| `StatusBoxWidth`, `StatusBoxHeight` | the box around Status and Grade values | `96`, `24` |

**Colours** are the `Navy`, `Ink`, `Gold`, `Light`, `Border`, `Muted`, `Tint` and `Maroon` settings just above. Users can also change the main and accent colours while the app runs (user menu → *Appearance...*). Those schemes are in `src/ui/Theme.cpp`, `Theme::preset`.

To use the font settings in new code, write `Ui::font(10)`, `Ui::bold(14)` or `Ui::semibold(9.5f)` instead of `gcnew Drawing::Font(...)`.

---

## 2. Where each screen is built

| On screen | File | Function |
|---|---|---|
| Login window | `src/ui/MainForms.cpp` | `LoginForm::LoginForm` (form side), `paintLoginHero` (left coloured panel) |
| Main window: sidebar, top bar, user menu | `src/ui/MainForms.cpp` | `MainForm::MainForm` |
| Which menu entries each role sees | `src/ui/MainForms.cpp` | `MainForm::menuFor` |
| Grey line under each page title | `src/ui/MainForms.cpp` | `MainForm::subtitleFor` |
| Which page opens for a menu entry | `src/ui/MainForms.cpp` | `MainForm::createPage` |
| Menu icons | `src/ui/Widgets.cpp` | `Widgets::iconFor` |
| My profile | `src/ui/MainForms.cpp` | `ProfilePage::ProfilePage` |
| Dashboard (all roles) | `src/ui/DashboardPage.cpp` | `forAdmin`, `forStudent`, `forLecturer` |
| Students, Faculty, Admin staff, User accounts | `src/ui/PeoplePages.cpp` | `StudentsPage::StudentsPage` and so on |
| Register student | `src/ui/PeoplePages.cpp` | `StudentRegistrationPage`, fields in `StudentsPage::buildForm` |
| Departments, Programmes, Courses, Semesters, Offerings, Fees, Payments, Audit log | `src/ui/CataloguePages.cpp` | `DepartmentsPage::DepartmentsPage` and so on |
| Reports | `src/ui/CataloguePages.cpp` | `ReportsPage::ReportsPage` |
| My courses, My transcript, My fees, My classes, Enrollments, Approvals | `src/ui/StudyPages.cpp` | `MyCoursesPage::MyCoursesPage` and so on |
| Layout shared by every list page (title, button bar, table) | `src/ui/Ui.cpp` | `GridPage::GridPage` |
| Pop-up edit forms (fields, tabs, OK/Cancel) | `src/ui/Ui.cpp` | `FieldDialog::FieldDialog` |
| Appearance dialog | `src/ui/Theme.cpp` | `AppearanceDialog::AppearanceDialog` |
| Cards, bar chart, avatars, button styles, text boxes | `src/ui/Widgets.cpp` | `Card`, `BarChart`, `Avatar`, `stylePrimary`, `styleSecondary`, `inputFrame` |

---

## 3. Common edits

### Change a text on screen
Search for the text with **Ctrl+Shift+F** and change it between the quotes.

```cpp
help->Text = "Forgot your password? Ask the Registry to reset it.";
```

### Move or resize something
Controls placed by hand have a `Location` (x, y from the top-left of their panel) and a `Size` (width, height):

```cpp
login->Location = Point(x, 356);          // move down: bigger y
login->Size = Drawing::Size(w, 46);       // taller button: bigger second number
```

Controls with `Dock` (for example `DockStyle::Left` or `DockStyle::Fill`) fill a side of their parent; change their `Width` or `Height` instead.

### Change a font or colour of one control

```cpp
title->Font = Ui::bold(24);               // bigger, bold
title->ForeColor = Ui::Navy;              // a colour from the palette
note->ForeColor = Color::FromArgb(90, 90, 90);   // any colour as red, green, blue
```

### Add, rename or remove a button on a list page
In the page's constructor (for example `StudentsPage::StudentsPage`):

```cpp
addAction("Edit...", gcnew Action(this, &StudentsPage::edit));            // outlined button
addPrimaryAction("+  Add lecturer", gcnew Action(this, &FacultyPage::add)); // filled button, top right
```

Delete the line to remove the button. A new button needs a method to run: declare it in the class in `src/ui/Forms.h` and write it in the same `.cpp` file.

### Change the columns of a table
In the page's `reload()`, the column titles and the values must stay in the same order:

```cpp
beginRows("Index No.", "Name", "Programme", "Level", "Status");
for each (Student^ s in list)
    addRow(s, s->StudentId, s->getFullName(), s->EnrolledProgramme->Code, s->CurrentLevel,
           EnumText::toText(s->Status));
endRows();
```

The first argument of `addRow` is the object behind the row (used by Edit/Delete); it is not shown.
Columns named Status, Grade, Active, Registration, Employment or Overall get the outlined box: see `GridPage::onCellPainting` in `src/ui/Ui.cpp`.

### Change the fields of a pop-up form
Each line is one field; `addTab` starts a new tab:

```cpp
d->addTab("Academic");
d->addText("index", "Index number *", s->StudentId);
d->addChoice("level", "Level", gcnew array<String^>{"100", "200", "300", "400"}, "100");
d->addDate("born", "Date of birth", s->DateOfBirth, true);   // true = may be left empty
d->addCheck("active", "Active", true);
```

The first argument is the key used to read the value back when saving (`d->text("index")`, `d->choice("level")`, ...), so change it in both places.

### Rename, reorder or hide a menu entry
Edit the lists in `MainForm::menuFor`. An entry starting with `-` is a heading (`"-People"`). When renaming, also change the same name in `MainForm::createPage`, `MainForm::subtitleFor` and `Widgets::iconFor`.

---

## 4. Adding a new file

New `.cpp` or `.h` files must be added through Visual Studio: right-click a group in Solution Explorer (*Forms*, *Header Files\Models*, ...) → *Add* → *New Item* or *Existing Item*. Otherwise the file is not built.
