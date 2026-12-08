// Registry pages for people: students (UC13), faculty and admin staff (UC14), logins (UC15).
#include "ui/Forms.h"
#include "ui/Widgets.h"
#include "core/Exceptions.h"
#include "data/Repositories.h"
#include "reports/Reports.h"
#include "services/AuthService.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Collections::Generic;

namespace UARMS
{
namespace
{
AuthService^ auth() { return AuthService::getInstance(); }

String^ orNull(String^ s)
{
    return String::IsNullOrWhiteSpace(s) ? nullptr : s->Trim();
}

array<String^>^ titles()
{
    return gcnew array<String^>{"", "Mr", "Mrs", "Ms", "Miss", "Dr", "Prof"};
}

/// The fields every Person has (Figure 4): one tab for personal details, one for the address.
void addPersonFields(FieldDialog^ d, Person^ p)
{
    d->addTab("Personal");
    d->addChoice("title", "Title", titles(), p->Title == nullptr ? "" : p->Title);
    d->addText("first", "First name *", p->FirstName);
    d->addText("middle", "Middle name", p->MiddleName);
    d->addText("last", "Last name *", p->LastName);
    d->addChoice("gender", "Gender", EnumText::genders(), EnumText::toText(p->PersonGender));
    d->addDate("dob", "Date of birth", p->DateOfBirth, true);
    d->addText("nationality", "Nationality", p->Nationality);
    d->addText("email", "Email *", p->Email);
    d->addText("phone", "Phone", p->Phone);
    d->addTab("Address");
    d->addText("street", "Street", p->HomeAddress->Street);
    d->addText("city", "City / town", p->HomeAddress->City);
    d->addText("region", "Region", p->HomeAddress->Region);
    d->addText("country", "Country", p->HomeAddress->Country);
}

void applyPersonFields(FieldDialog^ d, Person^ p)
{
    p->Title = orNull(d->choice("title"));
    p->FirstName = d->text("first");
    p->MiddleName = d->text("middle");
    p->LastName = d->text("last");
    p->PersonGender = EnumText::gender(d->choice("gender"));
    p->DateOfBirth = d->date("dob");
    p->Nationality = d->text("nationality");
    p->Email = d->text("email");
    p->Phone = d->text("phone");
    p->HomeAddress->Street = d->text("street");
    p->HomeAddress->City = d->text("city");
    p->HomeAddress->Region = d->text("region");
    p->HomeAddress->Country = d->text("country");
}

/// validate() is virtual: each subclass adds its own checks to Person's.
void requireValid(Person^ p)
{
    if (!p->validate())
        throw gcnew ValidationException(p->getValidationError());
}

/// e.g. "Ama Boateng" -> "aboateng"
String^ suggestUsername(Person^ p)
{
    String^ first = p->FirstName == nullptr ? "" : p->FirstName->Trim()->ToLowerInvariant();
    String^ last = p->LastName == nullptr ? "" : p->LastName->Trim()->ToLowerInvariant()->Replace(" ", "");
    return (first->Length > 0 ? first->Substring(0, 1) : "") + last;
}

Department^ findDepartment(List<Department^>^ list, Department^ wanted)
{
    if (wanted != nullptr)
        for each (Department^ d in list)
            if (d->DepartmentId == wanted->DepartmentId)
                return d;
    return nullptr;
}

Programme^ findProgramme(List<Programme^>^ list, Programme^ wanted)
{
    if (wanted != nullptr)
        for each (Programme^ p in list)
            if (p->ProgrammeId == wanted->ProgrammeId)
                return p;
    return nullptr;
}

AdminStaff^ me()
{
    return safe_cast<AdminStaff^>(auth()->currentPerson());
}
} // namespace

// =============================================================================
// StudentsPage (UC13)
// =============================================================================
StudentsPage::StudentsPage() : GridPage("Students")
{
    // New students are registered on the "Register student" page; this page lists and maintains them.
    addAction("Edit...", gcnew Action(this, &StudentsPage::edit));
    addAction("Delete", gcnew Action(this, &StudentsPage::remove));
    addAction("Transcript...", gcnew Action(this, &StudentsPage::transcript));
    addAction("Create login...", gcnew Action(this, &StudentsPage::createLogin));
    search = addSearch("Search:");
    setDefaultAction(gcnew Action(this, &StudentsPage::edit));
}

void StudentsPage::reload()
{
    auto repo = gcnew StudentRepository();
    List<Student^>^ list = String::IsNullOrWhiteSpace(search->Text) ? repo->getAll() : repo->search(search->Text->Trim());
    beginRows("Index No.", "Name", "Programme", "Level", "Status", "Admitted", "Email", "Phone");
    for each (Student^ s in list)
        addRow(s, s->StudentId, s->getFullName(), s->EnrolledProgramme->Code, s->CurrentLevel, EnumText::toText(s->Status),
               s->AdmissionYear, s->Email, s->Phone);
    endRows();
}

void StudentsPage::searchFor(String^ text)
{
    search->Text = text;
    safeReload();
}

void StudentsPage::edit()
{
    auto selected = safe_cast<Student^>(requireSelected("a student"));
    auth()->demand(Permission::ManageStudents, selected);
    Student^ s = (gcnew StudentRepository())->getById(selected->PersonId); // full, fresh copy
    FieldDialog^ d = buildForm("Edit student " + s->StudentId, s);
    while (d->showOk())
    {
        try
        {
            saveForm(d, s);
            return;
        }
        catch (Exception^ e)
        {
            Ui::error(e);
        }
    }
}

FieldDialog^ StudentsPage::buildForm(String^ title, Student^ s)
{
    List<Programme^>^ programmes = (gcnew ProgrammeRepository())->getAll();
    auto d = gcnew FieldDialog(title);
    addPersonFields(d, s);
    d->addTab("Academic");
    d->addText("index", "Index number *", s->StudentId);
    d->addLookup("programme", "Programme *", programmes, findProgramme(programmes, s->EnrolledProgramme), false);
    d->addNumber("admitted", "Admission year", Decimal(s->AdmissionYear), Decimal(1990), Decimal(2100), 0);
    d->addNumber("graduation", "Expected graduation (0 = not set)", Decimal(s->ExpectedGraduationYear), Decimal(0),
                 Decimal(2100), 0);
    d->addChoice("level", "Level", gcnew array<String^>{"100", "200", "300", "400"}, s->CurrentLevel.ToString());
    d->addChoice("status", "Status", EnumText::studentStatuses(), EnumText::toText(s->Status));
    d->addText("entry", "Entry qualification", s->EntryQualification);
    d->addText("school", "Previous school", s->PreviousSchool);
    d->addText("sponsor", "Sponsorship", s->Sponsorship);
    d->addTab("Guardian");
    d->addText("gname", "Full name", s->StudentGuardian->FullName);
    d->addText("grel", "Relationship", s->StudentGuardian->Relationship);
    d->addText("gphone", "Phone", s->StudentGuardian->Phone);
    d->addText("gemail", "Email", s->StudentGuardian->Email);
    d->addText("gjob", "Occupation", s->StudentGuardian->Occupation);
    return d;
}

void StudentsPage::saveForm(FieldDialog^ d, Student^ s)
{
    auth()->demand(Permission::ManageStudents, s);
    applyPersonFields(d, s);
    s->StudentId = d->text("index");
    s->EnrolledProgramme = safe_cast<Programme^>(d->lookup("programme"));
    s->AdmissionYear = Decimal::ToInt32(d->number("admitted"));
    s->ExpectedGraduationYear = Decimal::ToInt32(d->number("graduation"));
    s->CurrentLevel = Int32::Parse(d->choice("level"));
    s->Status = EnumText::studentStatus(d->choice("status"));
    s->EntryQualification = d->text("entry");
    s->PreviousSchool = d->text("school");
    s->Sponsorship = d->text("sponsor");
    s->StudentGuardian->FullName = d->text("gname");
    s->StudentGuardian->Relationship = d->text("grel");
    s->StudentGuardian->Phone = d->text("gphone");
    s->StudentGuardian->Email = d->text("gemail");
    s->StudentGuardian->Occupation = d->text("gjob");
    requireValid(s);
    me()->captureStudent(s); // AdminStaff::captureStudent saves and audits
}

// =============================================================================
// StudentRegistrationPage (UC13)
// =============================================================================
StudentRegistrationPage::StudentRegistrationPage()
{
    Dock = DockStyle::Fill;
    BackColor = Ui::Light;
    Padding = Windows::Forms::Padding(28, 18, 28, 18);
    auto heading = gcnew Label();
    heading->Text = "Register a new student";
    heading->Font = gcnew Drawing::Font("Segoe UI", 20.0f, Drawing::FontStyle::Bold);
    heading->ForeColor = Ui::Ink;
    heading->Dock = DockStyle::Top;
    heading->Height = 46;
    auto note = gcnew Label();
    note->Text = "Fill in each tab (fields marked * are required), then click Register student. "
                 "The new student appears on the Students page.";
    note->Font = gcnew Drawing::Font("Segoe UI", 10.0f);
    note->ForeColor = Ui::Muted;
    note->Dock = DockStyle::Top;
    note->Height = 40;
    note->Padding = Windows::Forms::Padding(3, 0, 0, 0);
    host = gcnew Card();
    host->Dock = DockStyle::Fill;
    host->Padding = Windows::Forms::Padding(16, 12, 16, 12);
    Controls->Add(host);
    Controls->Add(note);
    Controls->Add(heading);
    newForm();
}

void StudentRegistrationPage::newForm()
{
    if (form != nullptr)
    {
        host->Controls->Remove(form);
        delete form;
    }
    student = gcnew Student();
    form = StudentsPage::buildForm("Register student", student);
    form->embed("Register student", gcnew EventHandler(this, &StudentRegistrationPage::onRegister), "Clear",
                gcnew EventHandler(this, &StudentRegistrationPage::onClear));
    form->BackColor = Drawing::Color::White;
    form->Dock = DockStyle::Left;
    form->Width = 780;
    host->Controls->Add(form);
    form->Show();
}

void StudentRegistrationPage::onRegister(Object^, EventArgs^)
{
    try
    {
        StudentsPage::saveForm(form, student);
        String^ id = student->StudentId;
        if (Ui::confirm("Student " + id + " registered. Create a login for them now?"))
            AccountsPage::createFor(Role::Student, student->PersonId, suggestUsername(student), student->getFullName());
        newForm(); // ready for the next student
    }
    catch (Exception^ e)
    {
        Ui::error(e);
    }
}

void StudentRegistrationPage::onClear(Object^, EventArgs^)
{
    if (Ui::confirm("Clear the form?"))
        newForm();
}

void StudentsPage::remove()
{
    auto s = safe_cast<Student^>(requireSelected("a student"));
    auth()->demand(Permission::ManageStudents, s);
    if (!Ui::confirm("Delete " + s->ToString() + "?\n\nStudents with course or fee records cannot be deleted; "
                                                  "set their status to Withdrawn instead."))
        return;
    (gcnew StudentRepository())->remove(s->PersonId);
    Ui::audit("DELETE", "students", s->PersonId, s->ToString(), nullptr);
}

void StudentsPage::transcript()
{
    auto s = safe_cast<Student^>(requireSelected("a student"));
    Ui::showReport(me()->generateTranscript(s)); // AdminStaff::generateTranscript (UC19)
}

void StudentsPage::createLogin()
{
    auto s = safe_cast<Student^>(requireSelected("a student"));
    AccountsPage::createFor(Role::Student, s->PersonId, suggestUsername(s), s->getFullName());
}

// =============================================================================
// FacultyPage (UC14)
// =============================================================================
FacultyPage::FacultyPage() : GridPage("Faculty")
{
    addPrimaryAction("+  Add lecturer", gcnew Action(this, &FacultyPage::add));
    addAction("Edit...", gcnew Action(this, &FacultyPage::edit));
    addAction("Delete", gcnew Action(this, &FacultyPage::remove));
    addAction("Create login...", gcnew Action(this, &FacultyPage::createLogin));
    setDefaultAction(gcnew Action(this, &FacultyPage::edit));
}

void FacultyPage::reload()
{
    auto heads = gcnew Dictionary<int, String^>();
    for each (Department^ d in (gcnew DepartmentRepository())->getAll())
        if (d->Head != nullptr)
            heads[d->Head->PersonId] = d->Code;
    beginRows("Staff ID", "Name", "Department", "Rank", "Employment", "Head of", "Email", "Office", "Active");
    for each (Faculty^ f in (gcnew FacultyRepository())->getAll())
    {
        String^ head;
        heads->TryGetValue(f->PersonId, head);
        addRow(f, f->StaffId, f->getFullName(), f->HomeDepartment->Code, EnumText::toText(f->Rank),
               EnumText::toText(f->Employment), head, f->Email, f->Office, f->IsActive ? "Yes" : "No");
    }
    endRows();
}

void FacultyPage::add()
{
    editFaculty(nullptr);
}

void FacultyPage::edit()
{
    editFaculty(safe_cast<Faculty^>(requireSelected("a lecturer")));
}

void FacultyPage::editFaculty(Faculty^ f)
{
    auth()->demand(Permission::ManageStaff, f);
    bool isNew = f == nullptr;
    f = isNew ? gcnew Faculty() : (gcnew FacultyRepository())->getById(f->PersonId);

    List<Department^>^ departments = (gcnew DepartmentRepository())->getAll();
    auto quals = gcnew System::Text::StringBuilder();
    for each (Qualification^ q in f->Qualifications)
        quals->AppendLine(q->Degree + "; " + q->Institution + "; " + (q->YearAwarded > 0 ? q->YearAwarded.ToString() : ""));

    auto d = gcnew FieldDialog(isNew ? "Add lecturer" : "Edit lecturer " + f->StaffId);
    addPersonFields(d, f);
    d->addTab("Employment");
    d->addText("staff", "Staff ID *", f->StaffId);
    d->addLookup("dept", "Department *", departments, findDepartment(departments, f->HomeDepartment), false);
    d->addChoice("rank", "Academic rank", EnumText::academicRanks(), EnumText::toText(f->Rank));
    d->addChoice("employment", "Employment", EnumText::employmentTypes(), EnumText::toText(f->Employment));
    d->addDate("employed", "Date employed", f->DateEmployed, true);
    d->addText("office", "Office", f->Office);
    d->addText("special", "Specialization", f->Specialization);
    d->addCheck("active", "Active", f->IsActive);
    d->addTab("Qualifications");
    d->addText("highest", "Highest qualification", f->HighestQualification);
    auto box = d->addMultiline("quals", "Qualifications", quals->ToString());
    box->Height = 160;
    d->addNote("One per line: Degree; Institution; Year\ne.g. PhD Computer Science; University of Ghana; 2012");

    while (d->showOk())
    {
        try
        {
            applyPersonFields(d, f);
            f->StaffId = d->text("staff");
            f->HomeDepartment = safe_cast<Department^>(d->lookup("dept"));
            f->Rank = EnumText::academicRank(d->choice("rank"));
            f->Employment = EnumText::employmentType(d->choice("employment"));
            f->DateEmployed = d->date("employed");
            f->Office = d->text("office");
            f->Specialization = d->text("special");
            f->IsActive = d->isChecked("active");
            f->HighestQualification = d->text("highest");
            f->Qualifications->Clear();
            String^ lines = d->text("quals");
            if (lines != nullptr)
                for each (String^ line in lines->Split('\n'))
                {
                    if (String::IsNullOrWhiteSpace(line))
                        continue;
                    array<String^>^ parts = line->Split(';');
                    auto q = gcnew Qualification();
                    q->Degree = parts[0]->Trim();
                    q->Institution = parts->Length > 1 ? parts[1]->Trim() : "";
                    int year = 0;
                    if (parts->Length > 2)
                        Int32::TryParse(parts[2]->Trim(), year);
                    q->YearAwarded = year;
                    f->Qualifications->Add(q);
                }
            requireValid(f);
            auto repo = gcnew FacultyRepository();
            if (isNew)
            {
                repo->create(f);
                Ui::audit("CREATE", "faculty", f->PersonId, nullptr, f->StaffId + " " + f->getFullName());
                if (Ui::confirm("Lecturer " + f->StaffId + " added. Create a login for them now?"))
                    AccountsPage::createFor(Role::Lecturer, f->PersonId, suggestUsername(f), f->getFullName());
            }
            else
            {
                repo->update(f);
                Ui::audit("UPDATE", "faculty", f->PersonId, nullptr, f->StaffId + " " + f->getFullName());
            }
            return;
        }
        catch (Exception^ e)
        {
            Ui::error(e);
        }
    }
}

void FacultyPage::remove()
{
    auto f = safe_cast<Faculty^>(requireSelected("a lecturer"));
    auth()->demand(Permission::ManageStaff, f);
    if (!Ui::confirm("Delete " + f->getFullName() + "?\n\nLecturers who head a department or teach courses cannot "
                                                    "be deleted; untick Active instead."))
        return;
    (gcnew FacultyRepository())->remove(f->PersonId);
    Ui::audit("DELETE", "faculty", f->PersonId, f->StaffId + " " + f->getFullName(), nullptr);
}

void FacultyPage::createLogin()
{
    auto f = safe_cast<Faculty^>(requireSelected("a lecturer"));
    AccountsPage::createFor(Role::Lecturer, f->PersonId, suggestUsername(f), f->getFullName());
}

// =============================================================================
// AdminStaffPage (UC14)
// =============================================================================
AdminStaffPage::AdminStaffPage() : GridPage("Admin staff")
{
    addPrimaryAction("+  Add staff member", gcnew Action(this, &AdminStaffPage::add));
    addAction("Edit...", gcnew Action(this, &AdminStaffPage::edit));
    addAction("Delete", gcnew Action(this, &AdminStaffPage::remove));
    addAction("Create login...", gcnew Action(this, &AdminStaffPage::createLogin));
    setDefaultAction(gcnew Action(this, &AdminStaffPage::edit));
}

void AdminStaffPage::reload()
{
    beginRows("Staff ID", "Name", "Job title", "Unit", "Email", "Phone", "Active");
    for each (AdminStaff^ a in (gcnew AdminStaffRepository())->getAll())
        addRow(a, a->StaffId, a->getFullName(), a->JobTitle, EnumText::toText(a->Unit), a->Email, a->Phone,
               a->IsActive ? "Yes" : "No");
    endRows();
}

void AdminStaffPage::add()
{
    editStaff(nullptr);
}

void AdminStaffPage::edit()
{
    editStaff(requireSelected("a staff member"));
}

void AdminStaffPage::editStaff(Object^ item)
{
    auth()->demand(Permission::ManageStaff, item);
    auto a = safe_cast<AdminStaff^>(item);
    bool isNew = a == nullptr;
    a = isNew ? gcnew AdminStaff() : (gcnew AdminStaffRepository())->getById(a->PersonId);

    auto d = gcnew FieldDialog(isNew ? "Add admin staff" : "Edit " + a->StaffId);
    addPersonFields(d, a);
    d->addTab("Employment");
    d->addText("staff", "Staff ID *", a->StaffId);
    d->addText("job", "Job title", a->JobTitle);
    d->addChoice("unit", "Unit", EnumText::adminUnits(), EnumText::toText(a->Unit));
    d->addDate("employed", "Date employed", a->DateEmployed, true);
    d->addText("highest", "Highest qualification", a->HighestQualification);
    d->addCheck("active", "Active", a->IsActive);
    while (d->showOk())
    {
        try
        {
            applyPersonFields(d, a);
            a->StaffId = d->text("staff");
            a->JobTitle = d->text("job");
            a->Unit = EnumText::adminUnit(d->choice("unit"));
            a->DateEmployed = d->date("employed");
            a->HighestQualification = d->text("highest");
            a->IsActive = d->isChecked("active");
            requireValid(a);
            auto repo = gcnew AdminStaffRepository();
            if (isNew)
            {
                repo->create(a);
                Ui::audit("CREATE", "admin_staff", a->PersonId, nullptr, a->StaffId + " " + a->getFullName());
                if (Ui::confirm(a->StaffId + " added. Create a login for them now?"))
                    AccountsPage::createFor(Role::Admin, a->PersonId, suggestUsername(a), a->getFullName());
            }
            else
            {
                repo->update(a);
                Ui::audit("UPDATE", "admin_staff", a->PersonId, nullptr, a->StaffId + " " + a->getFullName());
            }
            return;
        }
        catch (Exception^ e)
        {
            Ui::error(e);
        }
    }
}

void AdminStaffPage::remove()
{
    auto a = safe_cast<AdminStaff^>(requireSelected("a staff member"));
    auth()->demand(Permission::ManageStaff, a);
    if (a->PersonId == auth()->currentPerson()->PersonId)
        throw gcnew ValidationException("You cannot delete yourself.");
    if (!Ui::confirm("Delete " + a->getFullName() + " and their login?"))
        return;
    (gcnew AdminStaffRepository())->remove(a->PersonId);
    Ui::audit("DELETE", "admin_staff", a->PersonId, a->StaffId + " " + a->getFullName(), nullptr);
}

void AdminStaffPage::createLogin()
{
    auto a = safe_cast<AdminStaff^>(requireSelected("a staff member"));
    AccountsPage::createFor(Role::Admin, a->PersonId, suggestUsername(a), a->getFullName());
}

// =============================================================================
// AccountsPage (UC15)
// =============================================================================
AccountsPage::AccountsPage() : GridPage("User accounts")
{
    addAction("Reset password...", gcnew Action(this, &AccountsPage::resetPassword));
    addAction("Enable / unlock", gcnew Action(this, &AccountsPage::enable));
    addAction("Disable", gcnew Action(this, &AccountsPage::disable));
    addAction("Delete", gcnew Action(this, &AccountsPage::remove));
    auto note = gcnew Label();
    note->Text = "Logins are created from the Students, Faculty and Admin staff pages. An account is locked after " +
                 UserAccount::MaxFailedAttempts.ToString() + " wrong passwords.";
    note->ForeColor = Drawing::Color::DimGray;
    note->Height = 24;
    addBottom(note);
}

void AccountsPage::reload()
{
    auth()->demand(Permission::ManageAccounts, nullptr);
    beginRows("ID", "Username", "Role", "Belongs to", "Active", "Failed attempts", "Last login");
    for each (UserAccount^ u in (gcnew UserAccountRepository())->getAll())
        addRow(u, u->UserId, u->Username, EnumText::toText(u->AccountRole), u->OwnerName, u->IsActive ? "Yes" : "LOCKED",
               u->FailedAttempts, Ui::dateTime(u->LastLogin));
    endRows();
}

void AccountsPage::createFor(Role role, int personId, String^ suggested, String^ name)
{
    auth()->demand(Permission::ManageAccounts, nullptr);
    auto repo = gcnew UserAccountRepository();
    UserAccount^ existing = repo->getForPerson(role, personId);
    if (existing != nullptr)
        throw gcnew ValidationException(name + " already has the login '" + existing->Username + "'.");

    auto d = gcnew FieldDialog("Create login for " + name);
    d->addText("username", "Username", suggested);
    d->addPassword("password", "Password");
    d->addPassword("again", "Password again");
    d->addNote("At least 6 characters, with a letter and a digit.");
    while (d->showOk())
    {
        try
        {
            if (!String::Equals(d->text("password"), d->text("again")))
                throw gcnew ValidationException("The two passwords are different.");
            auto u = gcnew UserAccount();
            u->Username = d->text("username");
            u->AccountRole = role;
            if (role == Role::Student)
                u->StudentKey = personId;
            else if (role == Role::Admin)
                u->AdminKey = personId;
            else
                u->FacultyKey = personId;
            u->setPassword(d->text("password"));
            repo->create(u);
            Ui::audit("CREATE", "user_accounts", u->UserId, nullptr, u->Username + " (" + EnumText::toText(role) + ")");
            Ui::info("Login '" + u->Username + "' created for " + name + ".");
            return;
        }
        catch (Exception^ e)
        {
            Ui::error(e);
        }
    }
}

void AccountsPage::resetPassword()
{
    auto u = safe_cast<UserAccount^>(requireSelected("an account"));
    auto d = gcnew FieldDialog("Reset password for " + u->Username);
    d->addPassword("password", "New password");
    d->addPassword("again", "New password again");
    d->addNote("This also unlocks the account.");
    while (d->showOk())
    {
        try
        {
            if (!String::Equals(d->text("password"), d->text("again")))
                throw gcnew ValidationException("The two passwords are different.");
            auto repo = gcnew UserAccountRepository();
            UserAccount^ fresh = repo->getById(u->UserId);
            fresh->setPassword(d->text("password"));
            fresh->IsActive = true;
            fresh->FailedAttempts = 0;
            repo->update(fresh);
            Ui::audit("PASSWORD", "user_accounts", u->UserId, nullptr, "reset by Registry for " + u->Username);
            return;
        }
        catch (Exception^ e)
        {
            Ui::error(e);
        }
    }
}

void AccountsPage::enable()
{
    auto u = safe_cast<UserAccount^>(requireSelected("an account"));
    auto repo = gcnew UserAccountRepository();
    UserAccount^ fresh = repo->getById(u->UserId);
    fresh->IsActive = true;
    fresh->FailedAttempts = 0;
    repo->update(fresh);
    Ui::audit("UPDATE", "user_accounts", u->UserId, "disabled", "enabled " + u->Username);
}

void AccountsPage::disable()
{
    auto u = safe_cast<UserAccount^>(requireSelected("an account"));
    if (u->UserId == auth()->currentUser()->UserId)
        throw gcnew ValidationException("You cannot disable your own account.");
    auto repo = gcnew UserAccountRepository();
    UserAccount^ fresh = repo->getById(u->UserId);
    fresh->deactivate();
    repo->update(fresh);
    Ui::audit("UPDATE", "user_accounts", u->UserId, "enabled", "disabled " + u->Username);
}

void AccountsPage::remove()
{
    auto u = safe_cast<UserAccount^>(requireSelected("an account"));
    if (u->UserId == auth()->currentUser()->UserId)
        throw gcnew ValidationException("You cannot delete your own account.");
    if (!Ui::confirm("Delete the login '" + u->Username + "'? The person's records are kept."))
        return;
    (gcnew UserAccountRepository())->remove(u->UserId);
    Ui::audit("DELETE", "user_accounts", u->UserId, u->Username, nullptr);
}
} // namespace UARMS
