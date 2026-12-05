/**
 * @file AdminAcademicMenu.cpp
 * @brief Admin screens for the academic catalogue: departments, programmes,
 *        courses and curricula, semesters, course offerings and registrations.
 */
#include "core/Errors.h"
#include "core/TextTable.h"
#include "reports/Reports.h"
#include "repositories/CourseOfferingRepository.h"
#include "repositories/CourseRepository.h"
#include "repositories/DepartmentRepository.h"
#include "repositories/ProgrammeRepository.h"
#include "repositories/SemesterRepository.h"
#include "services/AuditService.h"
#include "services/RegistrationService.h"
#include "ui/ConsoleIO.h"
#include "ui/Menus.h"

#include <iostream>

namespace uarms
{

// =============================================================================
// Departments
// =============================================================================
void AdminMenu::manageDepartments()
{
    DepartmentRepository repo(db_);
    auto show = [&] {
        TextTable t({"ID", "Code", "Name"});
        for (const auto& d : repo.findAll())
            t.addRow({std::to_string(d.id), d.code, d.name});
        t.print(std::cout);
        std::cout << '\n';
    };
    ui::runMenuLoop("DEPARTMENTS",
                    {
                        {"Add",
                         [&] {
                             Department d;
                             d.code = io::readRequired("Code (e.g. CS): ");
                             d.name = io::readRequired("Name: ");
                             io::printSuccess("Created department #" + std::to_string(repo.create(d)));
                         }},
                        {"Edit",
                         [&] {
                             auto d = repo.findById(io::readId("Department id: "));
                             if (!d)
                                 throw ValidationError("No such department.");
                             d->code = io::readWithDefault("Code: ", d->code);
                             d->name = io::readWithDefault("Name: ", d->name);
                             repo.update(*d);
                             io::printSuccess("Updated.");
                         }},
                        {"Delete",
                         [&] {
                             const unsigned int id = io::readId("Department id: ");
                             if (id && io::confirm("Delete department " + std::to_string(id) + "?"))
                                 io::printSuccess(repo.remove(id) ? "Deleted." : "No such department.");
                         }},
                    },
                    "Back", show);
}

// =============================================================================
// Programmes
// =============================================================================
void AdminMenu::manageProgrammes()
{
    ProgrammeRepository repo(db_);
    auto show = [&] {
        TextTable t({"ID", "Code", "Degree", "Name", "Years", "Credits", "Active"});
        for (const auto& p : repo.findAll())
            t.addRow({std::to_string(p.id), p.code, p.degreeType, p.name, std::to_string(p.durationYears),
                      TextTable::fixed(p.requiredCredits, 1), p.isActive ? "yes" : "no"});
        t.print(std::cout);
        std::cout << '\n';
    };
    auto form = [&](Programme& p, bool isNew) {
        std::cout << "Department:\n";
        if (const unsigned int d = ui::pickDepartment(db_, isNew ? "Department id: " : "Department id (Enter = keep): "))
            p.departmentId = d;
        p.code = isNew ? io::readRequired("Code (e.g. BSCS): ") : io::readWithDefault("Code: ", p.code);
        p.name = isNew ? io::readRequired("Name: ") : io::readWithDefault("Name: ", p.name);
        p.degreeType = io::readChoice("Degree type: ", ProgrammeRepository::degreeTypes(), p.degreeType);
        p.durationYears = io::readIntWithDefault("Duration in years: ", 1, 10, p.durationYears);
        p.requiredCredits = io::readDoubleWithDefault("Credits required to graduate: ", 1, 300, p.requiredCredits);
    };
    ui::runMenuLoop("PROGRAMMES",
                    {
                        {"Add",
                         [&] {
                             Programme p;
                             form(p, true);
                             io::printSuccess("Created programme #" + std::to_string(repo.create(p)));
                         }},
                        {"Edit",
                         [&] {
                             auto p = repo.findById(io::readId("Programme id: "));
                             if (!p)
                                 throw ValidationError("No such programme.");
                             form(*p, false);
                             repo.update(*p);
                             io::printSuccess("Updated.");
                         }},
                        {"Activate / deactivate",
                         [&] {
                             auto p = repo.findById(io::readId("Programme id: "));
                             if (!p)
                                 throw ValidationError("No such programme.");
                             p->isActive = !p->isActive;
                             repo.update(*p);
                             io::printSuccess(p->code + (p->isActive ? " is active." : " is now inactive."));
                         }},
                        {"Delete",
                         [&] {
                             const unsigned int id = io::readId("Programme id: ");
                             if (id && io::confirm("Delete programme " + std::to_string(id) + "?"))
                                 io::printSuccess(repo.remove(id) ? "Deleted." : "No such programme.");
                         }},
                    },
                    "Back", show);
}

// =============================================================================
// Courses and curricula
// =============================================================================
void AdminMenu::manageCourses()
{
    CourseRepository repo(db_);
    auto show = [&] {
        TextTable t({"ID", "Code", "Title", "Credits", "Dept", "Active"});
        for (const auto& c : repo.findAll())
            t.addRow({std::to_string(c.id), c.code, c.title, TextTable::fixed(c.credits, 1),
                      std::to_string(c.departmentId), c.isActive ? "yes" : "RETIRED"});
        t.print(std::cout);
        std::cout << '\n';
    };
    auto form = [&](Course& c, bool isNew) {
        c.code = isNew ? io::readRequired("Code (e.g. CS313): ") : io::readWithDefault("Code: ", c.code);
        c.title = isNew ? io::readRequired("Title: ") : io::readWithDefault("Title: ", c.title);
        c.credits = io::readDoubleWithDefault("Credits: ", 0.5, 10, c.credits);
        std::cout << "Department:\n";
        if (const unsigned int d = ui::pickDepartment(db_, isNew ? "Department id: " : "Department id (Enter = keep): "))
            c.departmentId = d;
        c.description = io::readWithDefault("Description: ", c.description);
    };
    auto findOrThrow = [&] {
        auto c = repo.findById(io::readId("Course id: "));
        if (!c)
            throw ValidationError("No such course.");
        return *c;
    };

    ui::runMenuLoop(
        "COURSES AND CURRICULA",
        {
            {"Add course",
             [&] {
                 Course c;
                 form(c, true);
                 io::printSuccess("Created course #" + std::to_string(repo.create(c)));
             }},
            {"Edit course",
             [&] {
                 Course c = findOrThrow();
                 form(c, false);
                 repo.update(c);
                 io::printSuccess("Updated.");
             }},
            {"Retire / reactivate course (keeps history)",
             [&] {
                 Course c = findOrThrow();
                 repo.setActive(c.id, !c.isActive);
                 AuditService(db_).log(session_.userId, "UPDATE", "courses", std::to_string(c.id),
                                       c.isActive ? "retired" : "reactivated");
                 io::printSuccess(c.code + (c.isActive ? " retired." : " reactivated."));
             }},
            {"Delete course (only if never offered)",
             [&] {
                 Course c = findOrThrow();
                 if (io::confirm("Delete " + c.code + "?") && repo.remove(c.id))
                 {
                     AuditService(db_).log(session_.userId, "DELETE", "courses", std::to_string(c.id), c.code);
                     io::printSuccess("Deleted.");
                 }
             }},
            {"View a programme's curriculum",
             [&] {
                 const unsigned int p = ui::pickProgramme(db_);
                 if (p)
                     io::printTable(repo.curriculum(p),
                                    {"course_id", "code", "title", "credits", "type", "recommended_year"});
             }},
            {"Add a course to a programme's curriculum",
             [&] {
                 const unsigned int p = ui::pickProgramme(db_);
                 if (!p)
                     return;
                 const unsigned int c = io::readId("Course id: ");
                 if (!c)
                     return;
                 const bool core = io::confirm("Core course? (n = elective)");
                 const int year = io::readOptionalInt("Recommended year (1-6, Enter = none): ", 1, 6);
                 repo.addToProgramme(p, c, core, year);
                 io::printSuccess("Curriculum updated.");
             }},
            {"Remove a course from a programme's curriculum",
             [&] {
                 const unsigned int p = ui::pickProgramme(db_);
                 const unsigned int c = p ? io::readId("Course id: ") : 0;
                 if (c)
                     io::printSuccess(repo.removeFromProgramme(p, c) ? "Removed." : "That course was not listed.");
             }},
        },
        "Back", show);
}

// =============================================================================
// Semesters
// =============================================================================
void AdminMenu::manageSemesters()
{
    SemesterRepository repo(db_);
    auto show = [&] {
        TextTable t({"ID", "Year", "Term", "Start", "End", "Registration"});
        for (const auto& s : repo.findAll())
            t.addRow({std::to_string(s.id), s.academicYear, s.term, s.startDate, s.endDate,
                      s.registrationOpen ? "OPEN" : "closed"});
        t.print(std::cout);
        std::cout << '\n';
    };
    auto form = [&](Semester& s, bool isNew) {
        s.academicYear = isNew ? io::readRequired("Academic year (e.g. 2026/2027): ")
                               : io::readWithDefault("Academic year: ", s.academicYear);
        s.term = io::readChoice("Term: ", SemesterRepository::terms(), isNew ? "" : s.term);
        s.startDate = io::readDate("Start date (YYYY-MM-DD): ", !isNew, s.startDate);
        s.endDate = io::readDate("End date (YYYY-MM-DD): ", !isNew, s.endDate);
    };
    ui::runMenuLoop("SEMESTERS",
                    {
                        {"Add",
                         [&] {
                             Semester s;
                             form(s, true);
                             io::printSuccess("Created semester #" + std::to_string(repo.create(s)));
                         }},
                        {"Edit",
                         [&] {
                             auto s = repo.findById(io::readId("Semester id: "));
                             if (!s)
                                 throw ValidationError("No such semester.");
                             form(*s, false);
                             repo.update(*s);
                             io::printSuccess("Updated.");
                         }},
                        {"Open / close course registration",
                         [&] {
                             auto s = repo.findById(io::readId("Semester id: "));
                             if (!s)
                                 throw ValidationError("No such semester.");
                             repo.setRegistrationOpen(s->id, !s->registrationOpen);
                             AuditService(db_).log(session_.userId, "UPDATE", "semesters", std::to_string(s->id),
                                                   s->registrationOpen ? "registration closed" : "registration opened");
                             io::printSuccess("Registration for " + s->label() +
                                              (s->registrationOpen ? " is now CLOSED." : " is now OPEN."));
                         }},
                        {"Delete",
                         [&] {
                             const unsigned int id = io::readId("Semester id: ");
                             if (id && io::confirm("Delete semester " + std::to_string(id) + "?"))
                                 io::printSuccess(repo.remove(id) ? "Deleted." : "No such semester.");
                         }},
                    },
                    "Back", show);
}

// =============================================================================
// Course offerings
// =============================================================================
void AdminMenu::manageOfferings()
{
    CourseOfferingRepository repo(db_);
    unsigned int semesterId = 0;
    std::cout << "Which semester?\n";
    semesterId = ui::pickSemester(db_);
    if (!semesterId)
        return;

    auto show = [&] {
        TextTable t({"ID", "Course", "Title", "Sec", "Lecturer", "Enrolled", "Capacity"});
        for (const auto& o : repo.findBySemester(semesterId))
            t.addRow({std::to_string(o.id), o.courseCode, o.courseTitle, o.section,
                      o.lecturerName.empty() ? "(none)" : o.lecturerName, std::to_string(o.enrolledCount),
                      std::to_string(o.capacity)});
        t.print(std::cout);
        std::cout << '\n';
    };
    auto findOrThrow = [&] {
        auto o = repo.findById(io::readId("Offering id: "));
        if (!o)
            throw ValidationError("No such offering.");
        return *o;
    };

    ui::runMenuLoop(
        "COURSE OFFERINGS - semester " + std::to_string(semesterId),
        {
            {"Offer a course this semester",
             [&] {
                 CourseOffering o;
                 o.semesterId = semesterId;
                 o.courseId = ui::pickCourse(db_);
                 if (!o.courseId)
                     return;
                 o.section = io::readWithDefault("Section: ", "A");
                 o.capacity = io::readIntWithDefault("Capacity: ", 1, 1000, 60);
                 std::cout << "Lecturer:\n";
                 o.facultyId = ui::pickFaculty(db_);
                 io::printSuccess("Created offering #" + std::to_string(repo.create(o)));
             }},
            {"Assign lecturer / change section or capacity",
             [&] {
                 CourseOffering o = findOrThrow();
                 std::cout << "Lecturer (current: " << (o.lecturerName.empty() ? "none" : o.lecturerName) << "):\n";
                 if (const unsigned int f = ui::pickFaculty(db_, "Lecturer id (Enter = keep): "))
                     o.facultyId = f;
                 o.section = io::readWithDefault("Section: ", o.section);
                 o.capacity = io::readIntWithDefault("Capacity: ", 1, 1000, o.capacity);
                 repo.update(o);
                 io::printSuccess("Updated.");
             }},
            {"Delete offering (only if nobody is enrolled)",
             [&] {
                 CourseOffering o = findOrThrow();
                 if (io::confirm("Delete " + o.courseCode + " section " + o.section + "?") && repo.remove(o.id))
                     io::printSuccess("Deleted.");
             }},
            {"Class list",
             [&] {
                 const unsigned int id = io::readId("Offering id: ");
                 if (!id)
                     return;
                 ClassListReport r(db_, id);
                 ui::showReport(r);
             }},
        },
        "Back", show);
}

// =============================================================================
// Registrations on behalf of a student (e.g. late registration)
// =============================================================================
void AdminMenu::manageRegistrations()
{
    auto student = ui::pickStudent(db_);
    if (!student)
        return;
    RegistrationService svc(db_);
    const unsigned int sid = student->getId();

    auto show = [&] {
        std::cout << "  " << student->getStudentNumber() << "  " << student->getFullName() << "  ("
                  << student->getStatus() << ")\n";
        TextTable t({"Enrol. ID", "Semester", "Course", "Title", "Status", "Grade"});
        for (const auto& e : svc.enrollmentsOf(session_, sid))
            t.addRow({std::to_string(e.id), e.semesterLabel, e.courseCode, e.courseTitle, e.status, e.letter});
        t.print(std::cout);
        std::cout << '\n';
    };
    ui::runMenuLoop("REGISTRATIONS - " + student->getFullName(),
                    {
                        {"Register for a course",
                         [&] {
                             TextTable t({"ID", "Course", "Title", "Semester", "Sec", "Seats left"});
                             for (const auto& o : svc.availableOfferings(session_, sid))
                                 t.addRow({std::to_string(o.id), o.courseCode, o.courseTitle, o.semesterLabel,
                                           o.section, std::to_string(o.seatsLeft())});
                             t.print(std::cout);
                             if (const unsigned int id = io::readId("Offering id: "))
                                 io::printSuccess("Registered (enrollment #" +
                                                  std::to_string(svc.registerCourse(session_, sid, id)) + ").");
                         }},
                        {"Drop a course",
                         [&] {
                             if (const unsigned int id = io::readId("Enrollment id: "))
                             {
                                 svc.dropCourse(session_, sid, id);
                                 io::printSuccess("Dropped.");
                             }
                         }},
                    },
                    "Back", show);
}

} // namespace uarms
