#pragma once
/**
 * @file GradeRepository.h
 * @brief CRUD for grades, plus the grading scale and degree classes.
 *
 * Who may grade what is decided by GradeService, not here.
 */
#include "models/Grade.h"
#include "repositories/Repository.h"

namespace uarms
{

class GradeRepository : public Repository<Grade>
{
  public:
    using Repository::Repository;

    unsigned int create(const Grade& g) override;
    std::optional<Grade> findById(unsigned int id) override;
    std::vector<Grade> findAll() override;
    bool update(const Grade& g) override;
    bool remove(unsigned int id) override;

    std::optional<Grade> findByEnrollment(unsigned int enrollmentId);

    /// The grade_scale table (letter, score range, grade point).
    std::vector<GradeBand> scale();

    /// Degree class for a CGPA (e.g. "Second Class Upper"), or "" if below Pass.
    std::string degreeClassFor(double cgpa);

  private:
    static Grade fromRow(const Row& row);
};

} // namespace uarms
