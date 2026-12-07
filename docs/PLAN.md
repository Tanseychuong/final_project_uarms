# Project plan and task board

**Deadline: Monday 7 December 2026.** Presentations 8–11 Dec.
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

- [x] Repo, build system (CMake + MySQL C API), coding conventions
- [x] `database/schema.sql`: 18 tables, FKs, CHECK constraints, 4 report views
- [x] `database/seed.sql`: sample departments, programmes, people, courses, grades, fees
- [x] `Database` wrapper (parameterised queries, transactions)
- [x] `Person` → `Student` / `Faculty` / `AdminStaff` hierarchy
- [x] `Repository<T>` interface + `DepartmentRepository` (full CRUD example)
- [x] Login with salted password hashes and role-based menus
- [x] Reports: transcript, graduating list with degree class, fee balance

## To do: C++ (CRUD for each entity)

| Task | Owner | Status |
|---|---|---|
| `StudentRepository` + Admin "Manage students" (insert into `persons` + `students` in one transaction) | | ☑ |
| `FacultyRepository` + Admin "Manage faculty" | | ☑ |
| `AdminStaffRepository` + user-account creation (salted hash) | | ☑ |
| `ProgrammeRepository` + `CourseRepository` + menu | | ☑ |
| `SemesterRepository` + `CourseOfferingRepository` + menu | | ☑ |
| Student: register for courses (check `registration_open`, capacity, duplicates) | | ☑ |
| Faculty: class list + enter/update grades (score → letter via `grade_scale`, only own offerings, audit log) | | ☑ |
| Admin: record fee payment + fee report | | ☑ |
| Export transcript / graduating list to a `.txt` or `.csv` file | | ☑ |
| Polish: input validation, friendly error messages, doc comments everywhere | | ☑ |

## To do: documents

| Task | Owner | Status |
|---|---|---|
| Use-case diagram (Admin, Faculty, Student actors) in draw.io → `docs/uml/` | | ☑ |
| Class diagram (match `src/models`, `repositories`, `services`, `ui`) → `docs/uml/` | | ☑ |
| Written explanation of class relationships | | ☑ |
| System description: how admin captures a student, how a student registers, how faculty grade, how admin generates transcripts | | ☑ |
| ER diagram → `docs/database/UARMS_ER_Diagram.pdf` | | ☑ |
| Final report: challenges and solutions (scalability, security, roles, integrity; see below) | | ☑ |
| Package submission folder (index number), zip, upload (`tools/package_submission.ps1` builds it; upload is manual) | | ☐ |
| Presentation slides and demo script | | ☐ |

## Answers to the brief's "constraints and challenges" (for the report)

- **Scalability (10,000+ students):** indexed FKs and lookup columns; reports run as SQL views/aggregates in MySQL, not loops in C++; InnoDB.
- **Security:** salted SHA-256 passwords; parameterised queries; menus per role; students and faculty restricted to their own rows via the session's `personId`; `audit_log` for logins and grade changes.
- **User roles:** `user_accounts.role` (Student / Faculty / Admin) → `Menu::forSession()` picks the menu; each service checks the role before acting.
- **Data integrity:** `ON DELETE RESTRICT` on courses, offerings, enrolments and programmes, so deleting a course with enrolled students is refused by MySQL. The app shows the error and suggests deactivating instead (`is_active = 0`). CHECK constraints guard scores, credits and amounts.
