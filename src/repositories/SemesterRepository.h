#pragma once
/**
 * @file SemesterRepository.h
 * @brief CRUD for semesters, and opening/closing course registration.
 */
#include "models/Academic.h"
#include "repositories/Repository.h"

namespace uarms
{

class SemesterRepository : public Repository<Semester>
{
  public:
    using Repository::Repository;

    unsigned int create(const Semester& s) override;
    std::optional<Semester> findById(unsigned int id) override;
    /// Newest first.
    std::vector<Semester> findAll() override;
    bool update(const Semester& s) override;
    bool remove(unsigned int id) override;

    /// Opens or closes course registration for a semester.
    bool setRegistrationOpen(unsigned int id, bool open);

    static const std::vector<std::string>& terms();

  private:
    static Semester fromRow(const Row& row);
    static void validate(const Semester& s);
};

} // namespace uarms
