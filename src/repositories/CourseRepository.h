#pragma once
/**
 * @file CourseRepository.h
 * @brief CRUD for the course catalogue, plus programme curriculum links.
 */
#include "models/Academic.h"
#include "repositories/Repository.h"

namespace uarms
{

class CourseRepository : public Repository<Course>
{
  public:
    using Repository::Repository;

    unsigned int create(const Course& c) override;
    std::optional<Course> findById(unsigned int id) override;
    std::vector<Course> findAll() override;
    bool update(const Course& c) override;
    /// Refused by MySQL (FK RESTRICT) if the course has ever been offered. Use deactivate().
    bool remove(unsigned int id) override;

    std::optional<Course> findByCode(const std::string& code);
    /// Retires a course without losing its history (is_active = 0).
    bool setActive(unsigned int id, bool active);

    // --- Curriculum (programme_courses) ------------------------------------------
    void addToProgramme(unsigned int programmeId, unsigned int courseId, bool isCore, int recommendedYear);
    bool removeFromProgramme(unsigned int programmeId, unsigned int courseId);
    /// Courses in a programme's curriculum with is_core and recommended_year.
    ResultSet curriculum(unsigned int programmeId);

  private:
    static Course fromRow(const Row& row);
    static void validate(const Course& c);
};

} // namespace uarms
