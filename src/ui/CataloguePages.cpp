// Registry pages for the catalogue (UC16, UC17), fees (UC18), reports (UC19, UC20) and the audit log (UC23).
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

void catalogueOnly()
{
    auth()->demand(Permission::ManageCatalogue, nullptr);
}

// Finds the item with the given id in a list (so a drop-down can show the current choice).
Department^ findById(List<Department^>^ list, int id)
{
    for each (Department^ d in list)
        if (d->DepartmentId == id)
            return d;
    return nullptr;
}
Faculty^ findById(List<Faculty^>^ list, int id)
{
    for each (Faculty^ f in list)
        if (f->PersonId == id)
            return f;
    return nullptr;
}
Course^ findById(List<Course^>^ list, int id)
{
    for each (Course^ c in list)
        if (c->CourseId == id)
            return c;
    return nullptr;
}
Semester^ findById(List<Semester^>^ list, int id)
{
    for each (Semester^ s in list)
        if (s->SemesterId == id)
            return s;
    return nullptr;
}
Programme^ findById(List<Programme^>^ list, int id)
{
    for each (Programme^ p in list)
        if (p->ProgrammeId == id)
            return p;
    return nullptr;
}

ArrayList^ withAll(String^ allText, System::Collections::ICollection^ items)
{
    auto list = gcnew ArrayList();
    list->Add(allText);
    list->AddRange(items);
    return list;
}

List<Semester^>^ newestFirst()
{
    List<Semester^>^ semesters = (gcnew SemesterRepository())->getAll();
    semesters->Reverse();
    return semesters;
}

void requireOk(bool ok, String^ error)
{
    if (!ok)
        throw gcnew ValidationException(error);
}
} // namespace

// =============================================================================
// DepartmentsPage
// =============================================================================
DepartmentsPage::DepartmentsPage() : GridPage("Departments")
{
    addPrimaryAction("+  Add department", gcnew Action(this, &DepartmentsPage::add));
    addAction("Edit / set head...", gcnew Action(this, &DepartmentsPage::edit));
    addAction("Delete", gcnew Action(this, &DepartmentsPage::remove));
    setDefaultAction(gcnew Action(this, &DepartmentsPage::edit));
}

void DepartmentsPage::reload()
{
    beginRows("Code", "Name", "Head of department");
    for each (Department^ d in (gcnew DepartmentRepository())->getAll())
        addRow(d, d->Code, d->Name, d->Head == nullptr ? "(none - requests cannot be approved)" : d->Head->getFullName());
    endRows();
}

void DepartmentsPage::add()
{
    editDepartment(nullptr);
}

void DepartmentsPage::edit()
{
    editDepartment(requireSelected("a department"));
}

void DepartmentsPage::editDepartment(Object^ item)
{
    catalogueOnly();
    auto dep = safe_cast<Department^>(item);
    bool isNew = dep == nullptr;
    if (isNew)
        dep = gcnew Department();
    List<Faculty^>^ staff = isNew ? gcnew List<Faculty^>() : dep->getFaculty();

    auto d = gcnew FieldDialog(isNew ? "Add department" : "Edit department " + dep->Code);
    d->addText("code", "Code *", dep->Code);
    d->addText("name", "Name *", dep->Name);
    d->addLookup("head", "Head of department", staff,
                 dep->Head == nullptr ? nullptr : findById(staff, dep->Head->PersonId), true);
    d->addNote(isNew ? "Add lecturers to the department first; then come back to choose the head."
                     : "The head approves course requests for this department's courses.");
    while (d->showOk())
    {
        try
        {
            String^ old = dep->Head == nullptr ? "(none)" : dep->Head->getFullName();
            dep->Code = d->text("code");
            dep->Name = d->text("name");
            dep->setHead(safe_cast<Faculty^>(d->lookup("head")));
            auto repo = gcnew DepartmentRepository();
            if (isNew)
                repo->create(dep);
            else
                repo->update(dep);
            Ui::audit(isNew ? "CREATE" : "UPDATE", "departments", dep->DepartmentId, isNew ? nullptr : "head: " + old,
                      dep->Code + " head: " + (dep->Head == nullptr ? "(none)" : dep->Head->getFullName()));
            return;
        }
        catch (Exception^ e)
        {
            Ui::error(e);
        }
    }
}

void DepartmentsPage::remove()
{
    catalogueOnly();
    auto dep = safe_cast<Department^>(requireSelected("a department"));
    if (!Ui::confirm("Delete the " + dep->Name + " department?"))
        return;
    (gcnew DepartmentRepository())->remove(dep->DepartmentId);
    Ui::audit("DELETE", "departments", dep->DepartmentId, dep->ToString(), nullptr);
}

// =============================================================================
// ProgrammesPage and CurriculumPage
// =============================================================================
ProgrammesPage::ProgrammesPage() : GridPage("Programmes")
{
    addPrimaryAction("+  Add programme", gcnew Action(this, &ProgrammesPage::add));
    addAction("Edit...", gcnew Action(this, &ProgrammesPage::edit));
    addAction("Delete", gcnew Action(this, &ProgrammesPage::remove));
    addAction("Curriculum...", gcnew Action(this, &ProgrammesPage::curriculum));
    setDefaultAction(gcnew Action(this, &ProgrammesPage::edit));
}

void ProgrammesPage::reload()
{
    auto names = gcnew Dictionary<int, String^>();
    for each (Department^ d in (gcnew DepartmentRepository())->getAll())
        names[d->DepartmentId] = d->Code;
    beginRows("Code", "Programme", "Degree", "Years", "Required credits", "Department");
    for each (Programme^ p in (gcnew ProgrammeRepository())->getAll())
    {
        String^ dep;
        names->TryGetValue(p->OwningDepartment->DepartmentId, dep);
        addRow(p, p->Code, p->Name, p->DegreeAwarded, p->DurationYears, p->RequiredCredits.ToString("0.0"), dep);
    }
    endRows();
}

void ProgrammesPage::add()
{
    editProgramme(nullptr);
}

void ProgrammesPage::edit()
{
    editProgramme(requireSelected("a programme"));
}

void ProgrammesPage::editProgramme(Object^ item)
{
    catalogueOnly();
    auto p = safe_cast<Programme^>(item);
    bool isNew = p == nullptr;
    if (isNew)
        p = gcnew Programme();
    List<Department^>^ departments = (gcnew DepartmentRepository())->getAll();

    auto d = gcnew FieldDialog(isNew ? "Add programme" : "Edit programme " + p->Code);
    d->addText("code", "Code *", p->Code);
    d->addText("name", "Name *", p->Name);
    d->addText("degree", "Degree awarded *", p->DegreeAwarded);
    d->addNumber("years", "Duration (years)", Decimal(p->DurationYears), Decimal(1), Decimal(8), 0);
    d->addNumber("credits", "Required credits", Decimal(p->RequiredCredits), Decimal(0.5), Decimal(400), 1);
    d->addLookup("dept", "Department *", departments,
                 p->OwningDepartment == nullptr ? nullptr
                                                : findById(departments, p->OwningDepartment->DepartmentId),
                 false);
    while (d->showOk())
    {
        try
        {
            p->Code = d->text("code");
            p->Name = d->text("name");
            p->DegreeAwarded = d->text("degree");
            p->DurationYears = Decimal::ToInt32(d->number("years"));
            p->RequiredCredits = Decimal::ToDouble(d->number("credits"));
            p->OwningDepartment = safe_cast<Department^>(d->lookup("dept"));
            String^ error;
            requireOk(p->validate(error), error);
            auto repo = gcnew ProgrammeRepository();
            if (isNew)
                repo->create(p);
            else
                repo->update(p);
            Ui::audit(isNew ? "CREATE" : "UPDATE", "programmes", p->ProgrammeId, nullptr, p->ToString());
            return;
        }
        catch (Exception^ e)
        {
            Ui::error(e);
        }
    }
}

void ProgrammesPage::remove()
{
    catalogueOnly();
    auto p = safe_cast<Programme^>(requireSelected("a programme"));
    if (!Ui::confirm("Delete the programme " + p->ToString() + "?"))
        return;
    (gcnew ProgrammeRepository())->remove(p->ProgrammeId);
    Ui::audit("DELETE", "programmes", p->ProgrammeId, p->ToString(), nullptr);
}

void ProgrammesPage::curriculum()
{
    auto p = safe_cast<Programme^>(requireSelected("a programme"));
    auto form = gcnew Form();
    form->Text = "Curriculum - " + p->ToString();
    form->StartPosition = FormStartPosition::CenterParent;
    form->Size = Drawing::Size(820, 560);
    form->Font = gcnew Drawing::Font("Segoe UI", 9.5f);
    form->ShowInTaskbar = false;
    auto page = gcnew CurriculumPage(p);
    form->Controls->Add(page);
    page->safeReload();
    form->ShowDialog();
}

CurriculumPage::CurriculumPage(Object^ p) : GridPage("Curriculum - " + p->ToString()), programme(p)
{
    addPrimaryAction("+  Add course", gcnew Action(this, &CurriculumPage::addCourse));
    addAction("Remove course", gcnew Action(this, &CurriculumPage::removeCourse));
}

void CurriculumPage::reload()
{
    auto p = safe_cast<Programme^>(programme);
    DataTable^ t = (gcnew ProgrammeRepository())->getCurriculum(p->ProgrammeId);
    beginRows("Code", "Title", "Credits", "Level", "Type");
    double credits = 0;
    for each (DataRow^ r in t->Rows)
    {
        credits += Convert::ToDouble(r["Credits"]);
        addRow(r["ID"], r["Code"], r["Title"], Convert::ToDouble(r["Credits"]).ToString("0.0"), r["Level"], r["Type"]);
    }
    endRows();
    setStatus(t->Rows->Count.ToString() + " courses, " + credits.ToString("0.0") + " credits (programme requires " +
              p->RequiredCredits.ToString("0.0") + ")");
}

void CurriculumPage::addCourse()
{
    catalogueOnly();
    auto p = safe_cast<Programme^>(programme);
    auto inCurriculum = gcnew List<int>();
    for each (DataRow^ r in (gcnew ProgrammeRepository())->getCurriculum(p->ProgrammeId)->Rows)
        inCurriculum->Add(Convert::ToInt32(r["ID"]));
    auto choices = gcnew List<Course^>();
    for each (Course^ c in (gcnew CourseRepository())->getAll())
        if (c->IsActive && !inCurriculum->Contains(c->CourseId))
            choices->Add(c);

    auto d = gcnew FieldDialog("Add a course to " + p->Code);
    d->addLookup("course", "Course", choices, nullptr, false);
    d->addCheck("required", "Required (core) course", true);
    if (d->showOk())
    {
        auto c = safe_cast<Course^>(d->lookup("course"));
        if (c == nullptr)
            return;
        (gcnew ProgrammeRepository())->addToCurriculum(p->ProgrammeId, c->CourseId, d->isChecked("required"));
        Ui::audit("CREATE", "programme_courses", p->ProgrammeId, nullptr, p->Code + " + " + c->Code);
    }
}

void CurriculumPage::removeCourse()
{
    catalogueOnly();
    auto p = safe_cast<Programme^>(programme);
    int courseId = Convert::ToInt32(requireSelected("a course"));
    if (!Ui::confirm("Remove this course from the " + p->Code + " curriculum?"))
        return;
    (gcnew ProgrammeRepository())->removeFromCurriculum(p->ProgrammeId, courseId);
    Ui::audit("DELETE", "programme_courses", p->ProgrammeId, p->Code + " course " + courseId.ToString(), nullptr);
}

// =============================================================================
// CoursesPage
// =============================================================================
CoursesPage::CoursesPage() : GridPage("Courses")
{
    addPrimaryAction("+  Add course", gcnew Action(this, &CoursesPage::add));
    addAction("Edit / prerequisites...", gcnew Action(this, &CoursesPage::edit));
    addAction("Retire / reactivate", gcnew Action(this, &CoursesPage::retire));
    addAction("Delete", gcnew Action(this, &CoursesPage::remove));
    departmentFilter = addFilter("Department:", withAll("All departments", (gcnew DepartmentRepository())->getAll()), 230);
    setDefaultAction(gcnew Action(this, &CoursesPage::edit));
}

void CoursesPage::reload()
{
    auto names = gcnew Dictionary<int, String^>();
    for each (Department^ d in (gcnew DepartmentRepository())->getAll())
        names[d->DepartmentId] = d->Code;
    auto dep = dynamic_cast<Department^>(departmentFilter->SelectedItem);
    auto repo = gcnew CourseRepository();
    List<Course^>^ list = dep == nullptr ? repo->getAll() : repo->getByDepartment(dep->DepartmentId);
    beginRows("Code", "Title", "Credits", "Level", "Department", "Prerequisites", "Active");
    for each (Course^ c in list)
    {
        auto pre = gcnew List<String^>();
        for each (Course^ p in c->Prerequisites)
            pre->Add(p->Code);
        String^ depCode;
        names->TryGetValue(c->OwningDepartment->DepartmentId, depCode);
        addRow(c, c->Code, c->Title, c->Credits.ToString("0.0"), c->Level, depCode, String::Join(", ", pre),
               c->IsActive ? "Yes" : "Retired");
    }
    endRows();
}

void CoursesPage::add()
{
    editCourse(nullptr);
}

void CoursesPage::edit()
{
    editCourse(requireSelected("a course"));
}

void CoursesPage::editCourse(Object^ item)
{
    catalogueOnly();
    auto c = safe_cast<Course^>(item);
    bool isNew = c == nullptr;
    c = isNew ? gcnew Course() : (gcnew CourseRepository())->getById(c->CourseId);
    List<Department^>^ departments = (gcnew DepartmentRepository())->getAll();
    List<Course^>^ others = (gcnew CourseRepository())->getAll();
    for (int i = others->Count - 1; i >= 0; --i) // a course cannot be its own prerequisite
        if (others[i]->CourseId == c->CourseId)
            others->RemoveAt(i);
    auto ticked = gcnew List<String^>();
    for each (Course^ p in c->Prerequisites)
    {
        Course^ match = findById(others, p->CourseId);
        if (match != nullptr)
            ticked->Add(match->ToString());
    }

    auto d = gcnew FieldDialog(isNew ? "Add course" : "Edit course " + c->Code);
    d->addText("code", "Code *", c->Code);
    d->addText("title", "Title *", c->Title);
    d->addNumber("credits", "Credits", Decimal(c->Credits), Decimal(0.5), Decimal(10), 1);
    d->addChoice("level", "Level", gcnew array<String^>{"100", "200", "300", "400"}, c->Level.ToString());
    d->addLookup("dept", "Department *", departments,
                 c->OwningDepartment == nullptr ? nullptr
                                                : findById(departments, c->OwningDepartment->DepartmentId),
                 false);
    d->addMultiline("desc", "Description", c->Description);
    d->addCheckList("pre", "Prerequisites", others, ticked);
    while (d->showOk())
    {
        try
        {
            c->Code = d->text("code");
            c->Title = d->text("title");
            c->Credits = Decimal::ToDouble(d->number("credits"));
            c->Level = Int32::Parse(d->choice("level"));
            c->OwningDepartment = safe_cast<Department^>(d->lookup("dept"));
            c->Description = d->text("desc");
            c->Prerequisites->Clear();
            for each (Object^ o in d->ticked("pre"))
                c->Prerequisites->Add(safe_cast<Course^>(o));
            String^ error;
            requireOk(c->validate(error), error);
            auto repo = gcnew CourseRepository();
            if (isNew)
                repo->create(c); // also saves the prerequisites
            else
                repo->update(c);
            Ui::audit(isNew ? "CREATE" : "UPDATE", "courses", c->CourseId, nullptr, c->ToString());
            return;
        }
        catch (Exception^ e)
        {
            Ui::error(e);
        }
    }
}

void CoursesPage::retire()
{
    catalogueOnly();
    auto c = (gcnew CourseRepository())->getById(safe_cast<Course^>(requireSelected("a course"))->CourseId);
    if (c->IsActive)
    {
        if (!Ui::confirm("Retire " + c->Code + "? It stays on transcripts but can no longer be offered or requested."))
            return;
        c->retire();
    }
    else
        c->IsActive = true;
    (gcnew CourseRepository())->update(c);
    Ui::audit("UPDATE", "courses", c->CourseId, nullptr, c->Code + (c->IsActive ? " reactivated" : " retired"));
}

void CoursesPage::remove()
{
    catalogueOnly();
    auto c = safe_cast<Course^>(requireSelected("a course"));
    if (!Ui::confirm("Delete " + c->ToString() + "?"))
        return;
    (gcnew CourseRepository())->remove(c->CourseId); // refuses if the course has ever been offered
    Ui::audit("DELETE", "courses", c->CourseId, c->ToString(), nullptr);
}

// =============================================================================
// SemestersPage
// =============================================================================
SemestersPage::SemestersPage() : GridPage("Semesters")
{
    addPrimaryAction("+  Add semester", gcnew Action(this, &SemestersPage::add));
    addAction("Edit...", gcnew Action(this, &SemestersPage::edit));
    addAction("Open registration", gcnew Action(this, &SemestersPage::open));
    addAction("Close registration", gcnew Action(this, &SemestersPage::close));
    addAction("Delete", gcnew Action(this, &SemestersPage::remove));
    setDefaultAction(gcnew Action(this, &SemestersPage::edit));
}

void SemestersPage::reload()
{
    beginRows("Academic year", "Term", "Starts", "Ends", "Registration");
    for each (Semester^ s in newestFirst())
        addRow(s, s->AcademicYear, EnumText::toText(s->SemesterTerm), s->StartDate.ToString("dd MMM yyyy"),
               s->EndDate.ToString("dd MMM yyyy"), s->isRegistrationOpen() ? "OPEN" : "closed");
    endRows();
}

void SemestersPage::add()
{
    editSemester(nullptr);
}

void SemestersPage::edit()
{
    editSemester(safe_cast<Semester^>(requireSelected("a semester")));
}

void SemestersPage::editSemester(Semester^ s)
{
    catalogueOnly();
    bool isNew = s == nullptr;
    if (isNew)
    {
        s = gcnew Semester();
        s->StartDate = DateTime::Today;
        s->EndDate = DateTime::Today.AddMonths(4);
    }
    auto d = gcnew FieldDialog(isNew ? "Add semester" : "Edit semester " + s->getLabel());
    d->addText("year", "Academic year *", s->AcademicYear)->Text = isNew ? "2026/2027" : s->AcademicYear;
    d->addChoice("term", "Term", EnumText::terms(), EnumText::toText(s->SemesterTerm));
    d->addDate("start", "Starts", s->StartDate, false);
    d->addDate("end", "Ends", s->EndDate, false);
    d->addCheck("open", "Registration open", s->RegistrationOpen);
    while (d->showOk())
    {
        try
        {
            s->AcademicYear = d->text("year");
            s->SemesterTerm = EnumText::term(d->choice("term"));
            s->StartDate = d->date("start").Value;
            s->EndDate = d->date("end").Value;
            s->RegistrationOpen = d->isChecked("open");
            String^ error;
            requireOk(s->validate(error), error);
            auto repo = gcnew SemesterRepository();
            if (isNew)
                repo->create(s);
            else
                repo->update(s);
            Ui::audit(isNew ? "CREATE" : "UPDATE", "semesters", s->SemesterId, nullptr, s->getLabel());
            return;
        }
        catch (Exception^ e)
        {
            Ui::error(e);
        }
    }
}

void SemestersPage::open()
{
    catalogueOnly();
    auto s = safe_cast<Semester^>(requireSelected("a semester"));
    s->openRegistration();
    (gcnew SemesterRepository())->update(s);
    Ui::audit("UPDATE", "semesters", s->SemesterId, "registration closed", s->getLabel() + " registration opened");
}

void SemestersPage::close()
{
    catalogueOnly();
    auto s = safe_cast<Semester^>(requireSelected("a semester"));
    s->closeRegistration();
    (gcnew SemesterRepository())->update(s);
    Ui::audit("UPDATE", "semesters", s->SemesterId, "registration open", s->getLabel() + " registration closed");
}

void SemestersPage::remove()
{
    catalogueOnly();
    auto s = safe_cast<Semester^>(requireSelected("a semester"));
    if (!Ui::confirm("Delete " + s->getLabel() + "?"))
        return;
    (gcnew SemesterRepository())->remove(s->SemesterId);
    Ui::audit("DELETE", "semesters", s->SemesterId, s->getLabel(), nullptr);
}

// =============================================================================
// OfferingsPage
// =============================================================================
OfferingsPage::OfferingsPage() : GridPage("Course offerings")
{
    addPrimaryAction("+  Add offering", gcnew Action(this, &OfferingsPage::add));
    addAction("Edit...", gcnew Action(this, &OfferingsPage::edit));
    addAction("Delete", gcnew Action(this, &OfferingsPage::remove));
    addAction("Class list and grades...", gcnew Action(this, &OfferingsPage::classList));
    semesterFilter = addFilter("Semester:", newestFirst(), 180);
    Semester^ open = (gcnew SemesterRepository())->getOpenForRegistration();
    if (open != nullptr)
        for each (Object^ o in semesterFilter->Items)
            if (safe_cast<Semester^>(o)->SemesterId == open->SemesterId)
                semesterFilter->SelectedItem = o;
    setDefaultAction(gcnew Action(this, &OfferingsPage::edit));
}

void OfferingsPage::reload()
{
    auto semester = dynamic_cast<Semester^>(semesterFilter->SelectedItem);
    beginRows("Code", "Title", "Sec.", "Lecturer", "Registered", "Capacity", "Seats left");
    if (semester != nullptr)
        for each (CourseOffering^ o in (gcnew CourseOfferingRepository())->getBySemester(semester->SemesterId))
            addRow(o, o->OfferedCourse->Code, o->OfferedCourse->Title, o->Section,
                   o->Lecturer == nullptr ? "(not assigned)" : o->Lecturer->getFullName(), o->RegisteredCount, o->Capacity,
                   o->seatsLeft());
    endRows();
}

void OfferingsPage::add()
{
    editOffering(nullptr);
}

void OfferingsPage::edit()
{
    editOffering(safe_cast<CourseOffering^>(requireSelected("an offering")));
}

void OfferingsPage::editOffering(CourseOffering^ o)
{
    catalogueOnly();
    bool isNew = o == nullptr;
    if (isNew)
    {
        o = gcnew CourseOffering();
        o->OfferingSemester = dynamic_cast<Semester^>(semesterFilter->SelectedItem);
    }
    auto courses = gcnew List<Course^>();
    for each (Course^ c in (gcnew CourseRepository())->getAll())
        if (c->IsActive || (!isNew && c->CourseId == o->OfferedCourse->CourseId))
            courses->Add(c);
    List<Semester^>^ semesters = newestFirst();
    auto lecturers = gcnew List<Faculty^>();
    for each (Faculty^ f in (gcnew FacultyRepository())->getAll())
        if (f->IsActive)
            lecturers->Add(f);

    auto d = gcnew FieldDialog(isNew ? "Add course offering" : "Edit offering " + o->ToString());
    d->addLookup("course", "Course *", courses,
                 o->OfferedCourse == nullptr ? nullptr : findById(courses, o->OfferedCourse->CourseId), false);
    d->addLookup("semester", "Semester *", semesters,
                 o->OfferingSemester == nullptr ? nullptr
                                                : findById(semesters, o->OfferingSemester->SemesterId),
                 false);
    d->addText("section", "Section *", o->Section);
    d->addLookup("lecturer", "Lecturer", lecturers,
                 o->Lecturer == nullptr ? nullptr : findById(lecturers, o->Lecturer->PersonId), true);
    d->addNumber("capacity", "Capacity", Decimal(o->Capacity), Decimal(1), Decimal(1000), 0);
    while (d->showOk())
    {
        try
        {
            o->OfferedCourse = safe_cast<Course^>(d->lookup("course"));
            o->OfferingSemester = safe_cast<Semester^>(d->lookup("semester"));
            o->Section = d->text("section");
            o->Lecturer = safe_cast<Faculty^>(d->lookup("lecturer"));
            o->Capacity = Decimal::ToInt32(d->number("capacity"));
            String^ error;
            requireOk(o->validate(error), error);
            auto repo = gcnew CourseOfferingRepository();
            if (isNew)
                repo->create(o);
            else
                repo->update(o); // refuses a capacity below the number already registered
            Ui::audit(isNew ? "CREATE" : "UPDATE", "course_offerings", o->OfferingId, nullptr,
                      o->ToString() + " " + (o->Lecturer == nullptr ? "" : o->Lecturer->getFullName()));
            return;
        }
        catch (Exception^ e)
        {
            Ui::error(e);
        }
    }
}

void OfferingsPage::remove()
{
    catalogueOnly();
    auto o = safe_cast<CourseOffering^>(requireSelected("an offering"));
    if (!Ui::confirm("Delete the offering " + o->ToString() + "?"))
        return;
    (gcnew CourseOfferingRepository())->remove(o->OfferingId);
    Ui::audit("DELETE", "course_offerings", o->OfferingId, o->ToString(), nullptr);
}

void OfferingsPage::classList()
{
    ClassListPage::showFor(safe_cast<CourseOffering^>(requireSelected("an offering")));
}

// =============================================================================
// FeeItemsPage and PaymentsPage (UC18)
// =============================================================================
FeeItemsPage::FeeItemsPage() : GridPage("Fee items")
{
    addPrimaryAction("+  Add fee item", gcnew Action(this, &FeeItemsPage::add));
    addAction("Edit...", gcnew Action(this, &FeeItemsPage::edit));
    addAction("Delete", gcnew Action(this, &FeeItemsPage::remove));
    addAction("Fee balance report...", gcnew Action(this, &FeeItemsPage::balances));
    semesterFilter = addFilter("Semester:", withAll("All semesters", newestFirst()), 180);
    setDefaultAction(gcnew Action(this, &FeeItemsPage::edit));
}

void FeeItemsPage::reload()
{
    auth()->demand(Permission::RecordPayment, nullptr);
    auto semester = dynamic_cast<Semester^>(semesterFilter->SelectedItem);
    auto repo = gcnew FeeItemRepository();
    List<FeeItem^>^ list = semester == nullptr ? repo->getAll() : repo->getBySemester(semester->SemesterId);
    beginRows("Semester", "Programme", "Description", "Amount (GHS)");
    for each (FeeItem^ f in list)
        addRow(f, f->ForSemester->getLabel(), f->ForProgramme->Code, f->Description, f->Amount.ToString("N2"));
    endRows();
}

void FeeItemsPage::add()
{
    editItem(nullptr);
}

void FeeItemsPage::edit()
{
    editItem(requireSelected("a fee item"));
}

void FeeItemsPage::editItem(Object^ item)
{
    auth()->demand(Permission::RecordPayment, nullptr);
    auto f = safe_cast<FeeItem^>(item);
    bool isNew = f == nullptr;
    if (isNew)
    {
        f = gcnew FeeItem();
        f->ForSemester = dynamic_cast<Semester^>(semesterFilter->SelectedItem);
        f->Description = "Tuition";
    }
    List<Programme^>^ programmes = (gcnew ProgrammeRepository())->getAll();
    List<Semester^>^ semesters = newestFirst();
    auto d = gcnew FieldDialog(isNew ? "Add fee item" : "Edit fee item");
    d->addLookup("programme", "Programme *", programmes,
                 f->ForProgramme == nullptr ? nullptr : findById(programmes, f->ForProgramme->ProgrammeId),
                 false);
    d->addLookup("semester", "Semester *", semesters,
                 f->ForSemester == nullptr ? nullptr : findById(semesters, f->ForSemester->SemesterId), false);
    d->addText("desc", "Description *", f->Description);
    d->addNumber("amount", "Amount (GHS)", f->Amount, Decimal(0), Decimal(1000000), 2);
    while (d->showOk())
    {
        try
        {
            f->ForProgramme = safe_cast<Programme^>(d->lookup("programme"));
            f->ForSemester = safe_cast<Semester^>(d->lookup("semester"));
            f->Description = d->text("desc");
            f->Amount = d->number("amount");
            String^ error;
            requireOk(f->validate(error), error);
            auto repo = gcnew FeeItemRepository();
            if (isNew)
                repo->create(f);
            else
                repo->update(f);
            Ui::audit(isNew ? "CREATE" : "UPDATE", "fee_items", f->FeeItemId, nullptr,
                      f->ForProgramme->Code + " " + f->ForSemester->getLabel() + " " + f->Description + " " +
                          f->Amount.ToString("N2"));
            return;
        }
        catch (Exception^ e)
        {
            Ui::error(e);
        }
    }
}

void FeeItemsPage::remove()
{
    auth()->demand(Permission::RecordPayment, nullptr);
    auto f = safe_cast<FeeItem^>(requireSelected("a fee item"));
    if (!Ui::confirm("Delete the fee item '" + f->Description + "' for " + f->ForProgramme->Code + "?"))
        return;
    (gcnew FeeItemRepository())->remove(f->FeeItemId);
    Ui::audit("DELETE", "fee_items", f->FeeItemId, f->Description + " " + f->Amount.ToString("N2"), nullptr);
}

void FeeItemsPage::balances()
{
    auto semester = dynamic_cast<Semester^>(semesterFilter->SelectedItem);
    if (semester == nullptr)
        throw gcnew ValidationException("Choose a semester in the Semester filter first.");
    auto report = gcnew FeeBalanceReport(semester, false);
    report->generate();
    Ui::showReport(report);
}

PaymentsPage::PaymentsPage() : GridPage("Fee payments")
{
    addPrimaryAction("+  Record payment", gcnew Action(this, &PaymentsPage::record));
    addAction("Delete", gcnew Action(this, &PaymentsPage::remove));
    search = addSearch("Student:");
}

void PaymentsPage::reload()
{
    auth()->demand(Permission::RecordPayment, nullptr);
    String^ text = search->Text->Trim()->ToLowerInvariant();
    beginRows("Date", "Receipt", "Index No.", "Student", "Semester", "Amount (GHS)", "Method", "Recorded by");
    Decimal total = Decimal::Zero;
    for each (FeePayment^ p in (gcnew FeePaymentRepository())->getAll())
    {
        if (text->Length > 0 && !p->Payer->StudentId->ToLowerInvariant()->Contains(text) &&
            !p->Payer->getFullName()->ToLowerInvariant()->Contains(text))
            continue;
        total = total + p->Amount;
        addRow(p, p->PaymentDate.ToString("dd MMM yyyy"), p->ReceiptNo, p->Payer->StudentId, p->Payer->getFullName(),
               p->ForSemester->getLabel(), p->Amount.ToString("N2"), EnumText::toText(p->Method),
               p->RecordedBy == nullptr ? "" : p->RecordedBy->Username);
    }
    endRows();
    setStatus(grid->Rows->Count.ToString() + " payments, total GHS " + total.ToString("N2"));
}

void PaymentsPage::record()
{
    auth()->demand(Permission::RecordPayment, nullptr);
    auto p = gcnew FeePayment();
    auto d = gcnew FieldDialog("Record a fee payment");
    d->addLookup("student", "Student *", (gcnew StudentRepository())->getAll(), nullptr, false);
    d->addLookup("semester", "Semester *", newestFirst(), (gcnew SemesterRepository())->getOpenForRegistration(), false);
    d->addNumber("amount", "Amount (GHS) *", Decimal::Zero, Decimal::Zero, Decimal(1000000), 2);
    d->addDate("date", "Payment date", p->PaymentDate, false);
    d->addChoice("method", "Method", EnumText::paymentMethods(), EnumText::toText(p->Method));
    d->addText("receipt", "Receipt / reference *", nullptr);
    while (d->showOk())
    {
        try
        {
            p->Payer = safe_cast<Student^>(d->lookup("student"));
            p->ForSemester = safe_cast<Semester^>(d->lookup("semester"));
            p->Amount = d->number("amount");
            p->PaymentDate = d->date("date").Value;
            p->Method = EnumText::paymentMethod(d->choice("method"));
            p->ReceiptNo = d->text("receipt");
            safe_cast<AdminStaff^>(auth()->currentPerson())->recordPayment(p); // validates, saves, audits
            Ui::info("Payment " + p->ReceiptNo + " recorded. " + p->Payer->getFullName() + " now owes GHS " +
                     p->Payer->getFeeBalance().ToString("N2") + " in total.");
            return;
        }
        catch (Exception^ e)
        {
            Ui::error(e);
        }
    }
}

void PaymentsPage::remove()
{
    auth()->demand(Permission::RecordPayment, nullptr);
    auto p = safe_cast<FeePayment^>(requireSelected("a payment"));
    if (!Ui::confirm("Delete payment " + p->ReceiptNo + " (GHS " + p->Amount.ToString("N2") + ")?"))
        return;
    (gcnew FeePaymentRepository())->remove(p->PaymentId);
    Ui::audit("DELETE", "fee_payments", p->PaymentId, p->ReceiptNo + " " + p->Payer->StudentId + " GHS " +
                                                          p->Amount.ToString("N2"), nullptr);
}

// =============================================================================
// ReportsPage (UC19, UC20 and the extra reports)
// =============================================================================
ReportsPage::ReportsPage()
{
    Dock = DockStyle::Fill;
    BackColor = Ui::Light;
    Padding = Windows::Forms::Padding(28, 18, 28, 18);

    auto heading = gcnew Label();
    heading->Text = "Reports";
    heading->Font = gcnew Drawing::Font("Segoe UI", 20.0f, FontStyle::Bold);
    heading->ForeColor = Ui::Ink;
    heading->Dock = DockStyle::Top;
    heading->Height = 46;
    auto subtitle = gcnew Label();
    subtitle->Text = "Choose a report, set its options and click Generate. Every report can be printed or exported.";
    subtitle->Font = gcnew Drawing::Font("Segoe UI", 10.0f);
    subtitle->ForeColor = Ui::Muted;
    subtitle->Dock = DockStyle::Top;
    subtitle->Height = 40;

    body = gcnew FlowLayoutPanel();
    body->Dock = DockStyle::Fill;
    body->FlowDirection = FlowDirection::TopDown;
    body->WrapContents = false;
    body->AutoScroll = true;
    Controls->Add(body);
    Controls->Add(subtitle);
    Controls->Add(heading);

    // Transcript
    Panel^ g = group("Academic transcript (UC19)",
                        "A student's courses, grades, semester GPAs, CGPA and standing. Export as an official PDF.");
    transcriptStudent = combo((gcnew StudentRepository())->getAll(), false);
    g->Controls->Add(transcriptStudent);
    auto b = gcnew Button();
    b->Text = "Generate";
    b->Size = Drawing::Size(110, 30);
    b->Location = Point(440, 52);
    b->Click += gcnew EventHandler(this, &ReportsPage::onTranscript);
    g->Controls->Add(b);

    // Graduating list
    g = group("Graduating list (UC20)",
              "Students who have earned their programme's required credits, with CGPA and class of degree.");
    graduatingProgramme = combo((gcnew ProgrammeRepository())->getAll(), true);
    graduatingProgramme->Width = 260;
    g->Controls->Add(graduatingProgramme);
    graduatingYear = gcnew NumericUpDown();
    graduatingYear->Minimum = Decimal(0);
    graduatingYear->Maximum = Decimal(2100);
    graduatingYear->Value = Decimal(0);
    graduatingYear->Location = Point(290, 53);
    graduatingYear->Width = 80;
    g->Controls->Add(graduatingYear);
    auto yearNote = gcnew Label();
    yearNote->Text = "year (0 = all)";
    yearNote->AutoSize = true;
    yearNote->Location = Point(290, 82);
    yearNote->ForeColor = Color::DimGray;
    g->Controls->Add(yearNote);
    b = gcnew Button();
    b->Text = "Generate";
    b->Size = Drawing::Size(110, 30);
    b->Location = Point(440, 52);
    b->Click += gcnew EventHandler(this, &ReportsPage::onGraduating);
    g->Controls->Add(b);

    // Fee balances
    g = group("Fee balances", "What each Active student was billed, has paid and still owes for a semester.");
    feeSemester = combo(newestFirst(), false);
    feeSemester->Width = 200;
    g->Controls->Add(feeSemester);
    feeOwingOnly = gcnew CheckBox();
    feeOwingOnly->Text = "Only students who owe";
    feeOwingOnly->AutoSize = true;
    feeOwingOnly->Checked = true;
    feeOwingOnly->Location = Point(230, 56);
    g->Controls->Add(feeOwingOnly);
    b = gcnew Button();
    b->Text = "Generate";
    b->Size = Drawing::Size(110, 30);
    b->Location = Point(440, 52);
    b->Click += gcnew EventHandler(this, &ReportsPage::onFees);
    g->Controls->Add(b);

    // Class list
    g = group("Class list", "The students registered in a course offering, with their grades and the class average.");
    classOffering = combo((gcnew CourseOfferingRepository())->getAll(), false);
    g->Controls->Add(classOffering);
    b = gcnew Button();
    b->Text = "Generate";
    b->Size = Drawing::Size(110, 30);
    b->Location = Point(440, 52);
    b->Click += gcnew EventHandler(this, &ReportsPage::onClassList);
    g->Controls->Add(b);

    // Generate buttons in the main (indigo) style
    for each (Control^ card in body->Controls)
        for each (Control^ c in card->Controls)
        {
            auto button = dynamic_cast<Button^>(c);
            if (button == nullptr)
                continue;
            Widgets::stylePrimary(button);
            button->AutoSize = false;
            button->MinimumSize = Drawing::Size(0, 0);
            button->Size = Drawing::Size(120, 34);
            button->Location = Point(500, 58);
        }
}

Panel^ ReportsPage::group(String^ title, String^ description)
{
    auto g = gcnew Card();
    g->Size = Drawing::Size(640, 124);
    g->Margin = Windows::Forms::Padding(0, 0, 0, 16);
    auto t = gcnew Label();
    t->Text = title;
    t->Font = gcnew Drawing::Font("Segoe UI Semibold", 11.5f);
    t->ForeColor = Ui::Ink;
    t->AutoSize = true;
    t->Location = Point(16, 10);
    auto l = gcnew Label();
    l->Text = description;
    l->Font = gcnew Drawing::Font("Segoe UI", 9.0f);
    l->ForeColor = Ui::Muted;
    l->Location = Point(17, 34);
    l->Size = Drawing::Size(600, 18);
    g->Controls->Add(t);
    g->Controls->Add(l);
    body->Controls->Add(g);
    return g;
}

ComboBox^ ReportsPage::combo(System::Collections::IEnumerable^ items, bool allowAll)
{
    auto c = gcnew ComboBox();
    c->DropDownStyle = ComboBoxStyle::DropDownList;
    c->Font = gcnew Drawing::Font("Segoe UI", 9.5f);
    c->Location = Point(14, 54);
    c->Width = 400;
    if (allowAll)
        c->Items->Add("All programmes");
    for each (Object^ o in items)
        c->Items->Add(o);
    if (c->Items->Count > 0)
        c->SelectedIndex = 0;
    return c;
}

void ReportsPage::onTranscript(Object^, EventArgs^)
{
    try
    {
        auto s = dynamic_cast<Student^>(transcriptStudent->SelectedItem);
        if (s == nullptr)
            throw gcnew ValidationException("Choose a student.");
        Ui::showReport(safe_cast<AdminStaff^>(auth()->currentPerson())->generateTranscript(s));
    }
    catch (Exception^ e)
    {
        Ui::error(e);
    }
}

void ReportsPage::onGraduating(Object^, EventArgs^)
{
    try
    {
        auto programme = dynamic_cast<Programme^>(graduatingProgramme->SelectedItem);
        Ui::showReport(safe_cast<AdminStaff^>(auth()->currentPerson())
                           ->generateGraduatingList(Decimal::ToInt32(graduatingYear->Value), programme));
    }
    catch (Exception^ e)
    {
        Ui::error(e);
    }
}

void ReportsPage::onFees(Object^, EventArgs^)
{
    try
    {
        auto semester = dynamic_cast<Semester^>(feeSemester->SelectedItem);
        if (semester == nullptr)
            throw gcnew ValidationException("Choose a semester.");
        auto report = gcnew FeeBalanceReport(semester, feeOwingOnly->Checked);
        report->generate();
        Ui::showReport(report);
    }
    catch (Exception^ e)
    {
        Ui::error(e);
    }
}

void ReportsPage::onClassList(Object^, EventArgs^)
{
    try
    {
        auto offering = dynamic_cast<CourseOffering^>(classOffering->SelectedItem);
        if (offering == nullptr)
            throw gcnew ValidationException("Choose a course offering.");
        auto report = gcnew ClassListReport(offering);
        report->generate();
        Ui::showReport(report);
    }
    catch (Exception^ e)
    {
        Ui::error(e);
    }
}

// =============================================================================
// AuditPage (UC23)
// =============================================================================
AuditPage::AuditPage() : GridPage("Audit log")
{
    limitFilter = addFilter("Show last:", gcnew array<String^>{"100", "500", "2000"}, 80);
    addAction("Refresh", gcnew Action(this, &AuditPage::reload));
}

void AuditPage::reload()
{
    auth()->demand(Permission::ViewAuditLog, nullptr);
    beginRows("When", "User", "Action", "Table", "Record", "Old value", "New value");
    for each (AuditEntry^ a in (gcnew AuditRepository())->getRecent(Int32::Parse(limitFilter->SelectedItem->ToString())))
        addRow(a, a->LoggedAt.ToString("yyyy-MM-dd HH:mm:ss"), a->Username, a->Action, a->TableName,
               a->RecordId > 0 ? a->RecordId.ToString() : "", a->OldValue, a->NewValue);
    endRows();
}
} // namespace UARMS
