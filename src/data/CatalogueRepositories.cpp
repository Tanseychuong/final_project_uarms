// Repositories for the academic catalogue:
// DepartmentRepository, ProgrammeRepository, CourseRepository,
// SemesterRepository, CourseOfferingRepository.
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

void requireValid(bool ok, String^ error)
{
    if (!ok)
        throw gcnew ValidationException(error);
}

/// A lightweight Faculty holding only id and name (for heads and lecturers shown in lists).
Faculty^ facultyRef(DataRow^ r, String^ idColumn, String^ nameColumn)
{
    if (Db::isNull(r, idColumn))
        return nullptr;
    auto f = gcnew Faculty();
    f->PersonId = Db::toInt(r, idColumn);
    String^ name = Db::text(r, nameColumn);
    int space = name->LastIndexOf(' ');
    f->FirstName = space > 0 ? name->Substring(0, space) : name;
    f->LastName = space > 0 ? name->Substring(space + 1) : "";
    return f;
}
} // namespace

// =============================================================================
// DepartmentRepository
// =============================================================================
Department^ DepartmentRepository::fromRow(DataRow^ r)
{
    auto d = gcnew Department();
    d->DepartmentId = Db::toInt(r, "department_id");
    d->Code = Db::text(r, "code");
    d->Name = Db::text(r, "name");
    d->Head = facultyRef(r, "head_faculty_id", "head_name");
    return d;
}

static String^ departmentSelect()
{
    return "SELECT d.*, CONCAT(f.first_name, ' ', f.last_name) AS head_name FROM departments d "
           "LEFT JOIN faculty f ON f.faculty_id = d.head_faculty_id ";
}

int DepartmentRepository::create(Department^ d)
{
    String^ error;
    requireValid(d->validate(error), error);
    db()->execute("INSERT INTO departments (code, name, head_faculty_id) VALUES (@p0, @p1, @p2)", d->Code->Trim(),
                  d->Name->Trim(), d->Head == nullptr ? nullptr : (Object^)d->Head->PersonId);
    d->DepartmentId = db()->lastInsertId();
    return d->DepartmentId;
}

void DepartmentRepository::update(Department^ d)
{
    String^ error;
    requireValid(d->validate(error), error);
    db()->execute("UPDATE departments SET code = @p0, name = @p1, head_faculty_id = @p2 WHERE department_id = @p3",
                  d->Code->Trim(), d->Name->Trim(), d->Head == nullptr ? nullptr : (Object^)d->Head->PersonId,
                  d->DepartmentId);
}

void DepartmentRepository::remove(int id)
{
    db()->execute("DELETE FROM departments WHERE department_id = @p0", id);
}

Department^ DepartmentRepository::getById(int id)
{
    DataTable^ t = db()->query(departmentSelect() + "WHERE d.department_id = @p0", id);
    return t->Rows->Count == 0 ? nullptr : fromRow(t->Rows[0]);
}

List<Department^>^ DepartmentRepository::getAll()
{
    auto out = gcnew List<Department^>();
    for each (DataRow^ r in db()->query(departmentSelect() + "ORDER BY d.code")->Rows)
        out->Add(fromRow(r));
    return out;
}

// =============================================================================
// ProgrammeRepository
// =============================================================================
Programme^ ProgrammeRepository::fromRow(DataRow^ r)
{
    auto p = gcnew Programme();
    p->ProgrammeId = Db::toInt(r, "programme_id");
    p->Code = Db::text(r, "code");
    p->Name = Db::text(r, "name");
    p->DegreeAwarded = Db::text(r, "degree_awarded");
    p->DurationYears = Db::toInt(r, "duration_years");
    p->RequiredCredits = Db::toDouble(r, "required_credits");
    auto d = gcnew Department();
    d->DepartmentId = Db::toInt(r, "department_id");
    d->Code = Db::text(r, "department_code");
    d->Name = Db::text(r, "department_name");
    p->OwningDepartment = d;
    return p;
}

static String^ programmeSelect()
{
    return "SELECT p.*, d.code AS department_code, d.name AS department_name FROM programmes p "
           "JOIN departments d ON d.department_id = p.department_id ";
}

int ProgrammeRepository::create(Programme^ p)
{
    String^ error;
    requireValid(p->validate(error), error);
    db()->execute("INSERT INTO programmes (code, name, degree_awarded, duration_years, required_credits, department_id) "
                  "VALUES (@p0, @p1, @p2, @p3, @p4, @p5)",
                  p->Code->Trim(), p->Name->Trim(), p->DegreeAwarded->Trim(), p->DurationYears, p->RequiredCredits,
                  p->OwningDepartment->DepartmentId);
    p->ProgrammeId = db()->lastInsertId();
    return p->ProgrammeId;
}

void ProgrammeRepository::update(Programme^ p)
{
    String^ error;
    requireValid(p->validate(error), error);
    db()->execute("UPDATE programmes SET code = @p0, name = @p1, degree_awarded = @p2, duration_years = @p3, "
                  "required_credits = @p4, department_id = @p5 WHERE programme_id = @p6",
                  p->Code->Trim(), p->Name->Trim(), p->DegreeAwarded->Trim(), p->DurationYears, p->RequiredCredits,
                  p->OwningDepartment->DepartmentId, p->ProgrammeId);
}

void ProgrammeRepository::remove(int id)
{
    db()->execute("DELETE FROM programmes WHERE programme_id = @p0", id);
}

Programme^ ProgrammeRepository::getById(int id)
{
    DataTable^ t = db()->query(programmeSelect() + "WHERE p.programme_id = @p0", id);
    return t->Rows->Count == 0 ? nullptr : fromRow(t->Rows[0]);
}

List<Programme^>^ ProgrammeRepository::getAll()
{
    auto out = gcnew List<Programme^>();
    for each (DataRow^ r in db()->query(programmeSelect() + "ORDER BY p.code")->Rows)
        out->Add(fromRow(r));
    return out;
}

List<Programme^>^ ProgrammeRepository::getByDepartment(int departmentId)
{
    auto out = gcnew List<Programme^>();
    for each (DataRow^ r in db()->query(programmeSelect() + "WHERE p.department_id = @p0 ORDER BY p.code", departmentId)->Rows)
        out->Add(fromRow(r));
    return out;
}

DataTable^ ProgrammeRepository::getCurriculum(int programmeId)
{
    return db()->query("SELECT c.course_id AS ID, c.code AS Code, c.title AS Title, c.credits AS Credits, "
                       "c.level AS Level, IF(pc.is_required, 'Required', 'Elective') AS Type "
                       "FROM programme_courses pc JOIN courses c ON c.course_id = pc.course_id "
                       "WHERE pc.programme_id = @p0 ORDER BY c.level, c.code",
                       programmeId);
}

void ProgrammeRepository::addToCurriculum(int programmeId, int courseId, bool required)
{
    db()->execute("INSERT INTO programme_courses (programme_id, course_id, is_required) VALUES (@p0, @p1, @p2) "
                  "ON DUPLICATE KEY UPDATE is_required = @p2",
                  programmeId, courseId, required);
}

void ProgrammeRepository::removeFromCurriculum(int programmeId, int courseId)
{
    db()->execute("DELETE FROM programme_courses WHERE programme_id = @p0 AND course_id = @p1", programmeId, courseId);
}

// =============================================================================
// CourseRepository
// =============================================================================
String^ CourseRepository::selectSql()
{
    return "SELECT c.*, d.code AS department_code, d.name AS department_name FROM courses c "
           "JOIN departments d ON d.department_id = c.department_id ";
}

Course^ CourseRepository::fromRow(DataRow^ r)
{
    auto c = gcnew Course();
    c->CourseId = Db::toInt(r, "course_id");
    c->Code = Db::text(r, "code");
    c->Title = Db::text(r, "title");
    c->Credits = Db::toDouble(r, "credits");
    c->Level = Db::toInt(r, "level");
    c->Description = Db::text(r, "description");
    c->IsActive = Db::toBool(r, "is_active");
    auto d = gcnew Department();
    d->DepartmentId = Db::toInt(r, "department_id");
    d->Code = Db::text(r, "department_code");
    d->Name = Db::text(r, "department_name");
    c->OwningDepartment = d;
    return c;
}

void CourseRepository::loadPrerequisites(Course^ c)
{
    c->Prerequisites->Clear();
    for each (DataRow^ r in db()->query(selectSql() + "JOIN course_prerequisites cp ON cp.prerequisite_id = c.course_id "
                                                      "WHERE cp.course_id = @p0 ORDER BY c.code",
                                        c->CourseId)->Rows)
        c->Prerequisites->Add(fromRow(r));
}

List<Course^>^ CourseRepository::list(DataTable^ t)
{
    auto out = gcnew List<Course^>();
    for each (DataRow^ r in t->Rows)
    {
        Course^ c = fromRow(r);
        loadPrerequisites(c);
        out->Add(c);
    }
    return out;
}

int CourseRepository::create(Course^ c)
{
    String^ error;
    requireValid(c->validate(error), error);
    DbTransaction tx;
    db()->execute("INSERT INTO courses (code, title, credits, level, description, department_id, is_active) "
                  "VALUES (@p0, @p1, @p2, @p3, @p4, @p5, @p6)",
                  c->Code->Trim()->ToUpperInvariant(), c->Title->Trim(), c->Credits, c->Level, Db::orNull(c->Description),
                  c->OwningDepartment->DepartmentId, c->IsActive);
    c->CourseId = db()->lastInsertId();
    auto ids = gcnew List<int>();
    for each (Course^ p in c->Prerequisites)
        ids->Add(p->CourseId);
    setPrerequisites(c->CourseId, ids);
    tx.commit();
    return c->CourseId;
}

void CourseRepository::update(Course^ c)
{
    String^ error;
    requireValid(c->validate(error), error);
    DbTransaction tx;
    db()->execute("UPDATE courses SET code = @p0, title = @p1, credits = @p2, level = @p3, description = @p4, "
                  "department_id = @p5, is_active = @p6 WHERE course_id = @p7",
                  c->Code->Trim()->ToUpperInvariant(), c->Title->Trim(), c->Credits, c->Level, Db::orNull(c->Description),
                  c->OwningDepartment->DepartmentId, c->IsActive, c->CourseId);
    auto ids = gcnew List<int>();
    for each (Course^ p in c->Prerequisites)
        ids->Add(p->CourseId);
    setPrerequisites(c->CourseId, ids);
    tx.commit();
}

void CourseRepository::setPrerequisites(int courseId, List<int>^ prerequisiteIds)
{
    DbTransaction tx;
    db()->execute("DELETE FROM course_prerequisites WHERE course_id = @p0", courseId);
    for each (int p in prerequisiteIds)
    {
        if (p == courseId)
            throw gcnew ValidationException("A course cannot be its own prerequisite.");
        db()->execute("INSERT INTO course_prerequisites (course_id, prerequisite_id) VALUES (@p0, @p1)", courseId, p);
    }
    tx.commit();
}

bool CourseRepository::hasOfferings(int courseId)
{
    return Convert::ToInt32(db()->scalar("SELECT COUNT(*) FROM course_offerings WHERE course_id = @p0", courseId)) > 0;
}

void CourseRepository::remove(int id)
{
    if (hasOfferings(id))
        throw gcnew ValidationException("This course has been offered, so it cannot be deleted. Retire it instead "
                                        "(its history stays on transcripts).");
    DbTransaction tx;
    db()->execute("DELETE FROM course_prerequisites WHERE course_id = @p0 OR prerequisite_id = @p0", id);
    db()->execute("DELETE FROM courses WHERE course_id = @p0", id);
    tx.commit();
}

Course^ CourseRepository::getById(int id)
{
    DataTable^ t = db()->query(selectSql() + "WHERE c.course_id = @p0", id);
    if (t->Rows->Count == 0)
        return nullptr;
    Course^ c = fromRow(t->Rows[0]);
    loadPrerequisites(c);
    return c;
}

List<Course^>^ CourseRepository::getAll()
{
    return list(db()->query(selectSql() + "ORDER BY c.code"));
}

List<Course^>^ CourseRepository::getByDepartment(int departmentId)
{
    return list(db()->query(selectSql() + "WHERE c.department_id = @p0 ORDER BY c.code", departmentId));
}

List<Course^>^ CourseRepository::getByProgramme(int programmeId)
{
    return list(db()->query(selectSql() + "JOIN programme_courses pc ON pc.course_id = c.course_id "
                                          "WHERE pc.programme_id = @p0 ORDER BY c.level, c.code",
                            programmeId));
}

// =============================================================================
// SemesterRepository
// =============================================================================
Semester^ SemesterRepository::fromRow(DataRow^ r)
{
    auto s = gcnew Semester();
    s->SemesterId = Db::toInt(r, "semester_id");
    s->AcademicYear = Db::text(r, "academic_year");
    s->SemesterTerm = EnumText::term(Db::text(r, "term"));
    s->StartDate = Convert::ToDateTime(r["start_date"]);
    s->EndDate = Convert::ToDateTime(r["end_date"]);
    s->RegistrationOpen = Db::toBool(r, "registration_open");
    return s;
}

List<Semester^>^ SemesterRepository::list(DataTable^ t)
{
    auto out = gcnew List<Semester^>();
    for each (DataRow^ r in t->Rows)
        out->Add(fromRow(r));
    return out;
}

int SemesterRepository::create(Semester^ s)
{
    String^ error;
    requireValid(s->validate(error), error);
    db()->execute("INSERT INTO semesters (academic_year, term, start_date, end_date, registration_open) "
                  "VALUES (@p0, @p1, @p2, @p3, @p4)",
                  s->AcademicYear->Trim(), EnumText::toText(s->SemesterTerm), s->StartDate.Date, s->EndDate.Date,
                  s->RegistrationOpen);
    s->SemesterId = db()->lastInsertId();
    return s->SemesterId;
}

void SemesterRepository::update(Semester^ s)
{
    String^ error;
    requireValid(s->validate(error), error);
    db()->execute("UPDATE semesters SET academic_year = @p0, term = @p1, start_date = @p2, end_date = @p3, "
                  "registration_open = @p4 WHERE semester_id = @p5",
                  s->AcademicYear->Trim(), EnumText::toText(s->SemesterTerm), s->StartDate.Date, s->EndDate.Date,
                  s->RegistrationOpen, s->SemesterId);
}

void SemesterRepository::remove(int id)
{
    db()->execute("DELETE FROM semesters WHERE semester_id = @p0", id);
}

Semester^ SemesterRepository::getById(int id)
{
    DataTable^ t = db()->query("SELECT * FROM semesters WHERE semester_id = @p0", id);
    return t->Rows->Count == 0 ? nullptr : fromRow(t->Rows[0]);
}

List<Semester^>^ SemesterRepository::getAll()
{
    return list(db()->query("SELECT * FROM semesters ORDER BY start_date"));
}

List<Semester^>^ SemesterRepository::getCurrentAndFuture()
{
    return list(db()->query("SELECT * FROM semesters WHERE end_date >= CURDATE() ORDER BY start_date"));
}

Semester^ SemesterRepository::getOpenForRegistration()
{
    DataTable^ t = db()->query("SELECT * FROM semesters WHERE registration_open = 1 ORDER BY start_date LIMIT 1");
    return t->Rows->Count == 0 ? nullptr : fromRow(t->Rows[0]);
}

// =============================================================================
// CourseOfferingRepository
// =============================================================================
String^ CourseOfferingRepository::selectSql()
{
    return "SELECT o.*, c.code, c.title, c.credits, c.level, c.department_id, c.is_active AS course_active, "
           "s.academic_year, s.term, s.start_date, s.end_date, s.registration_open, "
           "CONCAT(f.first_name, ' ', f.last_name) AS lecturer_name, "
           "(SELECT COUNT(*) FROM enrollments e WHERE e.offering_id = o.offering_id AND e.status = 'Registered') "
           "AS registered_count "
           "FROM course_offerings o JOIN courses c ON c.course_id = o.course_id "
           "JOIN semesters s ON s.semester_id = o.semester_id "
           "LEFT JOIN faculty f ON f.faculty_id = o.lecturer_id ";
}

CourseOffering^ CourseOfferingRepository::fromRow(DataRow^ r)
{
    auto o = gcnew CourseOffering();
    o->OfferingId = Db::toInt(r, "offering_id");
    o->Section = Db::text(r, "section");
    o->Capacity = Db::toInt(r, "capacity");
    o->RegisteredCount = Db::toInt(r, "registered_count");
    o->Lecturer = facultyRef(r, "lecturer_id", "lecturer_name");

    auto c = gcnew Course();
    c->CourseId = Db::toInt(r, "course_id");
    c->Code = Db::text(r, "code");
    c->Title = Db::text(r, "title");
    c->Credits = Db::toDouble(r, "credits");
    c->Level = Db::toInt(r, "level");
    c->IsActive = Db::toBool(r, "course_active");
    c->OwningDepartment = gcnew Department();
    c->OwningDepartment->DepartmentId = Db::toInt(r, "department_id");
    o->OfferedCourse = c;

    auto s = gcnew Semester();
    s->SemesterId = Db::toInt(r, "semester_id");
    s->AcademicYear = Db::text(r, "academic_year");
    s->SemesterTerm = EnumText::term(Db::text(r, "term"));
    s->StartDate = Convert::ToDateTime(r["start_date"]);
    s->EndDate = Convert::ToDateTime(r["end_date"]);
    s->RegistrationOpen = Db::toBool(r, "registration_open");
    o->OfferingSemester = s;
    return o;
}

List<CourseOffering^>^ CourseOfferingRepository::list(DataTable^ t)
{
    auto out = gcnew List<CourseOffering^>();
    for each (DataRow^ r in t->Rows)
        out->Add(fromRow(r));
    return out;
}

int CourseOfferingRepository::create(CourseOffering^ o)
{
    String^ error;
    requireValid(o->validate(error), error);
    db()->execute("INSERT INTO course_offerings (course_id, semester_id, lecturer_id, section, capacity) "
                  "VALUES (@p0, @p1, @p2, @p3, @p4)",
                  o->OfferedCourse->CourseId, o->OfferingSemester->SemesterId,
                  o->Lecturer == nullptr ? nullptr : (Object^)o->Lecturer->PersonId, o->Section->Trim()->ToUpperInvariant(),
                  o->Capacity);
    o->OfferingId = db()->lastInsertId();
    return o->OfferingId;
}

void CourseOfferingRepository::update(CourseOffering^ o)
{
    String^ error;
    requireValid(o->validate(error), error);
    int registered = Convert::ToInt32(db()->scalar(
        "SELECT COUNT(*) FROM enrollments WHERE offering_id = @p0 AND status = 'Registered'", o->OfferingId));
    if (o->Capacity < registered)
        throw gcnew ValidationException("Capacity cannot be below the " + registered.ToString() +
                                        " students already registered.");
    db()->execute("UPDATE course_offerings SET course_id = @p0, semester_id = @p1, lecturer_id = @p2, section = @p3, "
                  "capacity = @p4 WHERE offering_id = @p5",
                  o->OfferedCourse->CourseId, o->OfferingSemester->SemesterId,
                  o->Lecturer == nullptr ? nullptr : (Object^)o->Lecturer->PersonId, o->Section->Trim()->ToUpperInvariant(),
                  o->Capacity, o->OfferingId);
}

void CourseOfferingRepository::remove(int id)
{
    db()->execute("DELETE FROM course_offerings WHERE offering_id = @p0", id);
}

CourseOffering^ CourseOfferingRepository::getById(int id)
{
    DataTable^ t = db()->query(selectSql() + "WHERE o.offering_id = @p0", id);
    return t->Rows->Count == 0 ? nullptr : fromRow(t->Rows[0]);
}

List<CourseOffering^>^ CourseOfferingRepository::getAll()
{
    return list(db()->query(selectSql() + "ORDER BY s.start_date, c.code, o.section"));
}

List<CourseOffering^>^ CourseOfferingRepository::getBySemester(int semesterId)
{
    return list(db()->query(selectSql() + "WHERE o.semester_id = @p0 ORDER BY c.code, o.section", semesterId));
}

List<CourseOffering^>^ CourseOfferingRepository::getByLecturer(int facultyId, int semesterId)
{
    if (semesterId > 0)
        return list(db()->query(selectSql() + "WHERE o.lecturer_id = @p0 AND o.semester_id = @p1 ORDER BY c.code",
                                facultyId, semesterId));
    return list(db()->query(selectSql() + "WHERE o.lecturer_id = @p0 ORDER BY s.start_date DESC, c.code", facultyId));
}

List<CourseOffering^>^ CourseOfferingRepository::getUpcoming()
{
    return list(db()->query(selectSql() + "WHERE s.end_date >= CURDATE() ORDER BY s.start_date, c.code, o.section"));
}
} // namespace UARMS
