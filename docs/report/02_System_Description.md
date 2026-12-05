# UARMS: System Description

CS313 Intermediate Computer Programming, semester project, Part 2.

This document walks through how each kind of user works with UARMS, and traces each interaction to the classes in the UML class diagrams (`docs/uml/UARMS_UML_Diagrams.pdf`). The flows follow the same path through the layers:

```
Menu (ui)  ->  Service (rules + role checks)  ->  Repository (SQL)  ->  Database (MySQL C API)
```

The menu collects input, the service decides whether the action is allowed, the repository runs parameterised SQL, and the database enforces the last line of integrity rules (foreign keys, CHECK constraints, triggers).

## Logging in

Everyone starts at the same login prompt in `main.cpp`. The password is typed without echo (`io::readPassword`). `AuthService::login()` sends the username and password to MySQL, which compares `SHA2(salt + password, 256)` with the stored hash; the plain password is never stored. A successful login returns a `Session` holding the user id, the person id, the full name and the role, and the login is written to `audit_log`. After five failed attempts in a row the program exits.

`Menu::forSession(db, session)` then creates an `AdminMenu`, `FacultyMenu` or `StudentMenu`. Each role's menu lists only the actions that role may take. Every menu also offers *Change my password*, which needs the current password.

## How admin staff capture a student's information

1. The registry clerk chooses **Students (admission records) → Add new**. This opens a `StudentScreen`, the student version of the generic `PersonScreen<T>`.
2. `PersonScreen::fillPersonFields(Person&)` asks for the details every person has: first, middle and last name, date of birth (checked to be a real calendar date), gender, nationality, email (rejected if it is not a valid address), phone and address.
3. `StudentScreen::fillDetails()` asks for the fields from the admission form: admission year, student number, programme (picked from a list), expected graduation year, previous school, and guardian name and phone. `StudentRepository::nextStudentNumber()` proposes the next free number for that year, e.g. `2026-0001`; the clerk can accept or overwrite it.
4. `StudentRepository::create()` (inherited from `PersonRepository<Student>`) calls `Student::validate()`, opens a `Transaction`, inserts into `persons`, then inserts into `students` with the same id, and commits. If the second insert fails (say the student number is already taken) the transaction object rolls back the first insert in its destructor, so no half-saved student is left behind.
5. The clerk is asked whether to create a login now. `AuthService::createAccount()` checks the password (at least 6 characters, with a letter and a digit), generates a random 32-character salt and stores the salted hash.

The same screen lets the clerk list students a page at a time, search by name, email or number, view a full profile, edit any field (pressing Enter keeps the current value), change status (Active, Suspended, Withdrawn, Graduated) and delete. Every create, update, delete and status change is written to the audit log.

Faculty and admin staff records are captured the same way through `FacultyScreen` and `AdminStaffScreen`, using the academic staff application form fields.

## How a student registers for semester courses

Before students can register, an admin must have set up the semester (**Semesters → Add**), offered courses in it (**Course offerings → Offer a course this semester**, choosing lecturer, section and capacity) and opened registration (**Semesters → Open / close course registration**).

1. The student logs in and chooses **Register for semester courses**.
2. `RegistrationService::availableOfferings()` returns offerings from `CourseOfferingRepository::findOpenForStudent()`: only semesters with registration open, only active courses, and only offerings the student is not already in. The list shows course, credits, semester, section, lecturer and seats left.
3. The student types an offering id. `RegistrationService::registerCourse(session, studentId, offeringId)` then:
   - checks the caller is that student (or an admin), using the id from the session;
   - checks the student's status is *Active*;
   - reads the offering with `SELECT ... FOR UPDATE`, which locks it until the transaction ends, so two students cannot both take the last seat;
   - refuses if registration is closed, the course is retired, the student is already in any section of that course this semester, or has already passed it;
   - counts current enrolments against the capacity;
   - inserts the enrolment (or re-activates a previously dropped one), logs it and commits.
4. Any refusal comes back as a `ValidationError` with a plain message, e.g. *"You are already registered for CS313 this semester."*, and the student can pick another course.

A student can drop a course while registration is still open, as long as it has not been graded (**Drop a course**). The row is marked *Dropped* rather than deleted, so the history stays. Admin staff can register or drop on a student's behalf after the window has closed (**Register / drop courses for a student**); this goes through the same service and rules, apart from the add/drop window.

Two database triggers back this up. `trg_enrollments_capacity_ins` and `trg_enrollments_capacity_upd` refuse an enrolment that would push an offering over capacity even if someone bypasses the application.

## How a faculty member assigns grades

1. The lecturer logs in and chooses **Enter or update grades**. The menu lists *their own* offerings, from `GradeService::myOfferings()`, which filters on `faculty_id = session.personId`.
2. They type an offering id. `GradeService::classList()` refuses with `AccessDeniedError` unless the offering belongs to this lecturer. (Typing another lecturer's offering id gives *"Access denied: You can only view class lists for courses you teach."*)
3. The class list shows each student's enrolment id, number, name, status and any existing score. The lecturer either works down the list, entering a score for each student (Enter skips one), or grades a single enrolment by id.
4. For each score, `GradeService::recordGrade()`:
   - checks again that the enrolment belongs to one of this lecturer's offerings and has not been dropped;
   - builds a `Grade` object, whose `setScore()` rejects anything outside 0 to 100;
   - finds the letter with `Grade::bandFor(score, GradeRepository::scale())`; the lecturer never types a letter;
   - in one transaction, inserts or updates the grade, marks the enrolment *Completed*, and writes an audit entry. When a grade is changed the entry records both values, e.g. `CS313: 55.50 (D+) -> 61.00 (C)`.
5. A grade entered against the wrong student can be removed with **Remove a grade entered by mistake**; the enrolment goes back to *Registered* and the removal is logged.

Admins can view any class list but cannot enter grades. That keeps the person accountable for a grade the same as the person who teaches the course.

## How admin staff generate transcripts and the graduating list

**Transcript.** The admin chooses **Reports → Student transcript** and finds the student by number or name (`ui::pickStudent`). A `TranscriptReport` is created and passed to `ui::showReport()`, which calls `generate()` (defined once in `Report`) and then `print()`. `TranscriptReport::build()`:

- loads the student and their programme;
- reads the `v_transcript` view, sorted by academic year and term, into a `Transcript` object made of `TranscriptEntry` items;
- prints each semester's courses with credits, letter grade and grade points, followed by the semester GPA from `Transcript::semesterGpa()`;
- prints total credits against the programme's requirement, the CGPA from `Transcript::cgpa()` (credit-weighted: sum of credits × grade point, divided by total credits), the degree class looked up in `degree_classes`, and any courses still in progress.

The admin can then save the transcript as `exports/transcript_<number>.txt` or `.csv`. Students see exactly the same report from their own menu (**My transcript**), but only ever for their own id.

**Graduating list.** **Reports → Graduating list** builds a `GraduatingListReport` from the `v_graduating_list` view: every Active or Graduated student whose completed credits reach their programme's `required_credits`, with student number, name, programme, credits, CGPA and degree class, ordered from First Class down. The footer counts students per class. It can be produced for all programmes or for one, and exported in the same way.

The degree class bands are stored in the `degree_classes` table (First Class 3.60 to 4.00, Second Class Upper 3.00 to 3.59, Second Class Lower 2.50 to 2.99, Third Class 2.00 to 2.49, Pass 1.00 to 1.99), so the registry can change them without recompiling.

## Fees

Admins define what is billed with **Fees and payments → Add fee item** (a semester, a description, an amount, and either one programme or all of them). **Record a payment** shows the student's billed, paid and balance figures per semester (from `v_fee_balance`), then takes the semester, amount, method and receipt reference. `FeeService::recordPayment()` refuses anyone who is not an admin, stamps the payment with the admin's id and logs it. **Reports → Fee balances for a semester** lists every active student's billed, paid and outstanding amounts with totals. Students see their own balance and payment history under **My fees and payments**.

## Error handling the user sees

All menu actions run inside `ui::guarded()`. A broken rule shows the service's message; a database error is translated by `ui::friendlyDbError()`. For example, trying to delete course CS313 while students are enrolled produces:

> [!] This record is still in use (for example students are enrolled, or programmes/courses belong to it), so it cannot be deleted. Deactivate or retire it instead.

The application never crashes on bad input: every number, date and choice prompt repeats until it gets a valid answer.
