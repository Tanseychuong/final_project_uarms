#pragma once
/**
 * @file FacultyRepository.h
 * @brief CRUD for lecturers (persons + faculty tables).
 */
#include "models/Faculty.h"
#include "repositories/PersonRepository.h"

namespace uarms
{

class FacultyRepository : public PersonRepository<Faculty>
{
  public:
    using PersonRepository::PersonRepository;

    /// Lecturers in one department.
    std::vector<Faculty> findByDepartment(unsigned int departmentId);

  protected:
    std::string personType() const override { return "Faculty"; }
    std::string selectSql() const override;
    std::string numberColumn() const override { return "f.staff_number"; }
    Faculty fromRow(const Row& row) const override;
    void insertDetails(const Faculty& f, unsigned int personId) override;
    void updateDetails(const Faculty& f) override;
};

} // namespace uarms
