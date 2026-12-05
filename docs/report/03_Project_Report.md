# UARMS: Project Report

CS313 Intermediate Computer Programming, semester project.

## 1. What was built

UARMS is a C++17 console application for Windows (built with Visual Studio and CMake) backed by a MySQL 8 database. It replaces a paper student record system with:

- records for students, lecturers and registry staff, captured from the admission and academic staff application forms;
- the academic catalogue: departments, programmes and their curricula, courses, semesters and course offerings;
- course registration with seat limits and an add/drop window;
- grading by the lecturer who teaches the course, with letter grades derived automatically;
- fee billing and payments;
- reports: transcripts, the graduating list with degree class, fee balances and class lists, each exportable to `.txt` or `.csv`;
- logins with three roles, and an audit log of sensitive actions.

Create, read, update and delete are available for every entity in the brief: students, faculty, admin staff, user accounts, departments, programmes, programme curricula, courses, semesters, course offerings, enrolments, grades, fee items and fee payments.

### Deliverables in this folder

| Item | Location |
|---|---|
| UML use case and class diagrams (PDF) | `docs/uml/UARMS_UML_Diagrams.pdf` (editable: `UARMS_UML.drawio`) |
| UML document with written explanation of relationships | `docs/report/01_UML_Design.pdf` |
| System description (user interactions) | `docs/report/02_System_Description.pdf` |
| Database (ER) diagram | `docs/database/UARMS_ER_Diagram.pdf` (editable: `.drawio`) |
| SQL to recreate the database | `database/schema.sql` + `database/seed.sql` |
| Full backup of the database | `database/uarms_backup.sql` |
| Optional least-privilege MySQL user | `database/users.sql` |
| C++ source code | `src/`, built with `CMakeLists.txt` |
| This report | `docs/report/03_Project_Report.pdf` |

## 2. Design in brief

The code is split into four layers, and each layer only talks to the one below it.

| Layer | Folder | Job |
|---|---|---|
| UI | `src/ui` | Menus and screens; reads input, prints tables, catches errors |
| Services | `src/services`, `src/reports` | Business rules and access control: who may do what, and when |
| Repositories | `src/repositories` | One class per table; all SQL lives here |
| Infrastructure | `src/db`, `src/core` | MySQL connection, transactions, config, text tables |

`src/models` holds the data classes that move between the layers. The UML document explains the class relationships; this report concentrates on the problems met along the way and how they were handled.

The database has 18 tables, 4 views and 4 triggers. Its layout follows the class design: one `persons` table with `students`, `faculty` and `admin_staff` subtype tables sharing its primary key, which is how the `Person` inheritance hierarchy is stored.

## 3. The brief's constraints and challenges

### Scalability: 10,000+ students

- **Indexes.** Every foreign key is indexed, as are the columns used for lookups: `student_number`, `staff_number`, `email`, `username` (all UNIQUE), `students.status`, the person name pair `(last_name, first_name)`, and `audit_log.logged_at`. Finding a student by number is an index lookup regardless of how many students there are.
- **Paging.** The student, faculty and staff lists load 20 rows at a time (`PersonRepository::findPage` with `LIMIT ... OFFSET`). Search returns at most 50 matches. The application never loads the full student table into memory.
- **Work done in SQL.** GPA, CGPA, the graduating list and fee balances are computed by MySQL views (`v_transcript`, `v_student_cgpa`, `v_graduating_list`, `v_fee_balance`) rather than by fetching rows and looping in C++.
- **InnoDB** gives row-level locking, so registrations for different courses do not block each other.

**What would need work at a much larger scale.** `v_fee_balance` cross-joins students and semesters and computes sums per row; filtering it by one semester is fine, but a full scan grows with students × semesters. Name search uses `LIKE '%text%'`, which cannot use the name index. A full-text index or a search-by-prefix rule would fix that. These were left as they are because they are correct and fast at the sample size, but they would be the first things to profile with real data.

### Security: preventing unauthorised access to grades

- **Passwords** are stored as `SHA2(salt + password, 256)` with a random 32-character salt per account, regenerated on every password change. The comparison happens inside MySQL, so the hash never travels to the client.
- **SQL injection.** All SQL takes user input only through `?` placeholders. `Database::bind` escapes each value with `mysql_real_escape_string` and quotes it. No query is built by concatenating user input.
- **Grades** can only be written by `GradeService`, which requires the Faculty role *and* that the lecturer teaches the offering the enrolment belongs to. The check runs again for every single grade, not only when the class list is opened.
- **Students' own data.** Student and faculty screens never ask for their own id: it comes from the session created at login. A student has no way to request another student's transcript or fees.
- **Audit trail.** Logins (including failed ones), logouts, password changes, grade creation, changes (with old and new score) and removal, registrations, drops, payments, and changes to people's records are written to `audit_log`.
- **Brute force.** The program exits after five failed logins in a row.
- **Least privilege in MySQL.** `database/users.sql` creates `uarms_app`, which can only SELECT, INSERT, UPDATE and DELETE in the `uarms` schema. We tested that this account runs the whole application and that `DROP TABLE` is refused.

### User roles: controlling data access for every stakeholder

Roles are stored in `user_accounts.role` (Student, Faculty, Admin). Control happens at two levels:

1. **Menus.** `Menu::forSession` builds a different menu per role, so each user only sees what they are allowed to do.
2. **Services.** Every service method takes the `Session` and checks it again (`RegistrationService::checkActor`, `GradeService::checkOwnsEnrollment`, `FeeService::requireAdmin`). A mistake in a menu therefore cannot open a hole, because the rule is enforced where the data is changed.

| Action | Student | Faculty | Admin |
|---|---|---|---|
| View own transcript and fees | yes | n/a | n/a |
| View any student's transcript | no | no | yes |
| Register / drop own courses (while open) | yes | no | yes (for any student, any time) |
| View class list | no | own classes | any class |
| Enter / change grades | no | own classes | no |
| Record payments, manage records and catalogue | no | no | yes |

Admins deliberately cannot enter grades: the person who teaches the course is accountable for its marks, and the audit log shows who did it.

### Data integrity: what happens if a course is deleted while students are enrolled?

MySQL refuses. `course_offerings.course_id` references `courses` with `ON DELETE RESTRICT`, and `enrollments.offering_id` references `course_offerings` the same way. Deleting CS313 while it has offerings returns MySQL error 1451, which the UI turns into:

> This record is still in use (for example students are enrolled, or programmes/courses belong to it), so it cannot be deleted. Deactivate or retire it instead.

The intended way to stop teaching a course is **Retire course**, which sets `is_active = 0`. A retired course disappears from registration but keeps its history, so past transcripts still show it.

The rest of the delete rules follow the same reasoning. Things that are part of something else go with it (`ON DELETE CASCADE`): deleting a person deletes their subtype row and login; deleting an enrolment deletes its grade. Optional links are cleared (`SET NULL`): removing a lecturer leaves their offerings without a lecturer rather than deleting them. Everything that is history (enrolments, payments, offerings) is protected with `RESTRICT`.

Other integrity rules in the database: CHECK constraints on scores (0 to 100), credits (> 0), fee amounts (≥ 0) and payments (> 0), semester dates (end after start), UNIQUE keys on codes and numbers, and one enrolment row per student per offering. Two pairs of triggers guard rules that must hold even if someone edits the tables directly in Workbench: grade letters are always recomputed from the score, and an offering can never hold more active enrolments than its capacity.

## 4. Challenges met during the project and how they were solved

**Saving one person into two tables.** Because a student lives in both `persons` and `students`, saving can fail halfway: the `persons` insert succeeds, then the student number turns out to be a duplicate. Without a transaction that leaves an orphan `persons` row with no student attached. We added an RAII `Transaction` class that starts a transaction in its constructor and rolls back in its destructor unless `commit()` was called. `PersonRepository::create` and `update` use it, so an exception anywhere in the middle undoes the whole save automatically. The same class is used for grading, registration and payments.

**Writing the same CRUD three times.** Students, faculty and admin staff need nearly identical code: insert into `persons`, insert the subtype row, select with a join, search, page, delete. Three copies would mean three places to fix every bug. We wrote it once in the class template `PersonRepository<T>` and left only the subtype-specific SQL to three small subclasses. The admin screens got the same treatment with `PersonScreen<T>`.

**Two students taking the last seat.** Counting enrolments and then inserting is a race: two registrations can both see 59 of 60 seats taken. `RegistrationService` reads the offering with `SELECT ... FOR UPDATE` inside a transaction, so the second registration waits until the first commits and then sees the true count. The capacity trigger is a second guard.

**Gaps in the grade scale.** Bands are stored as ranges such as 75.00 to 79.99 and 80.00 to 89.99. A score like 79.995 falls in neither. We round scores to two decimals on entry, and both the C++ (`Grade::bandFor`) and the trigger pick the *highest band whose minimum the score reaches*, which has no gaps.

**Degree class for CGPA values between bands.** The same gap problem exists for CGPA (3.59 to 3.60). `v_student_cgpa` rounds the CGPA to two decimals before it is matched against `degree_classes`, so every CGPA lands in exactly one class.

**Re-registering after a drop.** The table allows one row per (student, offering), so a student who dropped a course and wanted it back hit a duplicate-key error. Instead of deleting dropped rows (which would lose history), the service re-activates the existing row, and the capacity trigger was extended to cover that update.

**Keeping the console from crashing.** A console program has two easy ways to fail: text typed where a number is expected, and input that ends (Ctrl+Z, or the end of a piped test script), which can make a prompt loop forever. Every prompt loops until it gets valid input; end of input raises a dedicated `EndOfInput` exception that `main()` catches to exit cleanly. All other errors are caught in one place, `ui::guarded()`, and MySQL error codes are translated into advice a registry clerk can act on.

**Local setup differences.** MySQL can come from the MySQL Installer, XAMPP or Ampps, each in a different folder. `CMakeLists.txt` searches the usual install folders, and copies `libmysql.dll` (plus the OpenSSL DLLs it needs) next to the executable. Database passwords live in `config/db.ini`, which git ignores, so nobody's password ends up in the repository. One surprise: Ampps's `my.ini` sets a `[client] password`, which overrides the `MYSQL_PWD` environment variable in the `mysql` command-line tool. We found this while testing; passing `--password` explicitly works around it.

## 5. Testing

The application was built with `/W4` (all warnings) and compiles with no warnings. It was tested end to end against MySQL 8.0.46 using scripted input for each role. Among the cases checked:

- student: transcript with semester GPAs, CGPA and degree class; export to `.txt`; registering for an open course; registering twice for the same course (refused); a non-existent offering id (refused); dropping a course; viewing fees;
- faculty: listing own offerings; grading a whole class with letters assigned automatically (88 → A, 55.5 → D+); opening another lecturer's class (access denied);
- admin: adding a student with an invalid date and an invalid email (both re-prompted, then accepted), auto-generated student number, login creation; deleting a course with enrolments (refused with the friendly message); recording a payment; graduating list exported as CSV; audit log showing all of the above;
- database: changing a score directly in SQL recalculates the letter; inserting an enrolment into a full offering is refused by the trigger; the backup script restores into an empty server and the views return the same results; the `uarms_app` account can run the application but cannot drop tables.

## 6. Limitations and possible improvements

- SHA-256 is fast, which makes offline guessing of stolen hashes cheaper than with a deliberately slow algorithm such as bcrypt or Argon2. Those need an extra library; with more time we would add one.
- `Database::bind` escapes values rather than using the MySQL prepared statement API. Escaping with `mysql_real_escape_string` on a connection with a known character set is safe against injection, but prepared statements would be the cleaner choice.
- The interface is a console application. The layering means a Windows GUI could replace `src/ui` while keeping the services and repositories unchanged.
- The app keeps one database connection, which suits a single desktop user. A multi-user deployment would want a connection pool or a server process.
