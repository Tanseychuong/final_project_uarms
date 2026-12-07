// Repositories for the Person hierarchy and user accounts:
// StudentRepository, FacultyRepository, AdminStaffRepository, UserAccountRepository.
#include "data/Repositories.h"
#include "core/Exceptions.h"
#include "data/DatabaseManager.h"

using namespace System;
using namespace System::Data;
using namespace System::Collections::Generic;

namespace UARMS
{
namespace
{
DatabaseManager^ db() { return DatabaseManager::getInstance(); }

// The Person columns are identical in students, faculty and admin_staff.
String^ personColumns()
{
    return "title, first_name, middle_name, last_name, gender, date_of_birth, nationality, email, phone, "
           "street, city, region, country";
}
String^ personAssignments()
{
    return "title = @p0, first_name = @p1, middle_name = @p2, last_name = @p3, gender = @p4, date_of_birth = @p5, "
           "nationality = @p6, email = @p7, phone = @p8, street = @p9, city = @p10, region = @p11, country = @p12";
}
/// Values for @p0..@p12 in personColumns() order, followed by extra values.
array<Object^>^ personValues(Person^ p, array<Object^>^ extra)
{
    auto values = gcnew List<Object^>();
    values->Add(Db::orNull(p->Title));
    values->Add(p->FirstName->Trim());
    values->Add(Db::orNull(p->MiddleName));
    values->Add(p->LastName->Trim());
    values->Add(Db::orNull(EnumText::toText(p->PersonGender)));
    values->Add(Db::dateOrNull(p->DateOfBirth));
    values->Add(Db::orNull(p->Nationality));
    values->Add(p->Email->Trim());
    values->Add(Db::orNull(p->Phone));
    values->Add(Db::orNull(p->HomeAddress->Street));
    values->Add(Db::orNull(p->HomeAddress->City));
    values->Add(Db::orNull(p->HomeAddress->Region));
    values->Add(Db::orNull(p->HomeAddress->Country));
    values->AddRange(extra);
    return values->ToArray();
}
void readPerson(Person^ p, DataRow^ r)
{
    p->Title = Db::text(r, "title");
    p->FirstName = Db::text(r, "first_name");
    p->MiddleName = Db::text(r, "middle_name");
    p->LastName = Db::text(r, "last_name");
    p->PersonGender = EnumText::gender(Db::text(r, "gender"));
    p->DateOfBirth = Db::toDate(r, "date_of_birth");
    p->Nationality = Db::text(r, "nationality");
    p->Email = Db::text(r, "email");
    p->Phone = Db::text(r, "phone");
    p->HomeAddress->Street = Db::text(r, "street");
    p->HomeAddress->City = Db::text(r, "city");
    p->HomeAddress->Region = Db::text(r, "region");
    p->HomeAddress->Country = Db::text(r, "country");
}
void requireValid(Person^ p)
{
    if (!p->validate())
        throw gcnew ValidationException(p->getValidationError());
}
/// "@p13, @p14, ..." for the extra values after the 13 person columns.
String^ markers(int first, int count)
{
    auto parts = gcnew List<String^>();
    for (int i = 0; i < count; ++i)
        parts->Add("@p" + (first + i).ToString());
    return String::Join(", ", parts);
}
} // namespace

// =============================================================================
// StudentRepository
// =============================================================================
String^ StudentRepository::selectSql()
{
    return "SELECT s.*, p.code AS programme_code, p.name AS programme_name, p.degree_awarded, p.required_credits, "
           "p.department_id FROM students s JOIN programmes p ON p.programme_id = s.programme_id ";
}

Student^ StudentRepository::fromRow(DataRow^ r)
{
    auto s = gcnew Student();
    s->PersonId = Db::toInt(r, "student_id");
    readPerson(s, r);
    s->StudentId = Db::text(r, "index_number");
    s->AdmissionYear = Db::toInt(r, "admission_year");
    s->ExpectedGraduationYear = Db::toInt(r, "expected_graduation_year");
    s->CurrentLevel = Db::toInt(r, "current_level");
    s->Status = EnumText::studentStatus(Db::text(r, "status"));
    s->EntryQualification = Db::text(r, "entry_qualification");
    s->PreviousSchool = Db::text(r, "previous_school");
    s->Sponsorship = Db::text(r, "sponsorship");
    s->StudentGuardian->FullName = Db::text(r, "guardian_name");
    s->StudentGuardian->Relationship = Db::text(r, "guardian_relationship");
    s->StudentGuardian->Phone = Db::text(r, "guardian_phone");
    s->StudentGuardian->Email = Db::text(r, "guardian_email");
    s->StudentGuardian->Occupation = Db::text(r, "guardian_occupation");

    auto programme = gcnew Programme();
    programme->ProgrammeId = Db::toInt(r, "programme_id");
    programme->Code = Db::text(r, "programme_code");
    programme->Name = Db::text(r, "programme_name");
    programme->DegreeAwarded = Db::text(r, "degree_awarded");
    programme->RequiredCredits = Db::toDouble(r, "required_credits");
    programme->OwningDepartment = gcnew Department();
    programme->OwningDepartment->DepartmentId = Db::toInt(r, "department_id");
    s->EnrolledProgramme = programme;
    return s;
}

List<Student^>^ StudentRepository::list(DataTable^ t)
{
    auto out = gcnew List<Student^>();
    for each (DataRow^ r in t->Rows)
        out->Add(fromRow(r));
    return out;
}

static array<Object^>^ studentExtra(Student^ s)
{
    return gcnew array<Object^>{s->StudentId->Trim(),
                                s->EnrolledProgramme->ProgrammeId,
                                s->AdmissionYear,
                                s->ExpectedGraduationYear > 0 ? (Object^)s->ExpectedGraduationYear : nullptr,
                                s->CurrentLevel,
                                EnumText::toText(s->Status),
                                Db::orNull(s->EntryQualification),
                                Db::orNull(s->PreviousSchool),
                                Db::orNull(s->Sponsorship),
                                Db::orNull(s->StudentGuardian->FullName),
                                Db::orNull(s->StudentGuardian->Relationship),
                                Db::orNull(s->StudentGuardian->Phone),
                                Db::orNull(s->StudentGuardian->Email),
                                Db::orNull(s->StudentGuardian->Occupation)};
}

int StudentRepository::create(Student^ s)
{
    requireValid(s);
    db()->execute("INSERT INTO students (" + personColumns() +
                      ", index_number, programme_id, admission_year, expected_graduation_year, current_level, status, "
                      "entry_qualification, previous_school, sponsorship, guardian_name, guardian_relationship, "
                      "guardian_phone, guardian_email, guardian_occupation) VALUES (" +
                      markers(0, 27) + ")",
                  personValues(s, studentExtra(s)));
    s->PersonId = db()->lastInsertId();
    return s->PersonId;
}

void StudentRepository::update(Student^ s)
{
    requireValid(s);
    auto values = gcnew List<Object^>(personValues(s, studentExtra(s)));
    values->Add(s->PersonId);
    db()->execute("UPDATE students SET " + personAssignments() +
                      ", index_number = @p13, programme_id = @p14, admission_year = @p15, "
                      "expected_graduation_year = @p16, current_level = @p17, status = @p18, entry_qualification = @p19, "
                      "previous_school = @p20, sponsorship = @p21, guardian_name = @p22, guardian_relationship = @p23, "
                      "guardian_phone = @p24, guardian_email = @p25, guardian_occupation = @p26 WHERE student_id = @p27",
                  values->ToArray());
}

void StudentRepository::remove(int id)
{
    db()->execute("DELETE FROM students WHERE student_id = @p0", id);
}

Student^ StudentRepository::getById(int id)
{
    DataTable^ t = db()->query(selectSql() + "WHERE s.student_id = @p0", id);
    return t->Rows->Count == 0 ? nullptr : fromRow(t->Rows[0]);
}

Student^ StudentRepository::getByIndexNumber(String^ indexNumber)
{
    DataTable^ t = db()->query(selectSql() + "WHERE s.index_number = @p0", indexNumber);
    return t->Rows->Count == 0 ? nullptr : fromRow(t->Rows[0]);
}

List<Student^>^ StudentRepository::getAll()
{
    return list(db()->query(selectSql() + "ORDER BY s.last_name, s.first_name"));
}

List<Student^>^ StudentRepository::getByProgramme(int programmeId)
{
    return list(db()->query(selectSql() + "WHERE s.programme_id = @p0 ORDER BY s.last_name, s.first_name", programmeId));
}

List<Student^>^ StudentRepository::search(String^ text)
{
    String^ like = "%" + (text == nullptr ? "" : text->Trim()) + "%";
    return list(db()->query(selectSql() +
                                "WHERE CONCAT_WS(' ', s.first_name, s.middle_name, s.last_name) LIKE @p0 "
                                "OR s.email LIKE @p0 OR s.index_number LIKE @p0 ORDER BY s.last_name, s.first_name",
                            like));
}

// =============================================================================
// FacultyRepository
// =============================================================================
String^ FacultyRepository::selectSql()
{
    return "SELECT f.*, d.code AS department_code, d.name AS department_name FROM faculty f "
           "JOIN departments d ON d.department_id = f.department_id ";
}

void FacultyRepository::fill(Faculty^ f, DataRow^ r)
{
    f->PersonId = Db::toInt(r, "faculty_id");
    readPerson(f, r);
    f->StaffId = Db::text(r, "staff_id");
    f->Rank = EnumText::academicRank(Db::text(r, "academic_rank"));
    f->HighestQualification = Db::text(r, "highest_qualification");
    f->Specialization = Db::text(r, "specialization");
    f->Employment = EnumText::employmentType(Db::text(r, "employment_type"));
    f->DateEmployed = Db::toDate(r, "date_employed");
    f->Office = Db::text(r, "office");
    f->IsActive = Db::toBool(r, "is_active");
    auto d = gcnew Department();
    d->DepartmentId = Db::toInt(r, "department_id");
    d->Code = Db::text(r, "department_code");
    d->Name = Db::text(r, "department_name");
    f->HomeDepartment = d;
}

List<Faculty^>^ FacultyRepository::list(DataTable^ t)
{
    auto out = gcnew List<Faculty^>();
    for each (DataRow^ r in t->Rows)
    {
        auto f = gcnew Faculty();
        fill(f, r);
        out->Add(f);
    }
    return out;
}

void FacultyRepository::loadQualifications(Faculty^ f)
{
    f->Qualifications->Clear();
    for each (DataRow^ r in db()->query("SELECT * FROM faculty_qualifications WHERE faculty_id = @p0 "
                                        "ORDER BY year_awarded DESC", f->PersonId)->Rows)
    {
        auto q = gcnew Qualification();
        q->QualificationId = Db::toInt(r, "qualification_id");
        q->Degree = Db::text(r, "degree");
        q->Institution = Db::text(r, "institution");
        q->YearAwarded = Db::toInt(r, "year_awarded");
        f->Qualifications->Add(q);
    }
}

void FacultyRepository::saveQualifications(Faculty^ f)
{
    db()->execute("DELETE FROM faculty_qualifications WHERE faculty_id = @p0", f->PersonId);
    for each (Qualification^ q in f->Qualifications)
        db()->execute("INSERT INTO faculty_qualifications (faculty_id, degree, institution, year_awarded) "
                      "VALUES (@p0, @p1, @p2, @p3)",
                      f->PersonId, q->Degree, q->Institution, q->YearAwarded > 0 ? (Object^)q->YearAwarded : nullptr);
}

static array<Object^>^ facultyExtra(Faculty^ f)
{
    return gcnew array<Object^>{f->StaffId->Trim(),
                                EnumText::toText(f->Rank),
                                f->HomeDepartment->DepartmentId,
                                Db::orNull(f->HighestQualification),
                                Db::orNull(f->Specialization),
                                EnumText::toText(f->Employment),
                                Db::dateOrNull(f->DateEmployed),
                                Db::orNull(f->Office),
                                f->IsActive};
}

int FacultyRepository::create(Faculty^ f)
{
    requireValid(f);
    DbTransaction tx;
    db()->execute("INSERT INTO faculty (" + personColumns() +
                      ", staff_id, academic_rank, department_id, highest_qualification, specialization, "
                      "employment_type, date_employed, office, is_active) VALUES (" +
                      markers(0, 22) + ")",
                  personValues(f, facultyExtra(f)));
    f->PersonId = db()->lastInsertId();
    saveQualifications(f);
    tx.commit();
    return f->PersonId;
}

void FacultyRepository::update(Faculty^ f)
{
    requireValid(f);
    DbTransaction tx;
    auto values = gcnew List<Object^>(personValues(f, facultyExtra(f)));
    values->Add(f->PersonId);
    db()->execute("UPDATE faculty SET " + personAssignments() +
                      ", staff_id = @p13, academic_rank = @p14, department_id = @p15, highest_qualification = @p16, "
                      "specialization = @p17, employment_type = @p18, date_employed = @p19, office = @p20, "
                      "is_active = @p21 WHERE faculty_id = @p22",
                  values->ToArray());
    saveQualifications(f);
    tx.commit();
}

void FacultyRepository::remove(int id)
{
    db()->execute("DELETE FROM faculty WHERE faculty_id = @p0", id);
}

Faculty^ FacultyRepository::getById(int id)
{
    DataTable^ t = db()->query(selectSql() + "WHERE f.faculty_id = @p0", id);
    if (t->Rows->Count == 0)
        return nullptr;
    auto f = gcnew Faculty();
    fill(f, t->Rows[0]);
    loadQualifications(f);
    return f;
}

Faculty^ FacultyRepository::getAsRole(int id)
{
    DataTable^ t = db()->query(selectSql() + "WHERE f.faculty_id = @p0", id);
    if (t->Rows->Count == 0)
        return nullptr;
    Department^ headed = getHeadedDepartment(id);
    Faculty^ f;
    if (headed != nullptr)
    {
        auto head = gcnew HeadOfDepartment();
        head->HeadedDepartment = headed;
        f = head;
    }
    else
    {
        f = gcnew Faculty();
    }
    fill(f, t->Rows[0]);
    loadQualifications(f);
    return f;
}

List<Faculty^>^ FacultyRepository::getAll()
{
    return list(db()->query(selectSql() + "ORDER BY f.last_name, f.first_name"));
}

List<Faculty^>^ FacultyRepository::getByDepartment(int departmentId)
{
    return list(db()->query(selectSql() + "WHERE f.department_id = @p0 ORDER BY f.last_name", departmentId));
}

Department^ FacultyRepository::getHeadedDepartment(int facultyId)
{
    DataTable^ t = db()->query("SELECT department_id FROM departments WHERE head_faculty_id = @p0 LIMIT 1", facultyId);
    return t->Rows->Count == 0 ? nullptr : (gcnew DepartmentRepository())->getById(Db::toInt(t->Rows[0], "department_id"));
}

// =============================================================================
// AdminStaffRepository
// =============================================================================
AdminStaff^ AdminStaffRepository::fromRow(DataRow^ r)
{
    auto a = gcnew AdminStaff();
    a->PersonId = Db::toInt(r, "admin_id");
    readPerson(a, r);
    a->StaffId = Db::text(r, "staff_id");
    a->JobTitle = Db::text(r, "job_title");
    a->Unit = EnumText::adminUnit(Db::text(r, "unit"));
    a->DateEmployed = Db::toDate(r, "date_employed");
    a->HighestQualification = Db::text(r, "highest_qualification");
    a->IsActive = Db::toBool(r, "is_active");
    return a;
}

static array<Object^>^ adminExtra(AdminStaff^ a)
{
    return gcnew array<Object^>{a->StaffId->Trim(), Db::orNull(a->JobTitle), EnumText::toText(a->Unit),
                                Db::dateOrNull(a->DateEmployed), Db::orNull(a->HighestQualification), a->IsActive};
}

int AdminStaffRepository::create(AdminStaff^ a)
{
    requireValid(a);
    db()->execute("INSERT INTO admin_staff (" + personColumns() +
                      ", staff_id, job_title, unit, date_employed, highest_qualification, is_active) VALUES (" +
                      markers(0, 19) + ")",
                  personValues(a, adminExtra(a)));
    a->PersonId = db()->lastInsertId();
    return a->PersonId;
}

void AdminStaffRepository::update(AdminStaff^ a)
{
    requireValid(a);
    auto values = gcnew List<Object^>(personValues(a, adminExtra(a)));
    values->Add(a->PersonId);
    db()->execute("UPDATE admin_staff SET " + personAssignments() +
                      ", staff_id = @p13, job_title = @p14, unit = @p15, date_employed = @p16, "
                      "highest_qualification = @p17, is_active = @p18 WHERE admin_id = @p19",
                  values->ToArray());
}

void AdminStaffRepository::remove(int id)
{
    db()->execute("DELETE FROM admin_staff WHERE admin_id = @p0", id);
}

AdminStaff^ AdminStaffRepository::getById(int id)
{
    DataTable^ t = db()->query("SELECT * FROM admin_staff WHERE admin_id = @p0", id);
    return t->Rows->Count == 0 ? nullptr : fromRow(t->Rows[0]);
}

List<AdminStaff^>^ AdminStaffRepository::getAll()
{
    auto out = gcnew List<AdminStaff^>();
    for each (DataRow^ r in db()->query("SELECT * FROM admin_staff ORDER BY last_name, first_name")->Rows)
        out->Add(fromRow(r));
    return out;
}

// =============================================================================
// UserAccountRepository
// =============================================================================
String^ UserAccountRepository::selectSql()
{
    return "SELECT u.*, COALESCE(CONCAT(s.first_name, ' ', s.last_name), CONCAT(f.first_name, ' ', f.last_name), "
           "CONCAT(a.first_name, ' ', a.last_name)) AS owner_name FROM user_accounts u "
           "LEFT JOIN students s ON s.student_id = u.student_id "
           "LEFT JOIN faculty f ON f.faculty_id = u.faculty_id "
           "LEFT JOIN admin_staff a ON a.admin_id = u.admin_id ";
}

UserAccount^ UserAccountRepository::fromRow(DataRow^ r)
{
    auto u = gcnew UserAccount();
    u->UserId = Db::toInt(r, "user_id");
    u->Username = Db::text(r, "username");
    u->PasswordHash = Db::text(r, "password_hash");
    u->PasswordSalt = Db::text(r, "password_salt");
    String^ role = Db::text(r, "role");
    u->AccountRole = role == "Admin" ? Role::Admin : role == "Lecturer" ? Role::Lecturer : Role::Student;
    u->StudentKey = Db::toInt(r, "student_id");
    u->FacultyKey = Db::toInt(r, "faculty_id");
    u->AdminKey = Db::toInt(r, "admin_id");
    u->IsActive = Db::toBool(r, "is_active");
    u->FailedAttempts = Db::toInt(r, "failed_attempts");
    if (!Db::isNull(r, "last_login"))
        u->LastLogin = Convert::ToDateTime(r["last_login"]);
    u->OwnerName = Db::text(r, "owner_name");
    return u;
}

/// Heads of department are stored as 'Lecturer'; headship comes from departments.head_faculty_id.
static String^ dbRole(Role role)
{
    return role == Role::Admin ? "Admin" : role == Role::Student ? "Student" : "Lecturer";
}

int UserAccountRepository::create(UserAccount^ u)
{
    if (String::IsNullOrWhiteSpace(u->Username) || u->Username->Trim()->Length < 3)
        throw gcnew ValidationException("Username must be at least 3 characters.");
    int links = (u->StudentKey > 0 ? 1 : 0) + (u->FacultyKey > 0 ? 1 : 0) + (u->AdminKey > 0 ? 1 : 0);
    if (links != 1)
        throw gcnew ValidationException("A login must belong to exactly one student, lecturer or admin.");
    if (String::IsNullOrEmpty(u->PasswordHash))
        throw gcnew ValidationException("Set a password first.");
    db()->execute("INSERT INTO user_accounts (username, password_hash, password_salt, role, student_id, faculty_id, "
                  "admin_id, is_active, failed_attempts) VALUES (@p0, @p1, @p2, @p3, @p4, @p5, @p6, @p7, @p8)",
                  u->Username->Trim(), u->PasswordHash, u->PasswordSalt, dbRole(u->AccountRole),
                  Db::idOrNull(u->StudentKey), Db::idOrNull(u->FacultyKey), Db::idOrNull(u->AdminKey), u->IsActive,
                  u->FailedAttempts);
    u->UserId = db()->lastInsertId();
    return u->UserId;
}

void UserAccountRepository::update(UserAccount^ u)
{
    db()->execute("UPDATE user_accounts SET username = @p0, password_hash = @p1, password_salt = @p2, is_active = @p3, "
                  "failed_attempts = @p4, last_login = @p5 WHERE user_id = @p6",
                  u->Username->Trim(), u->PasswordHash, u->PasswordSalt, u->IsActive, u->FailedAttempts,
                  u->LastLogin.HasValue ? (Object^)u->LastLogin.Value : nullptr, u->UserId);
}

void UserAccountRepository::remove(int id)
{
    db()->execute("DELETE FROM user_accounts WHERE user_id = @p0", id);
}

UserAccount^ UserAccountRepository::getById(int id)
{
    DataTable^ t = db()->query(selectSql() + "WHERE u.user_id = @p0", id);
    return t->Rows->Count == 0 ? nullptr : fromRow(t->Rows[0]);
}

UserAccount^ UserAccountRepository::getByUsername(String^ username)
{
    DataTable^ t = db()->query(selectSql() + "WHERE u.username = @p0", username);
    return t->Rows->Count == 0 ? nullptr : fromRow(t->Rows[0]);
}

UserAccount^ UserAccountRepository::getForPerson(Role role, int personId)
{
    String^ column = role == Role::Student ? "student_id" : role == Role::Admin ? "admin_id" : "faculty_id";
    DataTable^ t = db()->query(selectSql() + "WHERE u." + column + " = @p0", personId);
    return t->Rows->Count == 0 ? nullptr : fromRow(t->Rows[0]);
}

String^ UserAccountRepository::getOwnerName(int userId)
{
    UserAccount^ u = getById(userId);
    return u == nullptr ? "" : u->OwnerName;
}

List<UserAccount^>^ UserAccountRepository::getAll()
{
    auto out = gcnew List<UserAccount^>();
    for each (DataRow^ r in db()->query(selectSql() + "ORDER BY u.role, u.username")->Rows)
        out->Add(fromRow(r));
    return out;
}
} // namespace UARMS
