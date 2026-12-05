#pragma once
/**
 * @file CourseOfferingRepository.h
 * @brief CRUD for course offerings (a course taught in a semester by a lecturer).
 */
#include "models/Academic.h"
#include "repositories/Repository.h"

namespace uarms
{

class CourseOfferingRepository : public Repository<CourseOffering>
{
  public:
    using Repository::Repository;

    unsigned int create(const CourseOffering& o) override;
    std::optional<CourseOffering> findById(unsigned int id) override;
    std::vector<CourseOffering> findAll() override;
    bool update(const CourseOffering& o) override;
    /// Refused by MySQL while students are enrolled (FK RESTRICT).
    bool remove(unsigned int id) override;

    std::vector<CourseOffering> findBySemester(unsigned int semesterId);
    /// Only the offerings a given lecturer teaches.
    std::vector<CourseOffering> findByFaculty(unsigned int facultyId);
    /// Offerings in semesters with registration open, for active courses,
    /// that the student is not already registered in.
    std::vector<CourseOffering> findOpenForStudent(unsigned int studentId);

  private:
    static std::string selectSql();
    static CourseOffering fromRow(const Row& row);
    std::vector<CourseOffering> list(const std::string& where, const std::vector<SqlParam>& params);
};

} // namespace uarms
