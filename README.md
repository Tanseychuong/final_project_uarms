# UARMS: University Academic Record Management System

CS313 Intermediate Computer Programming, semester project.
A C++17 console application backed by MySQL. It manages students, faculty, admin staff, departments, programmes, courses, enrolments, grades and fees, and produces transcripts and a graduating list.

- **Brief:** [`docs/brief/Project Work.pdf`](docs/brief/Project%20Work.pdf)
- **Submission deadline:** 7 December 2026 · **Presentations:** 8–11 December 2026
- **Task board / who's doing what:** [`docs/PLAN.md`](docs/PLAN.md)
- **How we work together (branches, PRs, code style):** [`CONTRIBUTING.md`](CONTRIBUTING.md)

---

## 1. One-time setup (every teammate)

You need:

| Tool | Notes |
|---|---|
| **Git** | https://git-scm.com |
| **Visual Studio 2022 or 2026** | Workload: *Desktop development with C++* (includes CMake) |
| **MySQL Server 8.x** | Any of: MySQL Installer (tick *Development components* / C API), XAMPP, or Ampps. You need the `include/mysql.h` and `lib/libmysql.lib` files. |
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

```bash
mysql -u root -p < database/schema.sql          # drops and recreates `uarms`
mysql -u root -p uarms < database/seed.sql      # sample data + demo logins
```

You can also open both files in MySQL Workbench and run them (⚡).

Demo logins from `seed.sql` (every table has sample data):

| Role | Usernames | Password |
|---|---|---|
| Admin | `admin` (Registrar), `yboakye` (Finance), `equaye` (Admissions) | `admin123` |
| Faculty, head of department | `kmensah` (CS), `kampofo` (ENG), `afrimpong` (BA), `sagbeko` (HSS) | `faculty123` |
| Faculty | `easante`, `dtetteh` | `faculty123` |
| Student | `aowusu`, `kadjei`, `ndarko`, `asarpong`, `kappiah`, `fibrahim`, `eosei`, `squartey` (graduated) | `student123` |
| Student (suspended, login disabled) | `gnkrumah` | `student123` |

Registration is open for **2026/2027 Spring**; each head of department has course requests waiting for approval.

Other scripts in `database/`:

- `uarms_backup.sql`: a full mysqldump of the sample database (same result as schema + seed): `mysql -u root -p < database/uarms_backup.sql`
- `users.sql` (optional): creates a least-privilege `uarms_app` MySQL user that can only read and change rows. Put it in `config/db.ini` instead of root.

## 3. Build and run

**Visual Studio (easiest):** *File → Open → Folder…* and pick the repo. VS detects `CMakeLists.txt`. Choose `uarms.exe` as the startup item and press **F5**.

**Command line** (from a *Developer PowerShell for VS*):

```bash
cmake --preset default          # use --preset vs2022 if you have VS 2022
cmake --build --preset debug
.\build\Debug\uarms.exe
```

If CMake can't find MySQL, tell it where MySQL lives:

```bash
cmake --preset default -DMYSQL_ROOT="C:/Program Files/MySQL/MySQL Server 8.0"
```

It auto-detects the usual MySQL Installer, XAMPP and Ampps locations. `libmysql.dll` is copied next to the `.exe` automatically.

## 4. Project layout

```
├── CMakeLists.txt           build definition (finds MySQL, globs src/)
├── config/
│   └── db.example.ini       template; copy to db.ini (git-ignored)
├── database/
│   ├── schema.sql           18 tables, constraints, 4 triggers, 4 report views
│   ├── seed.sql             sample data and demo accounts
│   ├── users.sql            optional least-privilege app user
│   └── uarms_backup.sql     full mysqldump backup
├── docs/
│   ├── PLAN.md              task board and deliverables checklist
│   ├── brief/               the assignment PDF
│   ├── uml/                 use-case + class diagrams (.drawio source, PDF, PNGs)
│   ├── database/            ER diagram (.drawio, PDF, PNG)
│   └── report/              UML design doc, system description, project report (.md + .pdf)
├── tools/
│   └── package_submission.ps1   builds submission/<index>/ and the zip for Canvas
└── src/
    ├── main.cpp             connect -> login -> role menu
    ├── core/                Config, TextTable, Errors (ValidationError, AccessDeniedError)
    ├── db/Database.*        MySQL wrapper (query/execute with ? params), RAII Transaction
    ├── models/              Person (abstract) -> Student, Faculty, AdminStaff; Academic, Grade, Fee, Transcript ...
    ├── repositories/        Repository<T>, PersonRepository<T>, one repository per table
    ├── services/            AuthService, ApprovalService, RegistrationService, GradeService, FeeService, AuditService
    ├── reports/             Report (abstract) -> Transcript, GraduatingList, FeeBalance, ClassList; PdfDocument, TranscriptPdf
    └── ui/                  MenuKit, Menu -> Admin/Faculty/StudentMenu, PersonScreen<T> -> Student/Faculty/AdminStaffScreen
```

## 5. Architecture in one minute

```
 ui (menus)  ──►  services (rules: who may do what)  ──►  repositories (SQL CRUD)  ──►  Database (MySQL C API)
                                   │
                              models (Person hierarchy, plain data classes)
```

- **Inheritance / polymorphism:** `Person` is abstract (`getRole()`, `display()`). `Student`, `Faculty` and `AdminStaff` override them. `Menu` is abstract too, and `Menu::forSession()` returns the right subclass for the logged-in role.
- **Encapsulation:** models expose getters and setters, and validation lives in the setters (e.g. `Person::setEmail`).
- **Templates / interfaces:** `Repository<T>` defines `create / findById / findAll / update / remove`. `PersonRepository<T>` implements them once for all three person types (persons + subtype row in one transaction); `PersonScreen<T>` does the same for the admin screens.
- **Template Method:** `Report::generate()` calls each report's `build()`; `Menu::run()` calls each role's `mainItems()`.
- **RAII:** `Database` opens the connection in its constructor and closes it in its destructor. It can't be copied. `Transaction` rolls back automatically unless `commit()` is called.
- **Security:** passwords are salted SHA-256, every query uses `?` parameters (SQL-injection safe), and role menus only show allowed actions. Students and faculty can only query rows tied to their own `personId` from the session.
- **Data integrity:** foreign keys use `ON DELETE RESTRICT`. A course with enrolments can't be deleted; retire it with `is_active = 0`. Triggers derive grade letters from scores and stop over-enrolment even for direct SQL edits.
- **Audit:** logins, grade changes, registrations, payments and record changes go to `audit_log` (Admin menu → Audit log).

Reports (transcript, graduating list, fee balances, class list) print on screen and can be saved to `exports/` as `.txt` or `.csv`.

**PDF transcripts (admin only):** Admin menu → Reports → *Student transcript as PDF*, or Students → *Generate transcript PDF*. The file is written to `exports/transcript_<student number>.pdf` by a small built-in PDF writer (`PdfDocument`, no extra library). `TranscriptPdf` refuses any session that is not an Admin, and every export is audited.

**Course approval workflow:**

1. A lecturer assigns a student to a course for a semester (Faculty menu → *Assign a student to courses*). The request is *Pending*.
2. The head of that course's department approves or rejects it (Faculty menu → *Head of …: approve / reject*; only heads see it). The Registry appoints heads under Admin → Departments.
3. The student registers for the semester (Student menu → *Register for a semester*) and only sees, and can only register for, *Approved* courses. `RegistrationService` enforces this for every role.

**Input placeholders:** in the console, every input box shows a grey hint (e.g. `e.g. CS313`, `YYYY-MM-DD`, or the current value on an edit form). The first key you type replaces it, so there is nothing to erase. Enter keeps the current value, and Esc clears what you typed. When input is piped from a file, defaults are shown in `[brackets]` instead.

## 6. Writing a new feature

1. `src/models/`: add or extend the data class.
2. `src/repositories/`: copy a repository such as `ProgrammeRepository` and change the SQL.
3. Put rules and role checks in a service under `src/services/`, taking the `Session`.
4. Add a `MenuItem` in the right menu (`src/ui/AdminAcademicMenu.cpp`, `FacultyMenu.cpp`, ...). Exceptions thrown inside menu actions are already turned into friendly messages by `ui::guarded()`.
5. Re-run CMake configure so new `.cpp` files are picked up.

## 7. Packaging the submission

```powershell
cmake --build --preset release
powershell -ExecutionPolicy Bypass -File tools\package_submission.ps1 -IndexNumber <your index number>
```

This creates `submission\<index>\` (UML PDF, ER diagram, source, SQL scripts, reports, ready-to-run exe) and `submission\<index>.zip`, both git-ignored.
