#include "repositories/FeeRepository.h"

#include "core/Errors.h"

#include <algorithm>

namespace uarms
{

// =============================================================================
// FeeItemRepository
// =============================================================================
std::string FeeItemRepository::selectSql()
{
    return "SELECT f.fee_item_id, f.programme_id, f.semester_id, f.description, f.amount, "
           "pr.code AS programme_code, CONCAT(s.academic_year, ' ', s.term) AS semester_label "
           "FROM fee_items f JOIN semesters s ON s.semester_id = f.semester_id "
           "LEFT JOIN programmes pr ON pr.programme_id = f.programme_id";
}

FeeItem FeeItemRepository::fromRow(const Row& row)
{
    FeeItem f;
    f.id = colUInt(row, "fee_item_id");
    f.programmeId = colUInt(row, "programme_id");
    f.semesterId = colUInt(row, "semester_id");
    f.description = colText(row, "description");
    f.amount = colDouble(row, "amount");
    f.programmeCode = colText(row, "programme_code");
    f.semesterLabel = colText(row, "semester_label");
    return f;
}

void FeeItemRepository::validate(const FeeItem& f)
{
    if (f.semesterId == 0 || f.description.empty())
        throw ValidationError("A fee item needs a semester and a description.");
    if (f.amount < 0)
        throw ValidationError("Fee amount cannot be negative.");
}

unsigned int FeeItemRepository::create(const FeeItem& f)
{
    validate(f);
    db_.execute("INSERT INTO fee_items (programme_id, semester_id, description, amount) VALUES (?, ?, ?, ?)",
                {SqlParam::idOrNull(f.programmeId), f.semesterId, f.description, f.amount});
    return static_cast<unsigned int>(db_.lastInsertId());
}

std::optional<FeeItem> FeeItemRepository::findById(unsigned int id)
{
    auto rows = db_.query(selectSql() + " WHERE f.fee_item_id = ?", {id});
    if (rows.empty())
        return std::nullopt;
    return fromRow(rows.front());
}

std::vector<FeeItem> FeeItemRepository::findAll()
{
    std::vector<FeeItem> out;
    for (const auto& row : db_.query(selectSql() + " ORDER BY s.start_date DESC, f.fee_item_id"))
        out.push_back(fromRow(row));
    return out;
}

std::vector<FeeItem> FeeItemRepository::findBySemester(unsigned int semesterId)
{
    std::vector<FeeItem> out;
    for (const auto& row : db_.query(selectSql() + " WHERE f.semester_id = ? ORDER BY f.fee_item_id", {semesterId}))
        out.push_back(fromRow(row));
    return out;
}

bool FeeItemRepository::update(const FeeItem& f)
{
    validate(f);
    return db_.execute("UPDATE fee_items SET programme_id = ?, semester_id = ?, description = ?, amount = ? "
                       "WHERE fee_item_id = ?",
                       {SqlParam::idOrNull(f.programmeId), f.semesterId, f.description, f.amount, f.id}) > 0;
}

bool FeeItemRepository::remove(unsigned int id)
{
    return db_.execute("DELETE FROM fee_items WHERE fee_item_id = ?", {id}) > 0;
}

// =============================================================================
// FeePaymentRepository
// =============================================================================
std::string FeePaymentRepository::selectSql()
{
    return "SELECT fp.payment_id, fp.student_id, fp.semester_id, fp.amount, fp.method, fp.reference, fp.paid_on, "
           "fp.recorded_by, st.student_number, CONCAT(s.academic_year, ' ', s.term) AS semester_label "
           "FROM fee_payments fp JOIN students st ON st.person_id = fp.student_id "
           "JOIN semesters s ON s.semester_id = fp.semester_id";
}

FeePayment FeePaymentRepository::fromRow(const Row& row)
{
    FeePayment p;
    p.id = colUInt(row, "payment_id");
    p.studentId = colUInt(row, "student_id");
    p.semesterId = colUInt(row, "semester_id");
    p.amount = colDouble(row, "amount");
    p.method = colText(row, "method");
    p.reference = colText(row, "reference");
    p.paidOn = colText(row, "paid_on");
    p.recordedBy = colUInt(row, "recorded_by");
    p.studentNumber = colText(row, "student_number");
    p.semesterLabel = colText(row, "semester_label");
    return p;
}

void FeePaymentRepository::validate(const FeePayment& p)
{
    if (p.studentId == 0 || p.semesterId == 0)
        throw ValidationError("A payment needs a student and a semester.");
    if (p.amount <= 0)
        throw ValidationError("Payment amount must be greater than zero.");
    const auto& m = FeePayment::methods();
    if (std::find(m.begin(), m.end(), p.method) == m.end())
        throw ValidationError("Unknown payment method: " + p.method);
}

unsigned int FeePaymentRepository::create(const FeePayment& p)
{
    validate(p);
    db_.execute("INSERT INTO fee_payments (student_id, semester_id, amount, method, reference, recorded_by) "
                "VALUES (?, ?, ?, ?, ?, ?)",
                {p.studentId, p.semesterId, p.amount, p.method, SqlParam::textOrNull(p.reference),
                 SqlParam::idOrNull(p.recordedBy)});
    return static_cast<unsigned int>(db_.lastInsertId());
}

std::optional<FeePayment> FeePaymentRepository::findById(unsigned int id)
{
    auto rows = db_.query(selectSql() + " WHERE fp.payment_id = ?", {id});
    if (rows.empty())
        return std::nullopt;
    return fromRow(rows.front());
}

std::vector<FeePayment> FeePaymentRepository::findAll()
{
    std::vector<FeePayment> out;
    for (const auto& row : db_.query(selectSql() + " ORDER BY fp.paid_on DESC, fp.payment_id DESC LIMIT 500"))
        out.push_back(fromRow(row));
    return out;
}

std::vector<FeePayment> FeePaymentRepository::findByStudent(unsigned int studentId)
{
    std::vector<FeePayment> out;
    for (const auto& row : db_.query(selectSql() + " WHERE fp.student_id = ? ORDER BY fp.paid_on DESC", {studentId}))
        out.push_back(fromRow(row));
    return out;
}

bool FeePaymentRepository::update(const FeePayment& p)
{
    validate(p);
    return db_.execute("UPDATE fee_payments SET semester_id = ?, amount = ?, method = ?, reference = ? "
                       "WHERE payment_id = ?",
                       {p.semesterId, p.amount, p.method, SqlParam::textOrNull(p.reference), p.id}) > 0;
}

bool FeePaymentRepository::remove(unsigned int id)
{
    return db_.execute("DELETE FROM fee_payments WHERE payment_id = ?", {id}) > 0;
}

} // namespace uarms
