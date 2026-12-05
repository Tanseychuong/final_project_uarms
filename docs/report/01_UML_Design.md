# UARMS: UML Design Document

CS313 Intermediate Computer Programming, semester project, Part 1.

This document covers the use cases and classes of the University Academic Record Management System (UARMS) and explains how the classes relate to each other. The diagrams were drawn in draw.io. The editable source is `docs/uml/UARMS_UML.drawio`, and `docs/uml/UARMS_UML_Diagrams.pdf` holds all four diagrams.

## 1. Users of the system

Three kinds of people use UARMS, and each logs in with its own role.

| Actor | Who they are | What they need from the system |
|---|---|---|
| **Admin / Registry staff** | Registry clerks and the registrar | Capture student and staff records from the application forms, maintain the catalogue (departments, programmes, courses, semesters, offerings), record fee payments, produce transcripts and the graduating list |
| **Faculty member** | Lecturers | See the classes they teach, view class lists, enter and correct grades |
| **Student** | Admitted students | Register for semester courses, follow their results and CGPA, check fee balances |

Every actor can log in and change their own password. Students and faculty only ever see data tied to their own `personId`, which comes from the login session, not from anything they type.

## 2. Use case diagrams

The use cases are split over two diagrams so the lines stay readable: one for Students and Faculty, one for Admin staff. Yellow use cases are shared by all roles; grey italic ones are included in, or extend, other use cases.

![Student and Faculty use cases](../uml/png/use_case_student_faculty.png)

![Admin use cases](../uml/png/use_case_admin.png)

### Notes on the include and extend relationships

- **Register for semester courses** «include» **Check registration rules**. Registration always runs the same checks: the semester's registration window is open, the course is still active, a seat is free, the student is not already in another section of the same course, and the student has not already passed it. Admin registration on a student's behalf includes the same check, because it calls the same `RegistrationService::registerCourse`.
- **Enter / update grades** «include» **Verify lecturer teaches the course** and **Derive letter grade from grade scale**. A lecturer never types a letter grade. The score is entered and the letter is looked up from the `grade_scale` table.
- Logins, grade changes, payments and changes to people's records «include» **Record entry in audit log**.
- **Export report to TXT / CSV** «extend» the report use cases. Exporting is optional: the report is always shown on screen and the user may then save it.
- Deleting a department, programme, course or offering «include» **Refuse delete if still referenced**. This is the answer to the brief's question about deleting a course while students are enrolled; see the project report.

### Main use case descriptions

**UC-01 Capture student record (Admin).** The clerk opens *Students → Add new* and copies the admission application form into the system: name, date of birth, gender, nationality, contact details, previous school, guardian name and phone, admission year and programme. The system suggests the next free student number for the admission year (for example `2026-0004`), validates the record, then writes the `persons` row and the `students` row in one transaction. The clerk may then create the student's login.

**UC-02 Register for semester courses (Student).** The student opens *Register for semester courses*. The system lists only offerings in semesters whose registration is open, for active courses the student is not already taking, with the seats left. The student enters an offering id; the system checks the rules listed above, locks the offering row while counting seats, inserts the enrolment and records the action in the audit log.

**UC-03 Enter grades (Faculty).** The lecturer picks one of *their own* offerings, sees the class list, and either works through the list entering scores or grades one enrolment by id. Each score is checked to be between 0 and 100, converted to a letter, saved, and the enrolment is marked *Completed*. Changing an existing grade records the old and new score in the audit log.

**UC-04 Generate transcript (Admin or Student).** The admin finds a student by number or name; a student simply chooses *My transcript*. The report groups graded courses by semester, prints each semester's GPA, then the total credits, the CGPA and the degree class (or the current standing if the student has not yet completed the required credits). It can be saved as a text file or a CSV file.

**UC-05 Generate graduating list (Admin).** The report lists every Active or Graduated student who has completed the credits their programme requires, with name, programme, CGPA and degree class (First Class, Second Class Upper, Second Class Lower, Third Class, Pass), ordered by class and CGPA. It can cover all programmes or one.

**UC-06 Record fee payment (Admin).** The clerk finds the student, sees billed / paid / balance for each semester, then enters the semester, amount, method (Cash, Bank, MobileMoney, Card, Scholarship) and receipt reference. The payment is stamped with the clerk who recorded it.

## 3. Class diagrams

There are two class diagrams. The first shows the **domain model**: the classes that represent the university's records (`src/models`). The second shows the **application architecture**: how data gets from MySQL to the screen (repositories, services, reports and menus).

### 3.1 Domain model

![Domain model class diagram](../uml/png/class_domain.png)

The attributes of `Student`, `Faculty` and `AdminStaff` come from the two application forms named in the brief. Shared personal details (names, date of birth, gender, nationality, email, phone, address) sit in `Person`. The admission form adds the student number, programme, admission and expected graduation year, previous school and guardian details. The academic staff form adds staff number, department, academic rank, highest qualification, specialisation and hire date.

### 3.2 Application architecture

![Application architecture class diagram](../uml/png/class_architecture.png)

## 4. Explanation of the relationships

### Inheritance (generalisation)

**Student, Faculty and AdminStaff inherit from Person.** `Person` is abstract: it declares `getRole()` as a pure virtual function, so a plain `Person` can never be created. Each subclass overrides `getRole()`, `display()` and `validate()`. `display()` and `validate()` in the subclasses call the base-class version first and then add their own fields or checks, so the shared part is written once. Code that only needs a person's general details, such as the shared admission-form prompts in `PersonScreen::fillPersonFields(Person&)` or `operator<<`, takes a `Person&` and works for all three.

The database mirrors this with a *class-table inheritance* layout. `persons` holds the shared columns plus a `person_type` discriminator, and `students`, `faculty` and `admin_staff` each hold the extra columns, using the same `person_id` as both primary key and foreign key. That is why the ER diagram shows a one-to-zero-or-one link from each subtype table to `persons`.

Inheritance is also used outside the domain model:

- `PersonRepository<T>` implements `Repository<T>`, and `StudentRepository`, `FacultyRepository` and `AdminStaffRepository` extend `PersonRepository`. The base template writes `create`, `update`, `remove`, `findPage` and `search` once; the subclasses only supply the SQL for their own table (Template Method pattern).
- `TranscriptReport`, `GraduatingListReport`, `FeeBalanceReport` and `ClassListReport` extend the abstract `Report`. `Report::generate()` does the shared work (timestamp, clearing old output) and calls the subclass's `build()`.
- `AdminMenu`, `FacultyMenu` and `StudentMenu` extend the abstract `Menu`; `Menu::forSession()` is a factory that returns the right one for the logged-in role, so `main()` calls `run()` without knowing which menu it holds.
- `StudentScreen`, `FacultyScreen` and `AdminStaffScreen` extend the class template `PersonScreen<T>`, which supplies list / search / view / add / edit / delete / create-login for any kind of person.
- `ValidationError` and `AccessDeniedError` extend `std::runtime_error`, so the UI can catch them separately and show the right message.

### Associations and multiplicities

| Relationship | Multiplicity | Meaning and how it is stored |
|---|---|---|
| Department offers Programme | 1 to 0..* | Every programme belongs to exactly one department (`programmes.department_id`, NOT NULL) |
| Department employs Faculty | 1 to 0..* | A lecturer has one home department (`faculty.department_id`) |
| Department owns Course | 1 to 0..* | `courses.department_id` |
| Programme admits Student | 1 to 0..* | A student is admitted into exactly one programme (`students.programme_id`) |
| Programme curriculum Course | 0..* to 0..* | Many-to-many, resolved by the `programme_courses` table, which also stores whether the course is core or elective and the recommended year |
| Course is taught as CourseOffering | 1 to 0..* | One course is offered many times, in different semesters or sections |
| Semester has CourseOffering | 1 to 0..* | `course_offerings.semester_id` |
| Faculty teaches CourseOffering | 0..1 to 0..* | An offering may not have a lecturer yet (`faculty_id` is nullable, `ON DELETE SET NULL`) |
| Student registers in Enrollment | 1 to 0..* | `enrollments.student_id` |
| CourseOffering has Enrollment | 1 to 0..* | `enrollments.offering_id`; the pair (student, offering) is unique |
| Student pays FeePayment | 1 to 0..* | `fee_payments.student_id` |
| Semester bills FeeItem | 1 to 0..* | A fee item applies to one semester and either one programme or all programmes |
| Person has UserAccount | 1 to 0..1 | Not every person needs a login; a person never has two (`user_accounts.person_id` is UNIQUE) |

`Enrollment` is the association class between `Student` and `CourseOffering`: it carries the data that belongs to the pairing itself (status and registration date) and is what a grade hangs off.

### Composition

- **Enrollment ◆ Grade (1 to 0..1).** A grade only exists for an enrolment and makes no sense without it. In the database `grades.enrollment_id` is UNIQUE and `ON DELETE CASCADE`.
- **Transcript ◆ TranscriptEntry (1 to 0..*).** A `Transcript` object owns its entries in a `std::vector` and computes semester GPA and CGPA from them. The entries are created for that transcript and are destroyed with it.
- **Report ◆ TextTable.** Every report owns the table it fills in `build()` and later prints or exports.

### Dependencies

- `Grade` uses `GradeBand` in the static `bandFor()` to turn a score into a letter.
- `Person` uses the `Role` enumeration in `getRole()`.
- The services depend on the repositories: `RegistrationService` uses `CourseOfferingRepository` and `EnrollmentRepository`, `GradeService` uses `GradeRepository`, and so on. The menus depend on the services, never on SQL directly.
- Every repository holds a reference to the single `Database` object (`Repository<T>::db_`). `Database` owns the MySQL connection (RAII: opened in the constructor, closed in the destructor, copying disabled). `Transaction` wraps it so that a group of statements either all commit or all roll back.

## 5. OOP concepts and where they appear

| Concept | Where |
|---|---|
| Abstraction | `Person`, `Repository<T>`, `Report`, `Menu` are abstract; callers use them through base-class references |
| Encapsulation | Person subclasses and `Grade` keep fields private and validate in setters (`Person::setEmail`, `Grade::setScore`) |
| Inheritance | Person hierarchy, repository hierarchy, report hierarchy, menu and screen hierarchies, exception classes |
| Polymorphism (run time) | `display()`, `validate()`, `getRole()`, `Report::build()`, `Menu::mainItems()`, `PersonScreen::fillDetails()` |
| Templates (compile-time polymorphism) | `Repository<T>`, `PersonRepository<T>` (with a `static_assert` that `T` derives from `Person`), `PersonScreen<T>` |
| RAII | `Database` (connection), `Transaction` (rollback unless committed) |
| Operator overloading | `operator<<(std::ostream&, const Person&)` |
| Exceptions | `DatabaseError`, `ValidationError`, `AccessDeniedError`; handled once in `ui::guarded()` |
| Design patterns | Repository, Template Method (`PersonRepository`, `Report`, `Menu::run`), Factory (`Menu::forSession`) |
