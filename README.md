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

Demo logins from `seed.sql`:

| Username | Password | Role |
|---|---|---|
| `admin` | `admin123` | Admin |
| `kmensah` | `faculty123` | Faculty |
| `aowusu` | `student123` | Student |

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
│   ├── schema.sql           full DB: tables, constraints, views
│   └── seed.sql             sample data and demo accounts
├── docs/
│   ├── PLAN.md              task board and deliverables checklist
│   ├── brief/               the assignment PDF
│   ├── uml/                 use-case and class diagrams (.drawio + exported PDF)
│   ├── database/            ER diagram
│   └── report/              system description and final report
└── src/
    ├── main.cpp             connect → login → role menu
    ├── core/Config.*        reads config/db.ini
    ├── db/Database.*        MySQL wrapper (query/execute with ? params, transactions)
    ├── models/              Person (abstract) → Student, Faculty, AdminStaff; Department …
    ├── repositories/        Repository<T> CRUD interface + one implementation per table
    ├── services/            business logic (AuthService, later GradeService, ReportService …)
    └── ui/                  ConsoleIO helpers + AdminMenu / FacultyMenu / StudentMenu
```

## 5. Architecture in one minute

```
 ui (menus)  ──►  services (rules: who may do what)  ──►  repositories (SQL CRUD)  ──►  Database (MySQL C API)
                                   │
                              models (Person hierarchy, plain data classes)
```

- **Inheritance / polymorphism:** `Person` is abstract (`getRole()`, `display()`). `Student`, `Faculty` and `AdminStaff` override them. `Menu` is abstract too, and `Menu::forSession()` returns the right subclass for the logged-in role.
- **Encapsulation:** models expose getters and setters, and validation lives in the setters (e.g. `Person::setEmail`).
- **Templates / interfaces:** `Repository<T>` defines `create / findById / findAll / update / remove`. `DepartmentRepository` is the worked example to copy.
- **RAII:** `Database` opens the connection in its constructor and closes it in its destructor. It can't be copied.
- **Security:** passwords are salted SHA-256, every query uses `?` parameters (SQL-injection safe), and role menus only show allowed actions. Students and faculty can only query rows tied to their own `personId` from the session.
- **Data integrity:** foreign keys use `ON DELETE RESTRICT`. A course with enrolments can't be deleted; retire it with `is_active = 0`.

## 6. Writing a new feature (example: Course CRUD)

1. `src/models/Course.h`: data class matching the `courses` table.
2. `src/repositories/CourseRepository.h/.cpp`: copy `DepartmentRepository` and change the SQL.
3. Add a menu entry in `src/ui/Menus.cpp` (Admin menu → "Manage programmes/courses").
4. Rebuild. New `.cpp` files are picked up automatically, though you may need to re-run CMake configure.
