# Project plan and task board

**Deadline: Sunday 6 December 2026.** Presentations 8–11 Dec.
Put your name next to a task before you start it, and tick it when it's merged into `main`.

## Grading weights (from the brief)

| Deliverable | Weight |
|---|---|
| UML use-case and class diagrams | 20% |
| Database (ER) diagram | 10% |
| Working MySQL database | 20% |
| C++ app showing deep OOP | 40% |
| Code readability and documentation | 10% |

## Already done (scaffold)

- [x] Repo, Visual C++ Windows Forms solution in the AshesiMIS lab format (`UARMS.slnx`), MySql.Data in `lib/`
- [x] `database/schema.sql`: 18 tables, FKs, CHECK constraints, 4 report views
- [x] `database/seed.sql`: sample departments, programmes, people, courses, grades, fees
- [x] `Db` class: one connection string from `config/db.ini`, `Fill` / `Execute` / `Scalar` / `Audit`, friendly errors
- [x] `Person` (abstract) → `Student` / `Faculty` / `AdminStaff` with virtual `Describe()` / `Validate()`
- [x] `frmLogin` (salted SHA-256) and `frmMain` (MDI, menus shown by role, Log Out)
- [x] CRUD forms: `frmDepartment`, `frmProgrammes`, `frmCourses`
- [x] Reports: `frmTranscript` (CGPA + class), `frmGraduatingList`, `frmMyCourses` (+ class lists), `frmFees`, all exportable to CSV

## To do: forms (menu items currently say "not available yet")

| Task | Owner | Status |
|---|---|---|
| `frmStudents`: Administration → Register Students (insert `persons` + `students`, use `Student` class + `Validate()`) | | ☐ |
| `frmFaculty`: Administration → Register Faculty (`persons` + `faculty`, use `Faculty` class) | | ☐ |
| `frmUsers`: Administration → Admin Staff & Users (create logins: salt + `SHA2(CONCAT(salt, password), 256)`) | | ☐ |
| `frmSemesters`: System Setup → Semesters & Course Offerings (open registration, assign lecturers) | | ☐ |
| `frmRegisterCourses`: Student → Register Courses (check `registration_open`, capacity, duplicates) | | ☐ |
| `frmEnterGrades`: Faculty → Enter Grades (score → letter via `grade_scale`, only own offerings, `Db::Audit`) | | ☐ |
| `frmFeePayments`: Administration → Fee Payments | | ☐ |
| Polish: input validation, comments on every form | | ☐ |

## To do: documents

| Task | Owner | Status |
|---|---|---|
| Use-case diagram (Admin, Faculty, Student actors) in draw.io → `docs/uml/` | | ☐ |
| Class diagram (Person/Student/Faculty/AdminStaff, User, Db, the forms) → `docs/uml/` | | ☐ |
| Written explanation of class relationships | | ☐ |
| System description: how admin captures a student, how a student registers, how faculty grade, how admin generates transcripts | | ☐ |
| ER diagram (MySQL Workbench → *Database → Reverse Engineer*) → `docs/database/` | | ☐ |
| Final report: challenges and solutions (scalability, security, roles, integrity; see below) | | ☐ |
| Package submission folder (index number), zip, upload | | ☐ |
| Presentation slides and demo script | | ☐ |

## Answers to the brief's "constraints and challenges" (for the report)

- **Scalability (10,000+ students):** indexed FKs and lookup columns; reports run as SQL views/aggregates in MySQL, not loops in C++; InnoDB.
- **Security:** salted SHA-256 passwords; parameterised queries; menus per role; students and faculty restricted to their own rows via the session's `personId`; `audit_log` for logins and grade changes.
- **User roles:** `user_accounts.role` (Student / Faculty / Admin) → `frmMain` shows only that role's menus; forms filter by the logged-in `PersonId`.
- **Data integrity:** `ON DELETE RESTRICT` on courses, offerings, enrolments and programmes, so deleting a course with enrolled students is refused by MySQL. The app shows the error and suggests deactivating instead (`is_active = 0`). CHECK constraints guard scores, credits and amounts.
