# UARMS: University Academic Record Management System

CS313 Intermediate Computer Programming, semester project.
A **Visual C++ (C++/CLI) Windows Forms** application with a **MySQL** database. It uses the same format as the AshesiMIS lab: `frmXxx` forms, an MDI main window with menus, and MySql.Data.

- **Brief:** [`docs/brief/Project Work.pdf`](docs/brief/Project%20Work.pdf)
- **Submission deadline:** 6 December 2026 · **Presentations:** 8–11 December 2026
- **Task board / who's doing what:** [`docs/PLAN.md`](docs/PLAN.md)
- **How we work together:** [`CONTRIBUTING.md`](CONTRIBUTING.md)

---

## 1. One-time setup

You need:

| Tool | Notes |
|---|---|
| **Git** | https://git-scm.com |
| **Visual Studio 2026** | Workloads: *Desktop development with C++* **and** *.NET desktop development*, plus the component **C++/CLI support** (same setup as the AshesiMIS lab) |
| **MySQL server** | XAMPP (MariaDB) or Ampps (MySQL 8). |

MySql.Data 6.9.9 is included in `lib/`, so you don't need to install it.

```bash
git clone https://github.com/Tanseychuong/uarms.git C:\dev\uarms
cd C:\dev\uarms
copy config\db.example.ini config\db.ini     # then put in YOUR MySQL password
```

- **XAMPP:** user `root`, empty password.
- **Ampps:** user `root`, password `mysql`.

`config/db.ini` is git-ignored, so your password never gets pushed.

> **Don't clone into OneDrive.** Sync breaks `.git`. Use a normal folder like `C:\dev\uarms`.

### Ampps / MySQL 8 only: one extra step

The lab's MySql.Data 6.9.9 can't use MySQL 8's newer password method. Run this once in phpMyAdmin (SQL tab) or the MySQL console:

```sql
ALTER USER 'root'@'localhost' IDENTIFIED WITH mysql_native_password BY 'mysql';
```

Without it, login fails with *"Authentication method 'caching_sha2_password' not supported"*. XAMPP doesn't need this.

## 2. Create the database

In phpMyAdmin (SQL tab), run `database/schema.sql`, then `database/seed.sql`. Or from a terminal:

```bash
mysql -u root -p < database/schema.sql          # drops and recreates `uarms`
mysql -u root -p uarms < database/seed.sql      # sample data + demo logins
```

| Username | Password | Role |
|---|---|---|
| `admin` | `admin123` | Admin |
| `kmensah` | `faculty123` | Faculty |
| `aowusu` | `student123` | Student |

## 3. Run

1. Open **`UARMS.slnx`** in Visual Studio. Open the solution file, **not** the folder.
2. Select **Debug** and **x64** in the toolbar.
3. Press **F5**.

## 4. Project layout

```
UARMS.slnx                   the solution: open this
UARMS/
├── mainProgram.cpp          entry point: Login -> Main window -> Log Out -> Login...
├── Db.h                     ONE place for the connection (reads config/db.ini) + Fill/Execute/Scalar/Audit helpers
├── User.h                   the logged-in user (role decides which menus show)
├── Person.h                 abstract base class  ─┐
├── Student.h                : Person              │  inheritance + polymorphism
├── Faculty.h                : Person              │  (Describe(), Validate(), PersonType)
├── AdminStaff.h             : Person             ─┘
├── GridExport.h             export any DataGridView to CSV (Excel)
├── frmLogin.h               sign in (salted SHA-256 passwords)
├── frmMain.h                MDI window: menus per role, status bar
├── frmDepartment.h          CRUD   (reference example: copy this pattern)
├── frmProgrammes.h          CRUD
├── frmCourses.h             CRUD + search
├── frmTranscript.h          report: transcript + CGPA + degree class
├── frmGraduatingList.h      report: graduating list with class
├── frmMyCourses.h           faculty: my courses + class lists
└── frmFees.h                student: fee balance + payments
lib/MySql.Data.dll           MySQL Connector/NET 6.9.9 (same as the lab)
database/schema.sql          all tables, constraints and report views
database/seed.sql            sample data
config/db.example.ini        copy to db.ini
docs/                        brief, UML, ER diagram, report
```

## 5. Writing a new form (e.g. Register Students)

1. In Solution Explorer, right-click **UARMS → Add → New Item → UI → Windows Form**, and name it e.g. `frmStudents`.
2. Design it in the designer. Copy the structure of `frmDepartment.h`: `LoadData()`, `ClearForm()`, Save / Update / Delete / grid click.
3. Do all database work through `Db::Fill`, `Db::Execute` and `Db::Scalar` with `@parameters`:
   ```cpp
   MySqlCommand^ cmd = gcnew MySqlCommand("SELECT * FROM students WHERE student_number = @no");
   cmd->Parameters->AddWithValue("@no", txtNumber->Text->Trim());
   dataGridView1->DataSource = Db::Fill(cmd);
   ```
4. Use the model classes: e.g. build a `Student^`, call `student->Validate()` before saving.
5. In `frmMain.h`, `#include` the form and point its menu item's Click handler at it instead of `notAvailable_Click`.

## 6. Design notes (for the report)

- **OOP:**
  - `Person` is abstract, with `Student`, `Faculty` and `AdminStaff` inheriting from it.
  - Virtual `Describe()` and `Validate()` are overridden in each subclass and reuse the base class's checks.
  - The `Email` property validates its value (encapsulation).
  - `Db` is a static utility class, so there's one connection string instead of one per form.
- **Security:**
  - Passwords are salted and hashed with SHA-256.
  - Every query uses `@parameters`, so SQL injection doesn't work.
  - Menus are shown by role.
  - Students and faculty only ever query rows belonging to their own `PersonId`.
  - Logins and changes are written to `audit_log`.
- **Data integrity:**
  - Foreign keys use `ON DELETE RESTRICT`, so deleting a course that has enrolled students is refused with a friendly message. Untick *Active* to retire the course instead.
  - CHECK constraints guard scores, credits and amounts.
- **Scalability:** all foreign keys are indexed, and reports are SQL views computed by MySQL, not loops in C++.
