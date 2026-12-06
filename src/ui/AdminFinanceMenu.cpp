/**
 * @file AdminFinanceMenu.cpp
 * @brief Admin screens for fees (billing items and payments) and all reports.
 */
#include "core/Errors.h"
#include "core/TextTable.h"
#include "reports/Reports.h"
#include "reports/TranscriptPdf.h"
#include "repositories/FeeRepository.h"
#include "services/FeeService.h"
#include "ui/ConsoleIO.h"
#include "ui/Menus.h"

#include <iostream>

namespace uarms
{

// =============================================================================
// Fees
// =============================================================================
void AdminMenu::manageFees()
{
    FeeItemRepository items(db_);
    FeePaymentRepository payments(db_);
    FeeService fees(db_);

    auto itemForm = [&](FeeItem& f, bool isNew) {
        std::cout << "Semester:\n";
        if (const unsigned int s = ui::pickSemester(db_, isNew ? "Semester id: " : "Semester id (Enter = keep): "))
            f.semesterId = s;
        std::cout << "Programme (Enter = applies to ALL programmes):\n";
        f.programmeId = ui::pickProgramme(db_, "Programme id: ");
        f.description = isNew ? io::readRequired("Description (e.g. Tuition): ")
                              : io::readWithDefault("Description: ", f.description);
        f.amount = io::readDoubleWithDefault("Amount (GHS): ", 0, 1e7, f.amount);
    };

    ui::runMenuLoop(
        "FEES AND PAYMENTS",
        {
            {"List fee items (what is billed)",
             [&] {
                 TextTable t({"ID", "Semester", "Programme", "Description", "Amount"});
                 for (const auto& f : items.findAll())
                     t.addRow({std::to_string(f.id), f.semesterLabel, f.programmeCode.empty() ? "ALL" : f.programmeCode,
                               f.description, TextTable::fixed(f.amount)});
                 t.print(std::cout);
             }},
            {"Add fee item",
             [&] {
                 FeeItem f;
                 itemForm(f, true);
                 io::printSuccess("Created fee item #" + std::to_string(items.create(f)));
             }},
            {"Edit fee item",
             [&] {
                 auto f = items.findById(io::readId("Fee item id: "));
                 if (!f)
                     throw ValidationError("No such fee item.");
                 itemForm(*f, false);
                 items.update(*f);
                 io::printSuccess("Updated.");
             }},
            {"Delete fee item",
             [&] {
                 const unsigned int id = io::readId("Fee item id: ");
                 if (id && io::confirm("Delete fee item " + std::to_string(id) + "?"))
                     io::printSuccess(items.remove(id) ? "Deleted." : "No such fee item.");
             }},
            {"Record a payment",
             [&] {
                 auto student = ui::pickStudent(db_);
                 if (!student)
                     return;
                 std::cout << student->getStudentNumber() << "  " << student->getFullName() << '\n';
                 io::printTable(fees.balances(session_, student->getId()),
                                {"semester_id", "academic_year", "term", "billed", "paid", "balance"});
                 FeePayment p;
                 p.studentId = student->getId();
                 std::cout << "Semester the payment is for:\n";
                 p.semesterId = ui::pickSemester(db_);
                 if (!p.semesterId)
                     return;
                 p.amount = io::readDouble("Amount (GHS): ", 0.01, 1e7);
                 p.method = io::readChoice("Method: ", FeePayment::methods());
                 p.reference = io::readLine("Reference / receipt no.: ", "e.g. BNK-88231 (optional)");
                 const unsigned int id = fees.recordPayment(session_, p);
                 io::printSuccess("Payment #" + std::to_string(id) + " recorded.");
             }},
            {"A student's payments and balance",
             [&] {
                 auto student = ui::pickStudent(db_);
                 if (!student)
                     return;
                 std::cout << '\n' << student->getStudentNumber() << "  " << student->getFullName() << '\n';
                 TextTable t({"Pay ID", "Date", "Semester", "Amount", "Method", "Reference"});
                 for (const auto& p : payments.findByStudent(student->getId()))
                     t.addRow({std::to_string(p.id), p.paidOn, p.semesterLabel, TextTable::fixed(p.amount), p.method,
                               p.reference});
                 t.print(std::cout);
                 std::cout << '\n';
                 io::printTable(fees.balances(session_, student->getId()),
                                {"academic_year", "term", "billed", "paid", "balance"});
             }},
            {"Delete a payment entered by mistake",
             [&] {
                 const unsigned int id = io::readId("Payment id: ");
                 if (id && io::confirm("Delete payment " + std::to_string(id) + "?"))
                 {
                     fees.removePayment(session_, id);
                     io::printSuccess("Deleted.");
                 }
             }},
        });
}

// =============================================================================
// Reports
// =============================================================================
void AdminMenu::reports()
{
    ui::runMenuLoop("REPORTS",
                    {
                        {"Student transcript",
                         [&] {
                             if (auto s = ui::pickStudent(db_))
                             {
                                 TranscriptReport r(db_, s->getId());
                                 ui::showReport(r);
                             }
                         }},
                        {"Student transcript as PDF (admin only)",
                         [&] {
                             auto s = ui::pickStudent(db_);
                             if (!s)
                                 return;
                             const std::string path = TranscriptPdf(db_, session_).exportFor(s->getId());
                             io::printSuccess("PDF transcript for " + s->getFullName() + " saved to " + path);
                             if (io::confirm("Open it now?") && !io::openWithDefaultApp(path))
                                 io::printError("Could not open a PDF viewer. Open the file from the exports folder.");
                         }},
                        {"Graduating list (all programmes)",
                         [&] {
                             GraduatingListReport r(db_);
                             ui::showReport(r);
                         }},
                        {"Graduating list for one programme",
                         [&] {
                             if (const unsigned int p = ui::pickProgramme(db_))
                             {
                                 GraduatingListReport r(db_, p);
                                 ui::showReport(r);
                             }
                         }},
                        {"Fee balances for a semester",
                         [&] {
                             const unsigned int s = ui::pickSemester(db_);
                             if (!s)
                                 return;
                             FeeBalanceReport r(db_, s, io::confirm("Only students who still owe?"));
                             ui::showReport(r);
                         }},
                        {"Class list for a course offering",
                         [&] {
                             const unsigned int s = ui::pickSemester(db_);
                             const unsigned int o = s ? ui::pickOffering(db_, s) : 0;
                             if (o)
                             {
                                 ClassListReport r(db_, o);
                                 ui::showReport(r);
                             }
                         }},
                    });
}

} // namespace uarms
