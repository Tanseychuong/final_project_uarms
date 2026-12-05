#include "services/FeeService.h"

#include "core/Errors.h"
#include "core/TextTable.h"
#include "repositories/FeeRepository.h"
#include "services/AuditService.h"

namespace uarms
{

void FeeService::requireAdmin(const Session& actor)
{
    if (actor.role != Role::Admin)
        throw AccessDeniedError("Only Registry/Admin staff can record or remove payments.");
}

unsigned int FeeService::recordPayment(const Session& actor, FeePayment payment)
{
    requireAdmin(actor);
    payment.recordedBy = actor.personId;
    Transaction tx(db_);
    const unsigned int id = FeePaymentRepository(db_).create(payment);
    AuditService(db_).log(actor.userId, "CREATE", "fee_payments", std::to_string(id),
                          "student=" + std::to_string(payment.studentId) + " amount=" +
                              TextTable::fixed(payment.amount) + " method=" + payment.method);
    tx.commit();
    return id;
}

void FeeService::removePayment(const Session& actor, unsigned int paymentId)
{
    requireAdmin(actor);
    FeePaymentRepository repo(db_);
    auto p = repo.findById(paymentId);
    if (!p)
        throw ValidationError("No such payment.");
    Transaction tx(db_);
    repo.remove(paymentId);
    AuditService(db_).log(actor.userId, "DELETE", "fee_payments", std::to_string(paymentId),
                          "student=" + p->studentNumber + " amount=" + TextTable::fixed(p->amount));
    tx.commit();
}

ResultSet FeeService::balances(const Session& actor, unsigned int studentId)
{
    if (actor.role == Role::Faculty || (actor.role == Role::Student && actor.personId != studentId))
        throw AccessDeniedError("You may only view your own fee account.");
    return db_.query("SELECT semester_id, academic_year, term, billed, paid, billed - paid AS balance "
                     "FROM v_fee_balance WHERE student_id = ? AND (billed > 0 OR paid > 0) "
                     "ORDER BY academic_year, FIELD(term, 'Fall', 'Spring', 'Summer')",
                     {studentId});
}

} // namespace uarms
