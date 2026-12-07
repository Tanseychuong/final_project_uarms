// Repositories for academic and financial records:
// EnrollmentRepository, GradeRepository, FeeItemRepository,
// FeePaymentRepository and AuditRepository.
#include "data/Repositories.h"
#include "core/Exceptions.h"
#include "data/DatabaseManager.h"
#include "services/AuthService.h"

using namespace System;
using namespace System::Data;
using namespace System::Collections::Generic;

namespace UARMS
{
namespace
{
DatabaseManager^ db() { return DatabaseManager::getInstance(); }

/// A lightweight account holding id and username (who requested / decided / recorded).
UserAccount^ userRef(DataRow^ r, String^ idColumn, String^ nameColumn)
{
    if (Db::isNull(r, idColumn))
        return nullptr;
    auto u = gcnew UserAccount();
    u->UserId = Db::toInt(r, idColumn);
    u->Username = Db::text(r, nameColumn);
    return u;
}

Semester^ semesterRef(DataRow^ r)
{
    auto s = gcnew Semester();
    s->SemesterId = Db::toInt(r, "semester_id");
    s->AcademicYear = Db::text(r, "academic_year");
    s->SemesterTerm = EnumText::term(Db::text(r, "term"));
    if (!Db::isNull(r, "start_date"))
        s->StartDate = Convert::ToDateTime(r["start_date"]);
    if (!Db::isNull(r, "end_date"))
        s->EndDate = Convert::ToDateTime(r["end_date"]);
    if (r->Table->Columns->Contains("registration_open"))
        s->RegistrationOpen = Db::toBool(r, "registration_open");
    return s;
}

Student^ studentRef(DataRow^ r)
{
    auto s = gcnew Student();
    s->PersonId = Db::toInt(r, "student_id");
    s->StudentId = Db::text(r, "index_number");
    s->FirstName = Db::text(r, "student_first");
    s->LastName = Db::text(r, "student_last");
    if (r->Table->Columns->Contains("student_status"))
        s->Status = EnumText::studentStatus(Db::text(r, "student_status"));
    return s;
}
} // namespace

// =============================================================================
// EnrollmentRepository
// =============================================================================
String^ EnrollmentRepository::selectSql()
{
    return "SELECT e.*, s.index_number, s.first_name AS student_first, s.last_name AS student_last, "
           "s.status AS student_status, o.course_id, o.semester_id, o.lecturer_id, o.section, o.capacity, "
           "CONCAT(f.first_name, ' ', f.last_name) AS lecturer_name, "
           "c.code, c.title, c.credits, c.level, c.department_id, c.is_active AS course_active, "
           "sem.academic_year, sem.term, sem.start_date, sem.end_date, sem.registration_open, "
           "(SELECT COUNT(*) FROM enrollments x WHERE x.offering_id = o.offering_id AND x.status = 'Registered') "
           "AS registered_count, "
           "g.grade_id, g.score, g.letter, g.grade_point, g.entered_at, "
           "ru.username AS requested_username, du.username AS decided_username "
           "FROM enrollments e "
           "JOIN students s ON s.student_id = e.student_id "
           "JOIN course_offerings o ON o.offering_id = e.offering_id "
           "JOIN courses c ON c.course_id = o.course_id "
           "JOIN semesters sem ON sem.semester_id = o.semester_id "
           "LEFT JOIN faculty f ON f.faculty_id = o.lecturer_id "
           "LEFT JOIN grades g ON g.enrollment_id = e.enrollment_id "
           "LEFT JOIN user_accounts ru ON ru.user_id = e.requested_by "
           "LEFT JOIN user_accounts du ON du.user_id = e.decided_by ";
}

Enrollment^ EnrollmentRepository::fromRow(DataRow^ r)
{
    auto e = gcnew Enrollment();
    e->EnrollmentId = Db::toInt(r, "enrollment_id");
    e->Status = EnumText::enrollmentStatus(Db::text(r, "status"));
    e->RequestedAt = Convert::ToDateTime(r["requested_at"]);
    e->DecidedAt = Db::toDate(r, "decided_at");
    if (e->DecidedAt.HasValue)
        e->DecidedAt = Convert::ToDateTime(r["decided_at"]); // keep the time of day
    e->RejectionReason = Db::text(r, "rejection_reason");
    e->RequestedBy = userRef(r, "requested_by", "requested_username");
    e->DecidedBy = userRef(r, "decided_by", "decided_username");
    e->EnrolledStudent = studentRef(r);

    auto course = gcnew Course();
    course->CourseId = Db::toInt(r, "course_id");
    course->Code = Db::text(r, "code");
    course->Title = Db::text(r, "title");
    course->Credits = Db::toDouble(r, "credits");
    course->Level = Db::toInt(r, "level");
    course->IsActive = Db::toBool(r, "course_active");
    course->OwningDepartment = gcnew Department();
    course->OwningDepartment->DepartmentId = Db::toInt(r, "department_id");

    auto o = gcnew CourseOffering();
    o->OfferingId = Db::toInt(r, "offering_id");
    o->Section = Db::text(r, "section");
    o->Capacity = Db::toInt(r, "capacity");
    o->RegisteredCount = Db::toInt(r, "registered_count");
    o->OfferedCourse = course;
    o->OfferingSemester = semesterRef(r);
    if (!Db::isNull(r, "lecturer_id"))
    {
        o->Lecturer = gcnew Faculty();
        o->Lecturer->PersonId = Db::toInt(r, "lecturer_id");
        o->Lecturer->FirstName = Db::text(r, "lecturer_name");
        o->Lecturer->LastName = "";
    }
    e->Offering = o;

    if (!Db::isNull(r, "grade_id"))
    {
        auto g = gcnew Grade();
        g->GradeId = Db::toInt(r, "grade_id");
        g->EnrollmentId = e->EnrollmentId;
        g->Score = Db::toDouble(r, "score");
        g->Letter = Db::text(r, "letter");
        g->GradePoint = Db::toDouble(r, "grade_point");
        g->EnteredAt = Db::toDate(r, "entered_at");
        e->EnrollmentGrade = g;
    }
    return e;
}

List<Enrollment^>^ EnrollmentRepository::list(DataTable^ t)
{
    auto out = gcnew List<Enrollment^>();
    for each (DataRow^ r in t->Rows)
        out->Add(fromRow(r));
    return out;
}

int EnrollmentRepository::create(Enrollment^ e)
{
    db()->execute("INSERT INTO enrollments (student_id, offering_id, status, requested_by, decided_by, requested_at, "
                  "decided_at, rejection_reason) VALUES (@p0, @p1, @p2, @p3, @p4, @p5, @p6, @p7)",
                  e->EnrolledStudent->PersonId, e->Offering->OfferingId, EnumText::toText(e->Status),
                  e->RequestedBy == nullptr ? nullptr : (Object^)e->RequestedBy->UserId,
                  e->DecidedBy == nullptr ? nullptr : (Object^)e->DecidedBy->UserId, e->RequestedAt,
                  e->DecidedAt.HasValue ? (Object^)e->DecidedAt.Value : nullptr, Db::orNull(e->RejectionReason));
    e->EnrollmentId = db()->lastInsertId();
    return e->EnrollmentId;
}

void EnrollmentRepository::update(Enrollment^ e)
{
    db()->execute("UPDATE enrollments SET status = @p0, decided_by = @p1, decided_at = @p2, rejection_reason = @p3 "
                  "WHERE enrollment_id = @p4",
                  EnumText::toText(e->Status), e->DecidedBy == nullptr ? nullptr : (Object^)e->DecidedBy->UserId,
                  e->DecidedAt.HasValue ? (Object^)e->DecidedAt.Value : nullptr, Db::orNull(e->RejectionReason),
                  e->EnrollmentId);
}

void EnrollmentRepository::remove(int id)
{
    db()->execute("DELETE FROM enrollments WHERE enrollment_id = @p0", id);
}

Enrollment^ EnrollmentRepository::getById(int id)
{
    DataTable^ t = db()->query(selectSql() + "WHERE e.enrollment_id = @p0", id);
    return t->Rows->Count == 0 ? nullptr : fromRow(t->Rows[0]);
}

List<Enrollment^>^ EnrollmentRepository::getAll()
{
    return list(db()->query(selectSql() + "ORDER BY sem.start_date DESC, e.requested_at DESC"));
}

List<Enrollment^>^ EnrollmentRepository::getByStudent(int studentId, int semesterId)
{
    if (semesterId > 0)
        return list(db()->query(selectSql() + "WHERE e.student_id = @p0 AND o.semester_id = @p1 ORDER BY c.code",
                                studentId, semesterId));
    return list(db()->query(selectSql() + "WHERE e.student_id = @p0 ORDER BY sem.start_date, c.code", studentId));
}

List<Enrollment^>^ EnrollmentRepository::getClassList(int offeringId)
{
    return list(db()->query(selectSql() + "WHERE e.offering_id = @p0 AND e.status = 'Registered' "
                                          "ORDER BY s.last_name, s.first_name",
                            offeringId));
}

List<Enrollment^>^ EnrollmentRepository::getPendingForDepartment(int departmentId)
{
    return list(db()->query(selectSql() + "WHERE e.status = 'Pending' AND c.department_id = @p0 "
                                          "ORDER BY e.requested_at",
                            departmentId));
}

List<Enrollment^>^ EnrollmentRepository::getRequestedBy(int userId)
{
    return list(db()->query(selectSql() + "WHERE e.requested_by = @p0 ORDER BY e.requested_at DESC", userId));
}

List<Enrollment^>^ EnrollmentRepository::getByStatus(String^ status)
{
    if (String::IsNullOrEmpty(status))
        return getAll();
    return list(db()->query(selectSql() + "WHERE e.status = @p0 ORDER BY sem.start_date DESC, e.requested_at DESC",
                            status));
}

bool EnrollmentRepository::hasPassed(int studentId, int courseId)
{
    return Convert::ToInt32(db()->scalar("SELECT COUNT(*) FROM v_transcript WHERE student_id = @p0 AND course_id = @p1 "
                                         "AND grade_point > 0",
                                         studentId, courseId)) > 0;
}

bool EnrollmentRepository::hasPassedOrTaking(int studentId, int courseId)
{
    if (hasPassed(studentId, courseId))
        return true;
    return Convert::ToInt32(db()->scalar("SELECT COUNT(*) FROM enrollments e "
                                         "JOIN course_offerings o ON o.offering_id = e.offering_id "
                                         "LEFT JOIN grades g ON g.enrollment_id = e.enrollment_id "
                                         "WHERE e.student_id = @p0 AND o.course_id = @p1 "
                                         "AND e.status = 'Registered' AND g.grade_id IS NULL",
                                         studentId, courseId)) > 0;
}

Enrollment^ EnrollmentRepository::findOpen(int studentId, int courseId, int semesterId)
{
    DataTable^ t = db()->query(selectSql() + "WHERE e.student_id = @p0 AND o.course_id = @p1 AND o.semester_id = @p2 "
                                             "AND e.status IN ('Pending', 'Approved', 'Registered') LIMIT 1",
                               studentId, courseId, semesterId);
    return t->Rows->Count == 0 ? nullptr : fromRow(t->Rows[0]);
}

// =============================================================================
// GradeRepository (letter and grade point are also derived by the triggers)
// =============================================================================
Grade^ GradeRepository::fromRow(DataRow^ r)
{
    auto g = gcnew Grade();
    g->GradeId = Db::toInt(r, "grade_id");
    g->EnrollmentId = Db::toInt(r, "enrollment_id");
    g->Score = Db::toDouble(r, "score");
    g->Letter = Db::text(r, "letter");
    g->GradePoint = Db::toDouble(r, "grade_point");
    g->EnteredBy = userRef(r, "entered_by", "entered_username");
    if (!Db::isNull(r, "entered_at"))
        g->EnteredAt = Convert::ToDateTime(r["entered_at"]);
    return g;
}

static String^ gradeSelect()
{
    return "SELECT g.*, u.username AS entered_username FROM grades g "
           "LEFT JOIN user_accounts u ON u.user_id = g.entered_by ";
}

int GradeRepository::create(Grade^ g)
{
    db()->execute("INSERT INTO grades (enrollment_id, score, letter, grade_point, entered_by) "
                  "VALUES (@p0, @p1, @p2, @p3, @p4)",
                  g->EnrollmentId, g->Score, g->Letter, g->GradePoint,
                  g->EnteredBy == nullptr ? nullptr : (Object^)g->EnteredBy->UserId);
    g->GradeId = db()->lastInsertId();
    return g->GradeId;
}

void GradeRepository::update(Grade^ g)
{
    db()->execute("UPDATE grades SET score = @p0, letter = @p1, grade_point = @p2, entered_by = @p3 "
                  "WHERE grade_id = @p4",
                  g->Score, g->Letter, g->GradePoint, g->EnteredBy == nullptr ? nullptr : (Object^)g->EnteredBy->UserId,
                  g->GradeId);
}

void GradeRepository::remove(int id)
{
    db()->execute("DELETE FROM grades WHERE grade_id = @p0", id);
}

Grade^ GradeRepository::getById(int id)
{
    DataTable^ t = db()->query(gradeSelect() + "WHERE g.grade_id = @p0", id);
    return t->Rows->Count == 0 ? nullptr : fromRow(t->Rows[0]);
}

Grade^ GradeRepository::getByEnrollment(int enrollmentId)
{
    DataTable^ t = db()->query(gradeSelect() + "WHERE g.enrollment_id = @p0", enrollmentId);
    return t->Rows->Count == 0 ? nullptr : fromRow(t->Rows[0]);
}

List<Grade^>^ GradeRepository::getAll()
{
    auto out = gcnew List<Grade^>();
    for each (DataRow^ r in db()->query(gradeSelect() + "ORDER BY g.grade_id")->Rows)
        out->Add(fromRow(r));
    return out;
}

// =============================================================================
// FeeItemRepository
// =============================================================================
String^ FeeItemRepository::selectSql()
{
    return "SELECT fi.*, p.code AS programme_code, p.name AS programme_name, s.academic_year, s.term, "
           "s.start_date, s.end_date FROM fee_items fi "
           "JOIN programmes p ON p.programme_id = fi.programme_id "
           "JOIN semesters s ON s.semester_id = fi.semester_id ";
}

FeeItem^ FeeItemRepository::fromRow(DataRow^ r)
{
    auto f = gcnew FeeItem();
    f->FeeItemId = Db::toInt(r, "fee_item_id");
    f->Description = Db::text(r, "description");
    f->Amount = Convert::ToDecimal(r["amount"]);
    auto p = gcnew Programme();
    p->ProgrammeId = Db::toInt(r, "programme_id");
    p->Code = Db::text(r, "programme_code");
    p->Name = Db::text(r, "programme_name");
    f->ForProgramme = p;
    f->ForSemester = semesterRef(r);
    return f;
}

List<FeeItem^>^ FeeItemRepository::list(DataTable^ t)
{
    auto out = gcnew List<FeeItem^>();
    for each (DataRow^ r in t->Rows)
        out->Add(fromRow(r));
    return out;
}

int FeeItemRepository::create(FeeItem^ f)
{
    String^ error;
    if (!f->validate(error))
        throw gcnew ValidationException(error);
    db()->execute("INSERT INTO fee_items (programme_id, semester_id, description, amount) VALUES (@p0, @p1, @p2, @p3)",
                  f->ForProgramme->ProgrammeId, f->ForSemester->SemesterId, f->Description->Trim(), f->Amount);
    f->FeeItemId = db()->lastInsertId();
    return f->FeeItemId;
}

void FeeItemRepository::update(FeeItem^ f)
{
    String^ error;
    if (!f->validate(error))
        throw gcnew ValidationException(error);
    db()->execute("UPDATE fee_items SET programme_id = @p0, semester_id = @p1, description = @p2, amount = @p3 "
                  "WHERE fee_item_id = @p4",
                  f->ForProgramme->ProgrammeId, f->ForSemester->SemesterId, f->Description->Trim(), f->Amount,
                  f->FeeItemId);
}

void FeeItemRepository::remove(int id)
{
    db()->execute("DELETE FROM fee_items WHERE fee_item_id = @p0", id);
}

FeeItem^ FeeItemRepository::getById(int id)
{
    DataTable^ t = db()->query(selectSql() + "WHERE fi.fee_item_id = @p0", id);
    return t->Rows->Count == 0 ? nullptr : fromRow(t->Rows[0]);
}

List<FeeItem^>^ FeeItemRepository::getAll()
{
    return list(db()->query(selectSql() + "ORDER BY s.start_date DESC, p.code, fi.description"));
}

List<FeeItem^>^ FeeItemRepository::getBySemester(int semesterId)
{
    return list(db()->query(selectSql() + "WHERE fi.semester_id = @p0 ORDER BY p.code, fi.description", semesterId));
}

// =============================================================================
// FeePaymentRepository
// =============================================================================
String^ FeePaymentRepository::selectSql()
{
    return "SELECT fp.*, s.index_number, s.first_name AS student_first, s.last_name AS student_last, "
           "sem.academic_year, sem.term, sem.start_date, sem.end_date, u.username AS recorded_username "
           "FROM fee_payments fp JOIN students s ON s.student_id = fp.student_id "
           "JOIN semesters sem ON sem.semester_id = fp.semester_id "
           "LEFT JOIN user_accounts u ON u.user_id = fp.recorded_by ";
}

FeePayment^ FeePaymentRepository::fromRow(DataRow^ r)
{
    auto p = gcnew FeePayment();
    p->PaymentId = Db::toInt(r, "payment_id");
    p->Amount = Convert::ToDecimal(r["amount"]);
    p->PaymentDate = Convert::ToDateTime(r["payment_date"]);
    p->Method = EnumText::paymentMethod(Db::text(r, "method"));
    p->ReceiptNo = Db::text(r, "receipt_no");
    p->RecordedBy = userRef(r, "recorded_by", "recorded_username");
    p->Payer = studentRef(r);
    p->ForSemester = semesterRef(r);
    return p;
}

List<FeePayment^>^ FeePaymentRepository::list(DataTable^ t)
{
    auto out = gcnew List<FeePayment^>();
    for each (DataRow^ r in t->Rows)
        out->Add(fromRow(r));
    return out;
}

int FeePaymentRepository::create(FeePayment^ p)
{
    if (!p->validate())
        throw gcnew ValidationException(p->getValidationError());
    db()->execute("INSERT INTO fee_payments (student_id, semester_id, amount, payment_date, method, receipt_no, "
                  "recorded_by) VALUES (@p0, @p1, @p2, @p3, @p4, @p5, @p6)",
                  p->Payer->PersonId, p->ForSemester->SemesterId, p->Amount, p->PaymentDate.Date,
                  EnumText::toText(p->Method), p->ReceiptNo->Trim(),
                  p->RecordedBy == nullptr ? nullptr : (Object^)p->RecordedBy->UserId);
    p->PaymentId = db()->lastInsertId();
    return p->PaymentId;
}

void FeePaymentRepository::update(FeePayment^ p)
{
    if (!p->validate())
        throw gcnew ValidationException(p->getValidationError());
    db()->execute("UPDATE fee_payments SET student_id = @p0, semester_id = @p1, amount = @p2, payment_date = @p3, "
                  "method = @p4, receipt_no = @p5 WHERE payment_id = @p6",
                  p->Payer->PersonId, p->ForSemester->SemesterId, p->Amount, p->PaymentDate.Date,
                  EnumText::toText(p->Method), p->ReceiptNo->Trim(), p->PaymentId);
}

void FeePaymentRepository::remove(int id)
{
    db()->execute("DELETE FROM fee_payments WHERE payment_id = @p0", id);
}

FeePayment^ FeePaymentRepository::getById(int id)
{
    DataTable^ t = db()->query(selectSql() + "WHERE fp.payment_id = @p0", id);
    return t->Rows->Count == 0 ? nullptr : fromRow(t->Rows[0]);
}

List<FeePayment^>^ FeePaymentRepository::getAll()
{
    return list(db()->query(selectSql() + "ORDER BY fp.payment_date DESC, fp.payment_id DESC"));
}

List<FeePayment^>^ FeePaymentRepository::getByStudent(int studentId)
{
    return list(db()->query(selectSql() + "WHERE fp.student_id = @p0 ORDER BY fp.payment_date", studentId));
}

DataTable^ FeePaymentRepository::getBalances(int studentId)
{
    return db()->query("SELECT academic_year AS `Year`, term AS Term, billed AS Billed, paid AS Paid, "
                       "billed - paid AS Balance FROM v_fee_balance WHERE student_id = @p0 AND (billed > 0 OR paid > 0) "
                       "ORDER BY academic_year, FIELD(term, 'Fall', 'Spring', 'Summer')",
                       studentId);
}

// =============================================================================
// AuditRepository
// =============================================================================
void AuditRepository::log(String^ action, String^ table, int recordId, String^ oldValue, String^ newValue)
{
    UserAccount^ user = AuthService::getInstance()->currentUser();
    logAs(user == nullptr ? 0 : user->UserId, action, table, recordId, oldValue, newValue);
}

void AuditRepository::logAs(int userId, String^ action, String^ table, int recordId, String^ oldValue, String^ newValue)
{
    db()->execute("INSERT INTO audit_log (user_id, action, table_name, record_id, old_value, new_value) "
                  "VALUES (@p0, @p1, @p2, @p3, @p4, @p5)",
                  Db::idOrNull(userId), action, table, Db::idOrNull(recordId),
                  oldValue == nullptr ? nullptr : (Object^)(oldValue->Length > 500 ? oldValue->Substring(0, 500) : oldValue),
                  newValue == nullptr ? nullptr : (Object^)(newValue->Length > 500 ? newValue->Substring(0, 500) : newValue));
}

List<AuditEntry^>^ AuditRepository::getRecent(int limit)
{
    auto out = gcnew List<AuditEntry^>();
    for each (DataRow^ r in db()->query("SELECT a.*, u.username FROM audit_log a "
                                        "LEFT JOIN user_accounts u ON u.user_id = a.user_id "
                                        "ORDER BY a.logged_at DESC, a.audit_id DESC LIMIT @p0",
                                        limit)->Rows)
    {
        auto e = gcnew AuditEntry();
        e->AuditId = Convert::ToInt64(r["audit_id"]);
        e->UserId = Db::toInt(r, "user_id");
        e->Username = Db::text(r, "username");
        e->Action = Db::text(r, "action");
        e->TableName = Db::text(r, "table_name");
        e->RecordId = Db::toInt(r, "record_id");
        e->OldValue = Db::text(r, "old_value");
        e->NewValue = Db::text(r, "new_value");
        e->LoggedAt = Convert::ToDateTime(r["logged_at"]);
        out->Add(e);
    }
    return out;
}
} // namespace UARMS
