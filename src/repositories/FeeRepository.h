#pragma once
/**
 * @file FeeRepository.h
 * @brief CRUD for fee items (what is billed) and fee payments (what is paid).
 */
#include "models/Fee.h"
#include "repositories/Repository.h"

namespace uarms
{

class FeeItemRepository : public Repository<FeeItem>
{
  public:
    using Repository::Repository;

    unsigned int create(const FeeItem& f) override;
    std::optional<FeeItem> findById(unsigned int id) override;
    std::vector<FeeItem> findAll() override;
    bool update(const FeeItem& f) override;
    bool remove(unsigned int id) override;

    std::vector<FeeItem> findBySemester(unsigned int semesterId);

  private:
    static std::string selectSql();
    static FeeItem fromRow(const Row& row);
    static void validate(const FeeItem& f);
};

class FeePaymentRepository : public Repository<FeePayment>
{
  public:
    using Repository::Repository;

    unsigned int create(const FeePayment& p) override;
    std::optional<FeePayment> findById(unsigned int id) override;
    /// Most recent first, capped at 500 rows.
    std::vector<FeePayment> findAll() override;
    bool update(const FeePayment& p) override;
    bool remove(unsigned int id) override;

    std::vector<FeePayment> findByStudent(unsigned int studentId);

  private:
    static std::string selectSql();
    static FeePayment fromRow(const Row& row);
    static void validate(const FeePayment& p);
};

} // namespace uarms
