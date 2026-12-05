#pragma once
/**
 * @file ProgrammeRepository.h
 * @brief CRUD for degree programmes.
 */
#include "models/Academic.h"
#include "repositories/Repository.h"

namespace uarms
{

class ProgrammeRepository : public Repository<Programme>
{
  public:
    using Repository::Repository;

    unsigned int create(const Programme& p) override;
    std::optional<Programme> findById(unsigned int id) override;
    std::vector<Programme> findAll() override;
    bool update(const Programme& p) override;
    /// Refused by MySQL while students are still in the programme; deactivate instead.
    bool remove(unsigned int id) override;

    /// Allowed values of the degree_type column.
    static const std::vector<std::string>& degreeTypes();

  private:
    static Programme fromRow(const Row& row);
    static void validate(const Programme& p);
};

} // namespace uarms
