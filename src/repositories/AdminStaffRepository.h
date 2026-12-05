#pragma once
/**
 * @file AdminStaffRepository.h
 * @brief CRUD for registry / admin staff (persons + admin_staff tables).
 */
#include "models/AdminStaff.h"
#include "repositories/PersonRepository.h"

namespace uarms
{

class AdminStaffRepository : public PersonRepository<AdminStaff>
{
  public:
    using PersonRepository::PersonRepository;

  protected:
    std::string personType() const override { return "Admin"; }
    std::string selectSql() const override;
    std::string numberColumn() const override { return "a.staff_number"; }
    AdminStaff fromRow(const Row& row) const override;
    void insertDetails(const AdminStaff& a, unsigned int personId) override;
    void updateDetails(const AdminStaff& a) override;
};

} // namespace uarms
