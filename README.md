# UARMS: University Academic Record Management System

CS313 Intermediate Computer Programming, semester project.
A C++/CLI Windows Forms application (.NET Framework 4.8) backed by MySQL. It manages students, faculty, admin staff, departments, programmes, courses, enrolments, grades and fees, and produces transcripts and a graduating list.

- **Brief:** [`Project Work.pdf`](Project%20Work.pdf)
- **Design (source of truth):** [`docs/UARMS_UML_Diagrams.drawio`](docs/UARMS_UML_Diagrams.drawio) (Figures 1-7) and [`docs/UARMS_ER_Diagram.drawio`](docs/UARMS_ER_Diagram.drawio) (Figure 8)
- **Submission deadline:** 7 December 2026 · **Presentations:** 8–11 December 2026
- **How we work together (branches, PRs, code style):** [`CONTRIBUTING.md`](CONTRIBUTING.md)

---

## 1. One-time setup (every teammate)

You need:

| Tool | Notes |
|---|---|
| **Git** | https://git-scm.com |
| **Visual Studio 2026** (or 2022) | Workloads: *Desktop development with C++* and *.NET desktop development*; in *Individual components* tick **C++/CLI support** and **.NET Framework 4.8 targeting pack** |
| **MySQL Server 8.x** | MySQL Installer, XAMPP or Ampps. The app talks to it through MySQL Connector/NET (`MySql.Data.dll`), which is already in `lib/`, so nothing else to install. |
| MySQL Workbench (optional) | Handy for browsing the DB and drawing the ER diagram |

Then:

```bash
git clone <repo-url>
cd <repo-folder>
copy config\db.example.ini config\db.ini     # then edit it with YOUR MySQL password
```

`config/db.ini` is git-ignored, so your password never gets pushed.

> **Don't clone into OneDrive/Google Drive.** Sync clients corrupt `.git` folders. Use something like `C:\dev\uarms`.

## 2. Create the database

**Using a release (end users):** nothing to run by hand. Install MySQL 8 on your computer and start it, then run `uarms.exe`. On the first start the app:

1. connects to MySQL on **this computer** (localhost, port 3306, user `root`). If that login does not work it asks for the MySQL user and password and saves them in `config\db.ini` next to `uarms.exe`;
2. creates the `uarms` database from `database\schema.sql` and `database\setup.sql` (shipped next to the exe). It starts **empty**: only the grading scale and degree classes, no people, courses or logins;
3. asks for your **institution name** (printed on transcripts and reports) and the **first administrator**, who then adds departments, programmes, courses, staff and students. Registry admins can change the name later under the user menu → *Institution...*.

**Developers** can do the same by hand, and add the sample data for demos:

```bash
mysql -u root -p < database/schema.sql          # drops and recreates `uarms`
mysql -u root -p uarms < database/setup.sql     # grading rules (required)
mysql -u root -p uarms < database/seed.sql      # OPTIONAL sample data + demo logins (never shipped)
```

You can also open the files in MySQL Workbench and run them (⚡).

Demo logins from `seed.sql` (developers only; a release has none):

| Role | Usernames | Password |
|---|---|---|
| Admin | `admin` (Registrar), `yboakye` (Finance), `equaye` (Admissions) | `admin123` |
| Lecturer who heads a department (logs in as Head of Department) | `kmensah` (CS), `kampofo` (ENG), `afrimpong` (BA), `sagbeko` (HSS) | `faculty123` |
| Lecturer | `easante`, `dtetteh` | `faculty123` |
| Student | `aowusu`, `kadjei`, `ndarko`, `asarpong`, `kappiah`, `fibrahim`, `eosei`, `squartey` (graduated) | `student123` |
| Student (suspended, login disabled) | `gnkrumah` | `student123` |

Registration is open for **2026/2027 Spring**; each head of department has course requests waiting for approval.

`user_accounts.role` stores only `Student`, `Lecturer` or `Admin`. A lecturer becomes **Head of Department** at login when `departments.head_faculty_id` points at them, so changing the head under *Departments* changes who can approve.

> The schema changed with the move to Windows Forms (it now follows the ER diagram). If your local `uarms` database was created by the old console version, run both scripts again.

Other scripts in `database/`:

- `uarms_backup.sql`: a full mysqldump of the sample database (same result as schema + seed): `mysql -u root -p < database/uarms_backup.sql`
- `users.sql` grants `EXECUTE` too, because the graduating list calls the stored procedure `sp_graduating_list`.
- `users.sql` (optional): creates a least-privilege `uarms_app` MySQL user that can only read and change rows. Put it in `config/db.ini` instead of root.

## 3. Build and run

**Visual Studio:** open `UARMS.sln`, pick **Debug | x64** and press **F5**. The working directory is the repo root, so `config/db.ini` is found.

**Command line** (any shell; adjust the path for VS 2022):

```bash
"C:/Program Files/Microsoft Visual Studio/18/Community/MSBuild/Current/Bin/MSBuild.exe" UARMS.sln -p:Configuration=Debug -p:Platform=x64 -m
bin/Debug/uarms.exe
```

The build copies `MySql.Data.dll`, its dependencies and `uarms.exe.config` (binding redirects) next to the exe. New `.cpp`/`.h` files under `src/` are picked up automatically (the project uses wildcards).

**Quick check after a change:**

```bash
bin/Debug/uarms.exe --selftest                          # logs in as each role and opens every page
bin/Debug/uarms.exe --selftest uarms_copy --workflow    # also runs the Figure 7 life cycle; CHANGES data, so use a scratch copy
bin/Debug/uarms.exe --selftest --screenshots shots      # saves the login window and every page of each role as PNGs
```

It prints PASS/FAIL per check and exits with 0 when everything passed. `--workflow` refuses to run on the database called `uarms`.

**Look and feel.** The screens follow the EduTrack admin dashboard design: an indigo sidebar with a gold accent, a white top bar with the user's initials, a soft grey page with white rounded cards, and a role-based Dashboard (key figures, bar charts, upcoming semester dates, recent activity). Everything is drawn with plain WinForms and GDI+ (`ui/Widgets.*`), with no extra UI or chart library. The colours can be changed from the user menu (top right) -> **Appearance...**: seven ready-made schemes or your own main and accent colours. The choice is saved per Windows user in `%APPDATA%\UARMS\appearance.ini` (`ui/Theme.*`).

## 4. Project layout

```
├── UARMS.sln
├── config/db.example.ini     template; copy to db.ini (git-ignored)
├── database/
│   ├── schema.sql            19 tables, 4 views, 5 triggers, 1 stored procedure (Figure 8)
│   ├── seed.sql              sample data and demo accounts
│   ├── users.sql             optional least-privilege app user
│   └── uarms_backup.sql      full mysqldump backup
├── docs/                     UML (Figures 1-7) and ER (Figure 8): .drawio sources, PDFs, PNGs
├── lib/                      MySql.Data.dll (Connector/NET) and the DLLs it needs
├── tools/package_submission.ps1
└── src/
    ├── UARMS.vcxproj, App.config
    ├── main.cpp              read config -> LoginForm -> MainForm (loop on Log out)
    ├── SelfTest.*            --selftest / --workflow developer checks
    ├── core/                 Enums (+ EnumText), Exceptions (Validation, Database, AccessDenied)
    ├── models/               Person (abstract) -> Student, Faculty -> HeadOfDepartment, AdminStaff;
    │                         Department, Programme, Course, Semester, CourseOffering, Enrollment,
    │                         Grade + GradingScale, FeeItem, FeePayment, UserAccount, Address, Guardian ...
    ├── data/                 DatabaseManager (singleton), IRepository<T>, one repository per entity, AuditRepository
    ├── services/             AuthService (login, can/demand), GpaCalculator
    ├── reports/              ReportGenerator (abstract) -> Transcript, GraduatingList, FeeBalance, ClassList; PdfDocument
    └── ui/                   Ui helpers, FieldDialog, GridPage, ReportViewer, LoginForm, MainForm, DashboardPage
                              and the pages; Widgets (cards, bar chart, avatars) for the visual design
```

## 5. Architecture in one minute (Figure 6)

```
 ui (Forms, pages)  ──►  models (rules + state machine)  ──►  data (repositories)  ──►  DatabaseManager ──► MySQL
          │                       │
          └──────►  services: AuthService (who may do what), GpaCalculator      reports: ReportGenerator subclasses
```

- **Inheritance / polymorphism:** `Person` is abstract (`getRole()`, `validate()`, `displayProfile()`). `Student`, `Faculty` and `AdminStaff` override them, and `HeadOfDepartment` extends `Faculty`. *My profile* calls `displayProfile()` on whichever object logged in.
- **Interfaces / generics:** every repository implements `IRepository<T>` (`create / getById / getAll / update / remove`).
- **Template Method:** `ReportGenerator` lays out, prints and exports every report; each subclass only implements `generate()`.
- **Singletons:** `DatabaseManager` and `AuthService`.
- **Business rules live in the domain classes:** `Enrollment::request / approve / reject / withdraw / register_ / drop` implement the Figure 7 state machine. `Grade::record` grades, `Faculty::assignCourse` requests, `HeadOfDepartment::approveRequest` decides, and `AdminStaff::captureStudent / recordPayment / generateTranscript` do the Registry's work.
- **Access control:** each of those calls `AuthService::demand(Permission, record)`, which throws `AccessDeniedException`. So the rules hold no matter which buttons a form shows. Students see only their own records; lecturers grade only the offerings they teach; a head of department decides only on their own department's courses.
- **Security:** passwords are salted SHA-256, accounts lock after 5 wrong passwords, and every query uses parameters (`@p0`, `@p1`, ...).
- **Data integrity:** foreign keys, CHECK constraints and triggers repeat the important rules inside MySQL: grade letters come from `grading_scale`, only Registered students can be graded, capacity is enforced, and only the Figure 7 transitions are allowed. MySQL errors are turned into readable `ValidationException`s.
- **Audit (UC26):** logins, requests, decisions, registrations, drops, grade changes (by trigger), payments and record changes go to `audit_log` (*Audit log* page).

**Course request workflow (Figure 7):**

1. A lecturer requests a course for a student (*Course requests → Request a course for a student*): **Pending**. Prerequisites must be passed or being taken, the student must not have passed the course already, and there must be no open request for it that semester.
2. The head of the course's department approves or rejects it with a reason (*Approvals*): **Approved** or **Rejected**. The lecturer can withdraw it while it is Pending.
3. While registration is open and seats are left, the student registers (*My courses → Register for approved course*): **Registered**. They can drop it until it is graded or registration closes.
4. The lecturer enters the score (*My classes → Class list and grades*); the letter and grade point come from the grading scale.

The Registry can do every step and can also *Register directly*, which skips steps 1-2 but still checks prerequisites, seats and the registration window.

**Reports:** transcript (students see their own; the Registry can export an official **PDF**), graduating list (stored procedure `sp_graduating_list`, class of degree from `degree_classes`), fee balances and class lists. Each one opens in a viewer with *Print...* (print preview) and *Export...* (`.txt`, `.csv`, and `.pdf` for transcripts) to `exports/`.

## 6. Writing a new feature

1. `src/models/`: add or extend the class, and put the rule and a `demand(...)` check in its methods.
2. `src/data/`: add a repository (copy one in `CatalogueRepositories.cpp`) and declare it in `Repositories.h`.
3. `src/ui/`: add a `GridPage` subclass (declare it in `Forms.h`): override `reload()` and add buttons with `addAction("Text", gcnew Action(this, &MyPage::method))`. Errors thrown in an action are shown as message boxes for you.
4. Add the page to `MainForm::menuFor` and `MainForm::createPage`, then run `--selftest`.

To change how a screen looks (texts, positions, fonts, sizes, buttons, table columns, form fields), see [`docs/EDITING_THE_UI.md`](docs/EDITING_THE_UI.md). The fonts and sizes of the whole app are named settings at the top of `src/ui/Ui.h`.

New files must be added to the project: in Solution Explorer right-click the group (*Header Files\Models*, *Forms*, ...) and choose *Add → New Item* or *Existing Item*. Visual Studio then lists the file in `src/UARMS.vcxproj` (which builds it) and in `src/UARMS.vcxproj.filters` (which only decides the group it is shown in). Solution Explorer groups: **Header Files** and **Source Files** (each split into Core, Models, Data, Services, Reports), **Forms** (the windows and pages, plus *Shared controls*), **Database** (the SQL scripts), **Config** and **Docs**.

## 7. Packaging the submission

```powershell
& "C:/Program Files/Microsoft Visual Studio/18/Community/MSBuild/Current/Bin/MSBuild.exe" UARMS.sln -p:Configuration=Release -p:Platform=x64
powershell -ExecutionPolicy Bypass -File tools\package_submission.ps1 -IndexNumber <your index number>
```

This creates `submission\<index>\` (UML and ER diagrams, source, SQL scripts, ready-to-run exe) and `submission\<index>.zip`, both git-ignored.
