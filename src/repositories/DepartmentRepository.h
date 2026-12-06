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

    /// Appoints a head of department (0 = remove the head).
    /// @throws ValidationError if the lecturer does not belong to this department.
    void setHead(unsigned int departmentId, unsigned int facultyId);

    /// Departments the given lecturer is head of (usually zero or one).
    std::vector<Department> findHeadedBy(unsigned int facultyId);

  private:
    static std::string selectSql();
    static Department fromRow(const Row& row);
};

} // namespace uarms
