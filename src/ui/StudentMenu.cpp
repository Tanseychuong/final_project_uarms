/**
 * @file StudentMenu.cpp
 * @brief What a student can do: view their record, register for semester courses, see fees.
 *
 * The student's id always comes from the session (set at login), never from
 * the keyboard, so a student can never see or change another student's data.
 */
#include "core/TextTable.h"
#include "reports/Reports.h"
#include "repositories/FeeRepository.h"
#include "repositories/StudentRepository.h"
#include "services/FeeService.h"
#include "services/RegistrationService.h"
#include "ui/ConsoleIO.h"
#include "ui/Menus.h"

#include <iostream>

namespace uarms
{

std::vector<MenuItem> StudentMenu::mainItems()
{
    return {
        {"My profile", [this] { myProfile(); }},
        {"My transcript (view / export)", [this] { myTranscript(); }},
        {"Register for semester courses", [this] { registerCourses(); }},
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

void StudentMenu::registerCourses()
{
    RegistrationService svc(db_);
    while (true)
    {
        io::printHeader("COURSE REGISTRATION");
        auto open = svc.availableOfferings(session_, session_.personId);
        if (open.empty())
        {
            std::cout << "  No courses are open for registration right now.\n";
            io::pause();
            return;
        }
        TextTable t({"ID", "Course", "Title", "Credits", "Semester", "Sec", "Lecturer", "Seats left"});
        for (const auto& o : open)
            t.addRow({std::to_string(o.id), o.courseCode, o.courseTitle, TextTable::fixed(o.credits, 1),
                      o.semesterLabel, o.section, o.lecturerName, std::to_string(o.seatsLeft())});
        t.print(std::cout);

        const unsigned int id = io::readId("\nOffering id to register (Enter = done): ");
        if (!id)
            return;
        ui::guarded([&] {
            svc.registerCourse(session_, session_.personId, id);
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
