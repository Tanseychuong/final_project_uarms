#pragma once
/**
 * @file StudentRepository.h
 * @brief CRUD for students (persons + students tables).
 */
#include "models/Student.h"
#include "repositories/PersonRepository.h"

namespace uarms
{

class StudentRepository : public PersonRepository<Student>
{
  public:
    using PersonRepository::PersonRepository;

    /// Looks a student up by their student number (indexed, fast).
    std::optional<Student> findByNumber(const std::string& studentNumber);

    /// Next free number for an admission year, e.g. "2026-0004".
    std::string nextStudentNumber(int admissionYear);

    /// Changes only the status (Active, Suspended, Withdrawn, Graduated).
    bool setStatus(unsigned int personId, const std::string& status);

    /// Students in one programme.
    std::vector<Student> findByProgramme(unsigned int programmeId);

  protected:
    std::string personType() const override { return "Student"; }
    std::string selectSql() const override;
    std::string numberColumn() const override { return "s.student_number"; }
    Student fromRow(const Row& row) const override;
    void insertDetails(const Student& s, unsigned int personId) override;
    void updateDetails(const Student& s) override;
};

} // namespace uarms
