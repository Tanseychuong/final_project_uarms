/**
 * @file FacultyMenu.cpp
 * @brief What a lecturer can do: see their classes, class lists, enter grades,
 *        assign students to courses and (heads of department) approve them.
 *
 * Every action goes through GradeService / ApprovalService, which check that
 * the lecturer teaches the offering or heads the department. The ids typed
 * here are never trusted on their own.
 */
#include "core/Errors.h"
#include "core/TextTable.h"
#include "reports/Reports.h"
#include "repositories/FacultyRepository.h"
#include "services/ApprovalService.h"
#include "services/GradeService.h"
#include "ui/ConsoleIO.h"
#include "ui/Menus.h"

#include <iostream>

namespace uarms
{

std::vector<MenuItem> FacultyMenu::mainItems()
{
    std::vector<MenuItem> items{
        {"My profile", [this] { myProfile(); }},
        {"My course offerings", [this] { myCourses(); }},
        {"Class list (view / export)", [this] { classList(); }},
        {"Enter or update grades", [this] { enterGrades(); }},
        {"Remove a grade entered by mistake", [this] { removeGrade(); }},
        {"Assign a student to courses (sent to the head of department)", [this] { assignCourses(); }},
        {"Courses I have assigned (status / withdraw)", [this] { myAssignments(); }},
    };
    // Only heads of department see the approval screen.
    std::string depts;
    for (const auto& d : ApprovalService(db_).departmentsHeadedBy(session_))
        depts += (depts.empty() ? "" : ", ") + d.code;
    if (!depts.empty())
        items.push_back({"Head of " + depts + ": approve / reject course assignments", [this] { reviewApprovals(); }});
    return items;
}

namespace
{
void printApprovals(const std::vector<CourseApproval>& list, bool showStudent)
{
    std::vector<std::string> headers{"ID"};
    if (showStudent)
        headers.insert(headers.end(), {"Student No.", "Student"});
    headers.insert(headers.end(), {"Course", "Title", "Semester", "Status", "Assigned by", "Decided by", "Remarks"});
    TextTable t(headers);
    for (const auto& a : list)
    {
        std::vector<std::string> row{std::to_string(a.id)};
        if (showStudent)
            row.insert(row.end(), {a.studentNumber, a.studentName});
        row.insert(row.end(), {a.courseCode, a.courseTitle, a.semesterLabel, a.status, a.assignedByName,
                               a.reviewedByName, a.remarks});
        t.addRow(std::move(row));
    }
    t.print(std::cout);
}
} // namespace

void FacultyMenu::assignCourses()
{
    io::printHeader("ASSIGN A STUDENT TO COURSES");
    auto student = ui::pickStudent(db_);
    if (!student)
        return;
    ApprovalService svc(db_);
    std::cout << '\n' << student->getStudentNumber() << "  " << student->getFullName() << "  ("
              << student->getProgrammeCode() << ", " << student->getStatus() << ")\n";
    std::cout << "Courses already assigned to this student:\n";
    printApprovals(svc.forStudent(session_, student->getId()), false);

    std::cout << "\nWhich semester?\n";
    const unsigned int semesterId = ui::pickSemester(db_, "Semester id (Enter = cancel): ");
    if (!semesterId)
        return;
    while (true)
    {
        std::cout << "\nCourses offered that semester:\n";
        const unsigned int offeringId = ui::pickOffering(db_, semesterId, "Offering id to assign (Enter = done): ");
        if (!offeringId)
            return;
        ui::guarded([&] {
            const std::string note = io::readLine("Note for the head of department (optional): ",
                                                  "e.g. core course for year 3");
            const unsigned int id = svc.assign(session_, student->getId(), offeringId, note);
            io::printSuccess("Request #" + std::to_string(id) +
                             " sent. The head of department must approve it before the student can register.");
        });
    }
}

void FacultyMenu::myAssignments()
{
    ApprovalService svc(db_);
    ui::runMenuLoop(
        "COURSES I HAVE ASSIGNED",
        {
            {"Withdraw a pending request",
             [&] {
                 const unsigned int id = io::readId("Request id (Enter = cancel): ");
                 if (id && io::confirm("Withdraw request " + std::to_string(id) + "?"))
                 {
                     svc.withdraw(session_, id);
                     io::printSuccess("Withdrawn.");
                 }
             }},
        },
        "Back", [&] { printApprovals(svc.assignedByMe(session_), true); });
}

void FacultyMenu::reviewApprovals()
{
    ApprovalService svc(db_);
    while (true)
    {
        io::printHeader("COURSE APPROVALS WAITING FOR YOU");
        const auto pending = svc.pendingForMe(session_);
        if (pending.empty())
        {
            std::cout << "  Nothing is waiting for your approval.\n";
            io::pause();
            return;
        }
        printApprovals(pending, true);
        std::cout << "\n  Type a request id to decide on it, A to approve all " << pending.size()
                  << " listed, or press Enter to go back.\n";
        const std::string in = io::readLine("Request id: ", "id, A = approve all, Enter = back");
        if (in.empty())
            return;
        ui::guarded([&] {
            if (in == "A" || in == "a")
            {
                if (!io::confirm("Approve all " + std::to_string(pending.size()) + " requests?"))
                    return;
                for (const auto& a : pending)
                    svc.review(session_, a.id, true, "");
                io::printSuccess("Approved " + std::to_string(pending.size()) + " request(s).");
                return;
            }
            if (in.find_first_not_of("0123456789") != std::string::npos)
                throw ValidationError("Type a request id, A, or press Enter.");
            const unsigned int id = static_cast<unsigned int>(std::stoul(in));
            const std::string decision = io::readChoice("Decision: ", {"Approve", "Reject"});
            const std::string remarks =
                io::readLine("Remarks (optional): ", decision == "Reject" ? "e.g. take CS213 first" : "");
            svc.review(session_, id, decision == "Approve", remarks);
            io::printSuccess(decision == "Approve" ? "Approved." : "Rejected.");
        });
    }
}

void FacultyMenu::myProfile()
{
    if (auto me = FacultyRepository(db_).findById(session_.personId))
    {
        std::cout << '\n';
        me->display(std::cout);
    }
    io::pause();
}

void FacultyMenu::myCourses()
{
    TextTable t({"ID", "Course", "Title", "Semester", "Sec", "Enrolled"});
    for (const auto& o : GradeService(db_).myOfferings(session_))
        t.addRow({std::to_string(o.id), o.courseCode, o.courseTitle, o.semesterLabel, o.section,
                  std::to_string(o.enrolledCount) + "/" + std::to_string(o.capacity)});
    io::printHeader("MY COURSES");
    t.print(std::cout);
    io::pause();
}

unsigned int FacultyMenu::pickMyOffering()
{
    TextTable t({"ID", "Course", "Title", "Semester", "Sec", "Enrolled"});
    for (const auto& o : GradeService(db_).myOfferings(session_))
        t.addRow({std::to_string(o.id), o.courseCode, o.courseTitle, o.semesterLabel, o.section,
                  std::to_string(o.enrolledCount)});
    t.print(std::cout);
    return io::readId("Offering id (Enter = cancel): ");
}

void FacultyMenu::classList()
{
    const unsigned int id = pickMyOffering();
    if (!id)
        return;
    GradeService(db_).classList(session_, id); // access check before showing anything
    ClassListReport r(db_, id);
    ui::showReport(r);
}

void FacultyMenu::enterGrades()
{
    const unsigned int offeringId = pickMyOffering();
    if (!offeringId)
        return;
    GradeService svc(db_);
    auto roster = svc.classList(session_, offeringId); // throws if not this lecturer's class

    io::printHeader("ENTER GRADES");
    io::printTable(roster, {"enrollment_id", "student_number", "student_name", "status", "score", "letter"});
    std::cout << "\n 1. Grade every student in turn (Enter skips a student)\n"
              << " 2. Grade one student by enrollment id\n";
    const int mode = io::readInt("Choice: ", 1, 2);

    auto gradeOne = [&](unsigned int enrollmentId, const std::string& label, const std::string& current) {
        const std::string prompt = "  " + label + " score: ";
        while (true)
        {
            // The current score is the placeholder: typing replaces it, Enter skips.
            const std::string in = io::readLine(prompt, current.empty() ? "0-100" : current);
            if (in.empty())
                return;
            try
            {
                const Grade g = svc.recordGrade(session_, enrollmentId, std::stod(in));
                io::printSuccess(TextTable::fixed(g.getScore()) + " -> " + g.getLetter());
                return;
            }
            catch (const std::invalid_argument&)
            {
                io::printError("Type a number, or press Enter to skip.");
            }
            catch (const ValidationError& e)
            {
                io::printError(e.what());
            }
        }
    };

    if (mode == 1)
    {
        for (const auto& row : roster)
            ui::guarded([&] {
                gradeOne(colUInt(row, "enrollment_id"),
                         colText(row, "student_number") + " " + colText(row, "student_name"), colText(row, "score"));
            });
    }
    else if (const unsigned int id = io::readId("Enrollment id: "))
    {
        gradeOne(id, "Enrollment " + std::to_string(id), "");
    }
}

void FacultyMenu::removeGrade()
{
    const unsigned int offeringId = pickMyOffering();
    if (!offeringId)
        return;
    io::printTable(GradeService(db_).classList(session_, offeringId),
                   {"enrollment_id", "student_number", "student_name", "score", "letter"});
    const unsigned int id = io::readId("Enrollment id whose grade to remove: ");
    if (id && io::confirm("Remove this grade?"))
    {
        GradeService(db_).removeGrade(session_, id);
        io::printSuccess("Grade removed; the student is back to 'Registered'.");
    }
}

} // namespace uarms
