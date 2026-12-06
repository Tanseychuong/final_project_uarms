/**
 * @file StudentMenu.cpp
 * @brief What a student can do: view their record, see the courses their head of
 *        department approved, register for a semester, see fees.
 *
 * The student's id always comes from the session (set at login), never from
 * the keyboard, so a student can never see or change another student's data.
 */
#include "core/Errors.h"
#include "core/TextTable.h"
#include "reports/Reports.h"
#include "repositories/FeeRepository.h"
#include "repositories/SemesterRepository.h"
#include "repositories/StudentRepository.h"
#include "services/ApprovalService.h"
#include "services/FeeService.h"
#include "services/RegistrationService.h"
#include "ui/ConsoleIO.h"
#include "ui/Menus.h"

#include <algorithm>
#include <iostream>

namespace uarms
{

std::vector<MenuItem> StudentMenu::mainItems()
{
    return {
        {"My profile", [this] { myProfile(); }},
        {"My transcript (view / export)", [this] { myTranscript(); }},
        {"My approved courses (assigned by lecturers, approved by head of department)", [this] { myApprovals(); }},
        {"Register for a semester (approved courses only)", [this] { registerCourses(); }},
        {"My course registrations", [this] { myRegistrations(); }},
        {"Drop a course", [this] { dropCourse(); }},
        {"My fees and payments", [this] { feeBalance(); }},
    };
}

void StudentMenu::myProfile()
{
    if (auto me = StudentRepository(db_).findById(session_.personId))
    {
        std::cout << '\n';
        me->display(std::cout);
    }
    io::pause();
}

void StudentMenu::myTranscript()
{
    TranscriptReport r(db_, session_.personId);
    ui::showReport(r);
}

void StudentMenu::myApprovals()
{
    io::printHeader("MY COURSE APPROVALS");
    TextTable t({"Semester", "Course", "Title", "Credits", "Status", "Assigned by", "Head of dept.", "Remarks"});
    for (const auto& a : ApprovalService(db_).forStudent(session_, session_.personId))
        t.addRow({a.semesterLabel, a.courseCode, a.courseTitle, TextTable::fixed(a.credits, 1), a.status,
                  a.assignedByName, a.reviewedByName, a.remarks});
    t.print(std::cout);
    std::cout << "\n  Only Approved courses can be registered. Ask your lecturer/advisor to assign a course,\n"
                 "  then wait for the head of department to approve it.\n";
    io::pause();
}

void StudentMenu::registerCourses()
{
    RegistrationService svc(db_);

    // 1. Choose the semester (only those with registration open).
    std::vector<Semester> open;
    for (const auto& s : SemesterRepository(db_).findAll())
        if (s.registrationOpen)
            open.push_back(s);
    if (open.empty())
    {
        io::printHeader("SEMESTER REGISTRATION");
        std::cout << "  Registration is not open for any semester right now.\n";
        io::pause();
        return;
    }
    Semester semester = open.front();
    if (open.size() > 1)
    {
        io::printHeader("SEMESTER REGISTRATION");
        for (const auto& s : open)
            std::cout << "    [" << s.id << "] " << s.label() << '\n';
        const unsigned int id = io::readId("Semester id (Enter = cancel): ");
        bool found = false;
        for (const auto& s : open)
            if (s.id == id)
                semester = s, found = true;
        if (!found)
            return;
    }

    // 2. Register for approved courses in that semester.
    while (true)
    {
        io::printHeader("REGISTRATION - " + semester.label());
        std::cout << "Your courses for this semester:\n";
        TextTable mine({"Course", "Title", "Credits", "Approval", "Registered"});
        double credits = 0;
        const auto enrolments = svc.enrollmentsOf(session_, session_.personId);
        for (const auto& a : ApprovalService(db_).forStudent(session_, session_.personId, semester.id))
        {
            std::string registered = "no";
            for (const auto& e : enrolments)
                if (e.courseCode == a.courseCode && e.semesterLabel == semester.label() && e.status != "Dropped")
                {
                    registered = "YES";
                    credits += a.credits;
                }
            mine.addRow({a.courseCode, a.courseTitle, TextTable::fixed(a.credits, 1), a.status, registered});
        }
        mine.print(std::cout);
        std::cout << "  Credits registered this semester: " << TextTable::fixed(credits, 1) << "\n\n";

        auto offerings = svc.availableOfferings(session_, session_.personId, semester.id);
        if (offerings.empty())
        {
            std::cout << "  No approved courses are left to register for this semester.\n";
            io::pause();
            return;
        }
        std::cout << "Approved courses you can register for:\n";
        TextTable t({"ID", "Course", "Title", "Credits", "Sec", "Lecturer", "Seats left"});
        for (const auto& o : offerings)
            t.addRow({std::to_string(o.id), o.courseCode, o.courseTitle, TextTable::fixed(o.credits, 1), o.section,
                      o.lecturerName, std::to_string(o.seatsLeft())});
        t.print(std::cout);

        const std::string in = io::readLine("\nOffering id to register: ", "id, A = register all, Enter = done");
        if (in.empty())
            return;
        ui::guarded([&] {
            if (in == "A" || in == "a")
            {
                // One section per course: the first one that still has a seat.
                std::vector<std::string> done;
                for (const auto& o : offerings)
                {
                    if (o.seatsLeft() <= 0 ||
                        std::find(done.begin(), done.end(), o.courseCode) != done.end())
                        continue;
                    ui::guarded([&] {
                        svc.registerCourse(session_, session_.personId, o.id);
                        done.push_back(o.courseCode);
                        io::printSuccess("Registered for " + o.courseCode + " section " + o.section + ".");
                    });
                }
                return;
            }
            if (in.find_first_not_of("0123456789") != std::string::npos)
                throw ValidationError("Type an offering id, A, or press Enter.");
            svc.registerCourse(session_, session_.personId, static_cast<unsigned int>(std::stoul(in)));
            io::printSuccess("Registered.");
        });
    }
}

void StudentMenu::myRegistrations()
{
    TextTable t({"Enrol. ID", "Semester", "Course", "Title", "Status", "Grade"});
    for (const auto& e : RegistrationService(db_).enrollmentsOf(session_, session_.personId))
        t.addRow({std::to_string(e.id), e.semesterLabel, e.courseCode, e.courseTitle, e.status, e.letter});
    io::printHeader("MY REGISTRATIONS");
    t.print(std::cout);
    io::pause();
}

void StudentMenu::dropCourse()
{
    RegistrationService svc(db_);
    TextTable t({"Enrol. ID", "Semester", "Course", "Title"});
    for (const auto& e : svc.enrollmentsOf(session_, session_.personId))
        if (e.status == "Registered")
            t.addRow({std::to_string(e.id), e.semesterLabel, e.courseCode, e.courseTitle});
    t.print(std::cout);
    const unsigned int id = io::readId("Enrollment id to drop (Enter = cancel): ");
    if (id && io::confirm("Drop this course?"))
    {
        svc.dropCourse(session_, session_.personId, id);
        io::printSuccess("Dropped.");
    }
}

void StudentMenu::feeBalance()
{
    io::printHeader("MY FEES");
    io::printTable(FeeService(db_).balances(session_, session_.personId),
                   {"academic_year", "term", "billed", "paid", "balance"});
    std::cout << "\nPayments received:\n";
    TextTable t({"Date", "Semester", "Amount", "Method", "Reference"});
    for (const auto& p : FeePaymentRepository(db_).findByStudent(session_.personId))
        t.addRow({p.paidOn, p.semesterLabel, TextTable::fixed(p.amount), p.method, p.reference});
    t.print(std::cout);
    io::pause();
}

} // namespace uarms
