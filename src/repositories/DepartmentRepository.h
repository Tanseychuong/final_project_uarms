#pragma once
/**
 * @file DepartmentRepository.h
 * @brief CRUD for the departments table. Reference implementation for other repositories.
 */
#include "models/Department.h"
#include "repositories/Repository.h"

namespace uarms
{

class DepartmentRepository : public Repository<Department>
{
  public:
    using Repository::Repository;

    unsigned int create(const Department& d) override;
    std::optional<Department> findById(unsigned int id) override;
    std::vector<Department> findAll() override;
    bool update(const Department& d) override;
    bool remove(unsigned int id) override;

  private:
    static Department fromRow(const Row& row);
};

} // namespace uarms
