#pragma once
/**
 * @file FeeService.h
 * @brief Recording fee payments and reading balances, with role checks and auditing.
 */
#include "db/Database.h"
#include "models/Fee.h"
#include "services/AuthService.h"

namespace uarms
{

class FeeService
{
  public:
    explicit FeeService(Database& db) : db_(db) {}

    /// Admin only. Stamps the payment with the admin who recorded it. @return payment id.
    unsigned int recordPayment(const Session& actor, FeePayment payment);

    /// Admin only. Removes a payment entered by mistake (audited).
    void removePayment(const Session& actor, unsigned int paymentId);

    /// Billed / paid / balance per semester for one student (semester rows with any activity).
    /// Students may only see their own.
    ResultSet balances(const Session& actor, unsigned int studentId);

  private:
    static void requireAdmin(const Session& actor);
    Database& db_;
};

} // namespace uarms
