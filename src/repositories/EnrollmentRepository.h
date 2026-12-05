#pragma once
/**
 * @file EnrollmentRepository.h
 * @brief CRUD for enrollments (student registrations in course offerings).
 *
 * Business rules (capacity, open registration, duplicates) are NOT checked
 * here: they live in RegistrationService, which calls this repository.
 */
#include "models/Academic.h"
#include "repositories/Repository.h"

namespace uarms
{

class EnrollmentRepository : public Repository<Enrollment>
{
  public:
    using Repository::Repository;

    unsigned int create(const Enrollment& e) override;
    std::optional<Enrollment> findById(unsigned int id) override;
    std::vector<Enrollment> findAll() override;
    /// Updates the status only (student and offering never change).
    bool update(const Enrollment& e) override;
    /// Deletes the enrolment and its grade (cascade). Prefer status = 'Dropped' to keep history.
    bool remove(unsigned int id) override;

    std::vector<Enrollment> findByStudent(unsigned int studentId);
    std::optional<Enrollment> findByStudentAndOffering(unsigned int studentId, unsigned int offeringId);
    /// Class list: enrollment_id, student_number, student_name, status, score, letter.
    ResultSet classList(unsigned int offeringId);

  private:
    static std::string selectSql();
    static Enrollment fromRow(const Row& row);
};

} // namespace uarms
