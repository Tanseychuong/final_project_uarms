// Pages for students and lecturers, and the shared enrollment and class list pages.
#include "ui/Forms.h"
#include "ui/Widgets.h"
#include "core/Exceptions.h"
#include "data/DatabaseManager.h"
#include "data/Repositories.h"
#include "reports/Reports.h"
#include "services/AuthService.h"

using namespace System;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace System::Collections;
using namespace System::Collections::Generic;

namespace UARMS
{
namespace
{
AuthService^ auth() { return AuthService::getInstance(); }

/// "All semesters" followed by every semester, newest first.
ArrayList^ semesterChoices(String^ allText)
{
    auto items = gcnew ArrayList();
    items->Add(allText);
    List<Semester^>^ semesters = (gcnew SemesterRepository())->getAll();
    semesters->Reverse();
    items->AddRange(semesters);
    return items;
}

String^ userName(UserAccount^ u)
{
    return u == nullptr ? "" : u->Username;
}

String^ gradeText(Enrollment^ e)
{
    if (e->EnrollmentGrade != nullptr)
        return e->EnrollmentGrade->ToString();
    return "";
}
} // namespace

// =============================================================================
// EnrollmentsPage (Figure 7)
// =============================================================================
EnrollmentsPage::EnrollmentsPage(EnrollmentView v)
    : GridPage(v == EnrollmentView::Lecturer    ? "Course requests I have made"
               : v == EnrollmentView::Approvals ? "Requests waiting for my approval"
                                                : "Enrollments and course requests"),
      view(v)
{
    switch (view)
    {
    case EnrollmentView::Lecturer:
        addPrimaryAction("+  Request a course", gcnew Action(this, &EnrollmentsPage::request));
        addAction("Withdraw request", gcnew Action(this, &EnrollmentsPage::withdraw));
        break;
    case EnrollmentView::Approvals:
        addAction("Approve", gcnew Action(this, &EnrollmentsPage::approve));
        addAction("Reject...", gcnew Action(this, &EnrollmentsPage::reject));
        setDefaultAction(gcnew Action(this, &EnrollmentsPage::approve));
        break;
    default:
    {
        addPrimaryAction("+  New request", gcnew Action(this, &EnrollmentsPage::request));
        addAction("Approve", gcnew Action(this, &EnrollmentsPage::approve));
        addAction("Reject...", gcnew Action(this, &EnrollmentsPage::reject));
        addAction("Withdraw", gcnew Action(this, &EnrollmentsPage::withdraw));
        addAction("Register approved", gcnew Action(this, &EnrollmentsPage::registerApproved));
        addAction("Register directly...", gcnew Action(this, &EnrollmentsPage::registerDirectly));
        addAction("Drop", gcnew Action(this, &EnrollmentsPage::drop));
        auto statuses = gcnew ArrayList();
        statuses->Add("All");
        statuses->AddRange(EnumText::enrollmentStatuses());
        statusFilter = addFilter("Status:", statuses, 130);
        statusFilter->SelectedItem = "Pending";
        break;
    }
    }
}

void EnrollmentsPage::reload()
{
    auto repo = gcnew EnrollmentRepository();
    List<Enrollment^>^ list;
    if (view == EnrollmentView::Lecturer)
        list = repo->getRequestedBy(auth()->currentUser()->UserId);
    else if (view == EnrollmentView::Approvals)
        list = safe_cast<HeadOfDepartment^>(auth()->currentPerson())->getPendingRequests();
    else
    {
        String^ status = statusFilter->SelectedItem->ToString();
        list = status == "All" ? repo->getAll() : repo->getByStatus(status);
    }

    beginRows("ID", "Index No.", "Student", "Course", "Sec.", "Semester", "Status", "Requested by", "Requested",
              "Decided by", "Grade / reason");
    for each (Enrollment^ e in list)
        addRow(e, e->EnrollmentId, e->EnrolledStudent->StudentId, e->EnrolledStudent->getFullName(),
               e->Offering->OfferedCourse->Code + " " + e->Offering->OfferedCourse->Title, e->Offering->Section,
               e->Offering->OfferingSemester->getLabel(), EnumText::toText(e->Status), userName(e->RequestedBy),
               e->RequestedAt.ToString("dd MMM yyyy"), userName(e->DecidedBy),
               e->RejectionReason != nullptr ? e->RejectionReason : gradeText(e));
    endRows();
}

Object^ EnrollmentsPage::pickEnrollment()
{
    return requireSelected("a request");
}

void EnrollmentsPage::request()
{
    auto students = gcnew List<Student^>();
    for each (Student^ s in (gcnew StudentRepository())->getAll())
        if (s->Status == StudentStatus::Active)
            students->Add(s);
    auto d = gcnew FieldDialog("Request a course for a student");
    d->addLookup("student", "Student", students, nullptr, false);
    d->addLookup("offering", "Course offering", (gcnew CourseOfferingRepository())->getUpcoming(), nullptr, false);
    d->addNote("The request goes to the head of the department that owns the course.\n"
               "Prerequisites and repeats are checked now.");
    while (d->showOk())
    {
        try
        {
            auto student = safe_cast<Student^>(d->lookup("student"));
            auto offering = safe_cast<CourseOffering^>(d->lookup("offering"));
            if (student == nullptr || offering == nullptr)
                throw gcnew ValidationException("Choose a student and a course offering.");
            auto lecturer = dynamic_cast<Faculty^>(auth()->currentPerson());
            Enrollment^ e = lecturer != nullptr ? lecturer->assignCourse(student, offering)
                                                : Enrollment::request(student, offering, auth()->currentUser());
            Ui::info("Request #" + e->EnrollmentId.ToString() + " sent: it is now Pending approval by the head of department.");
            return;
        }
        catch (Exception^ e)
        {
            Ui::error(e);
        }
    }
}

void EnrollmentsPage::approve()
{
    auto e = safe_cast<Enrollment^>(pickEnrollment());
    if (!Ui::confirm("Approve " + e->Offering->OfferedCourse->Code + " for " + e->EnrolledStudent->getFullName() + "?"))
        return;
    auto head = dynamic_cast<HeadOfDepartment^>(auth()->currentPerson());
    if (head != nullptr)
        head->approveRequest(e);
    else
        e->approve(auth()->currentUser());
}

void EnrollmentsPage::reject()
{
    auto e = safe_cast<Enrollment^>(pickEnrollment());
    String^ reason = Ui::prompt("Reject request", "Reason for rejecting", nullptr);
    if (reason == nullptr)
        return;
    auto head = dynamic_cast<HeadOfDepartment^>(auth()->currentPerson());
    if (head != nullptr)
        head->rejectRequest(e, reason);
    else
        e->reject(auth()->currentUser(), reason);
}

void EnrollmentsPage::withdraw()
{
    auto e = safe_cast<Enrollment^>(pickEnrollment());
    if (!Ui::confirm("Withdraw the request for " + e->Offering->OfferedCourse->Code + " for " +
                     e->EnrolledStudent->getFullName() + "?"))
        return;
    auto lecturer = dynamic_cast<Faculty^>(auth()->currentPerson());
    if (lecturer != nullptr)
        lecturer->withdrawRequest(e);
    else
        e->withdraw();
}

void EnrollmentsPage::registerApproved()
{
    auto e = safe_cast<Enrollment^>(pickEnrollment());
    e->register_();
    Ui::info(e->EnrolledStudent->getFullName() + " is now registered for " + e->Offering->OfferedCourse->Code + ".");
}

void EnrollmentsPage::registerDirectly()
{
    auto students = gcnew List<Student^>();
    for each (Student^ s in (gcnew StudentRepository())->getAll())
        if (s->Status == StudentStatus::Active)
            students->Add(s);
    auto d = gcnew FieldDialog("Register a student directly");
    d->addLookup("student", "Student", students, nullptr, false);
    d->addLookup("offering", "Course offering", (gcnew CourseOfferingRepository())->getUpcoming(), nullptr, false);
    d->addNote("Registry override: skips the request and approval steps.\n"
               "Prerequisites, seats and the registration window are still checked.");
    while (d->showOk())
    {
        try
        {
            auto student = safe_cast<Student^>(d->lookup("student"));
            auto offering = safe_cast<CourseOffering^>(d->lookup("offering"));
            if (student == nullptr || offering == nullptr)
                throw gcnew ValidationException("Choose a student and a course offering.");
            Enrollment::registerDirectly(student, offering, auth()->currentUser());
            return;
        }
        catch (Exception^ e)
        {
            Ui::error(e);
        }
    }
}

void EnrollmentsPage::drop()
{
    auto e = safe_cast<Enrollment^>(pickEnrollment());
    if (Ui::confirm("Drop " + e->Offering->OfferedCourse->Code + " for " + e->EnrolledStudent->getFullName() + "?"))
        e->drop();
}

// =============================================================================
// MyCoursesPage (UC03 - UC05)
// =============================================================================
MyCoursesPage::MyCoursesPage(Student^ s) : GridPage("My courses"), student(s)
{
    addPrimaryAction("Register for approved course", gcnew Action(this, &MyCoursesPage::registerCourse));
    addAction("Drop course", gcnew Action(this, &MyCoursesPage::dropCourse));
    semesterFilter = addFilter("Semester:", semesterChoices("All semesters"), 180);
    auto note = gcnew Label();
    note->Text = "Your lecturer requests courses for you; once the head of department approves, register for "
                 "them here while registration is open.";
    note->ForeColor = Color::DimGray;
    note->Height = 24;
    addBottom(note);
}

void MyCoursesPage::reload()
{
    auth()->demand(Permission::ViewGrades, student);
    auto semester = dynamic_cast<Semester^>(semesterFilter->SelectedItem);
    List<Enrollment^>^ list = student->getEnrollments(semester);
    beginRows("Semester", "Code", "Title", "Credits", "Sec.", "Lecturer", "Status", "Grade", "Note");
    double credits = 0;
    for each (Enrollment^ e in list)
    {
        CourseOffering^ o = e->Offering;
        if (e->Status == EnrollmentStatus::Registered)
            credits += o->OfferedCourse->Credits;
        String^ note = e->RejectionReason;
        if (e->Status == EnrollmentStatus::Approved)
            note = o->OfferingSemester->isRegistrationOpen() ? "Ready to register" : "Waiting for registration to open";
        addRow(e, o->OfferingSemester->getLabel(), o->OfferedCourse->Code, o->OfferedCourse->Title,
               o->OfferedCourse->Credits.ToString("0.0"), o->Section,
               o->Lecturer == nullptr ? "" : o->Lecturer->getFullName(), EnumText::toText(e->Status), gradeText(e),
               note);
    }
    endRows();
    setStatus(list->Count.ToString() + " courses, " + credits.ToString("0.0") + " registered credits");
}

void MyCoursesPage::registerCourse()
{
    auto e = safe_cast<Enrollment^>(requireSelected("an Approved course"));
    e->register_();
    Ui::info("You are registered for " + e->Offering->OfferedCourse->Code + ".");
}

void MyCoursesPage::dropCourse()
{
    auto e = safe_cast<Enrollment^>(requireSelected("a Registered course"));
    if (Ui::confirm("Drop " + e->Offering->OfferedCourse->Code + " - " + e->Offering->OfferedCourse->Title + "?"))
        e->drop();
}

// =============================================================================
// TranscriptPage (UC06)
// =============================================================================
TranscriptPage::TranscriptPage(Student^ s) : GridPage("My transcript"), student(s)
{
    addPrimaryAction("Open printable transcript", gcnew Action(this, &TranscriptPage::openReport));
}

void TranscriptPage::reload()
{
    auto report = gcnew TranscriptReport(student);
    report->generate();
    DataTable^ t = report->toTable();
    auto names = gcnew array<String^>(t->Columns->Count);
    for (int i = 0; i < names->Length; ++i)
        names[i] = t->Columns[i]->ColumnName;
    beginRows(names);
    for each (DataRow^ r in t->Rows)
        addRow(nullptr, r->ItemArray);
    endRows();
    setStatus("CGPA " + report->Cgpa.ToString("0.00") +
              (String::IsNullOrEmpty(report->DegreeClass) ? "" : "   |   " + report->DegreeClass));
}

void TranscriptPage::openReport()
{
    auto report = gcnew TranscriptReport(student);
    report->generate();
    Ui::showReport(report);
}

// =============================================================================
// MyFeesPage (UC07)
// =============================================================================
MyFeesPage::MyFeesPage(Student^ s) : GridPage("My fees"), student(s)
{
    payments = gcnew DataGridView();
    payments->Height = 220;
    payments->ReadOnly = true;
    payments->AllowUserToAddRows = false;
    payments->RowHeadersVisible = false;
    payments->BackgroundColor = Color::White;
    payments->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::DisplayedCells;
    auto caption = gcnew Label();
    caption->Text = "Payments received";
    caption->Font = gcnew Drawing::Font("Segoe UI Semibold", 11.0f);
    caption->Height = 30;
    caption->TextAlign = ContentAlignment::BottomLeft;
    addBottom(payments);
    addBottom(caption);
    caption->BringToFront();
    grid->BringToFront();
}

void MyFeesPage::reload()
{
    auth()->demand(Permission::ViewFees, student);
    auto repo = gcnew FeePaymentRepository();
    DataTable^ balances = repo->getBalances(student->PersonId);
    beginRows("Year", "Term", "Billed (GHS)", "Paid (GHS)", "Balance (GHS)");
    double owed = 0;
    for each (DataRow^ r in balances->Rows)
    {
        owed += Convert::ToDouble(r["Balance"]);
        addRow(nullptr, r["Year"], r["Term"], Convert::ToDouble(r["Billed"]).ToString("N2"),
               Convert::ToDouble(r["Paid"]).ToString("N2"), Convert::ToDouble(r["Balance"]).ToString("N2"));
    }
    endRows();
    setStatus(owed > 0 ? "Total outstanding: GHS " + owed.ToString("N2") : "Nothing outstanding. Thank you.");

    auto t = gcnew DataTable();
    for each (String^ c in gcnew array<String^>{"Date", "Receipt", "Semester", "Amount (GHS)", "Method"})
        t->Columns->Add(c);
    for each (FeePayment^ p in repo->getByStudent(student->PersonId))
        t->Rows->Add(p->PaymentDate.ToString("dd MMM yyyy"), p->ReceiptNo, p->ForSemester->getLabel(),
                     p->Amount.ToString("N2"), EnumText::toText(p->Method));
    payments->DataSource = t;
}

// =============================================================================
// MyClassesPage (UC08)
// =============================================================================
MyClassesPage::MyClassesPage(Faculty^ f) : GridPage("My classes"), lecturer(f)
{
    addAction("Class list and grades...", gcnew Action(this, &MyClassesPage::openClass));
    setDefaultAction(gcnew Action(this, &MyClassesPage::openClass));
    semesterFilter = addFilter("Semester:", semesterChoices("All semesters"), 180);
}

void MyClassesPage::reload()
{
    auto semester = dynamic_cast<Semester^>(semesterFilter->SelectedItem);
    beginRows("Semester", "Code", "Title", "Sec.", "Credits", "Registered", "Capacity");
    for each (CourseOffering^ o in lecturer->getOfferingsTaught(semester))
        addRow(o, o->OfferingSemester->getLabel(), o->OfferedCourse->Code, o->OfferedCourse->Title, o->Section,
               o->OfferedCourse->Credits.ToString("0.0"), o->RegisteredCount, o->Capacity);
    endRows();
}

void MyClassesPage::openClass()
{
    ClassListPage::showFor(safe_cast<CourseOffering^>(requireSelected("a class")));
}

// =============================================================================
// ClassListPage (UC08, UC09)
// =============================================================================
ClassListPage::ClassListPage(CourseOffering^ o) : GridPage("Class list - " + o->ToString()), offering(o)
{
    addAction("Enter / change grade...", gcnew Action(this, &ClassListPage::enterGrade));
    addAction("Remove grade", gcnew Action(this, &ClassListPage::removeGrade));
    addAction("Class list report...", gcnew Action(this, &ClassListPage::printList));
    setDefaultAction(gcnew Action(this, &ClassListPage::enterGrade));
}

void ClassListPage::showFor(CourseOffering^ offering)
{
    auth()->demand(Permission::ViewClassList, offering);
    auto form = gcnew Form();
    form->Text = "Class list - " + offering->ToString();
    form->StartPosition = FormStartPosition::CenterParent;
    form->Size = Drawing::Size(900, 620);
    form->Font = gcnew Drawing::Font("Segoe UI", 9.5f);
    form->ShowInTaskbar = false;
    auto page = gcnew ClassListPage(offering);
    form->Controls->Add(page);
    page->safeReload();
    form->ShowDialog();
}

void ClassListPage::reload()
{
    auth()->demand(Permission::ViewClassList, offering);
    List<Enrollment^>^ list = (gcnew EnrollmentRepository())->getClassList(offering->OfferingId);
    beginRows("Index No.", "Name", "Score", "Grade", "Points");
    int graded = 0;
    for each (Enrollment^ e in list)
    {
        Grade^ g = e->EnrollmentGrade;
        if (g != nullptr)
            ++graded;
        addRow(e, e->EnrolledStudent->StudentId, e->EnrolledStudent->getFullName(),
               g == nullptr ? "" : g->Score.ToString("0.00"), g == nullptr ? "" : g->Letter,
               g == nullptr ? "" : g->GradePoint.ToString("0.0"));
    }
    endRows();
    setStatus(list->Count.ToString() + " registered, " + graded.ToString() + " graded, " +
              (list->Count - graded).ToString() + " still to grade");
}

void ClassListPage::enterGrade()
{
    auto e = safe_cast<Enrollment^>(requireSelected("a student"));
    auto d = gcnew FieldDialog("Grade for " + e->EnrolledStudent->getFullName());
    Decimal current = e->EnrollmentGrade == nullptr ? Decimal(0) : Decimal(e->EnrollmentGrade->Score);
    d->addNumber("score", "Score (0 - 100)", current, Decimal(0), Decimal(100), 2);
    d->addNote("The letter grade and grade point come from the grading scale.");
    while (d->showOk())
    {
        try
        {
            double score = Decimal::ToDouble(d->number("score"));
            auto lecturer = dynamic_cast<Faculty^>(auth()->currentPerson());
            if (lecturer != nullptr)
                lecturer->enterGrade(e, score);
            else
                Grade::record(e, score);
            return;
        }
        catch (Exception^ ex)
        {
            Ui::error(ex);
        }
    }
}

void ClassListPage::removeGrade()
{
    auto e = safe_cast<Enrollment^>(requireSelected("a student"));
    if (e->EnrollmentGrade == nullptr)
        throw gcnew ValidationException(e->EnrolledStudent->getFullName() + " has no grade yet.");
    if (Ui::confirm("Remove the grade of " + e->EnrolledStudent->getFullName() + "?"))
        Grade::removeFor(e);
}

void ClassListPage::printList()
{
    auto report = gcnew ClassListReport(offering);
    report->generate();
    Ui::showReport(report);
}
} // namespace UARMS
