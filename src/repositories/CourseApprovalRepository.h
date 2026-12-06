#pragma once
/**
 * @file CourseApprovalRepository.h
 * @brief CRUD for course_approvals (lecturer assigns a course, head of department decides).
 *
 * The rules (who may assign, who may approve) live in ApprovalService.
 */
#include "models/Academic.h"
#include "repositories/Repository.h"

namespace uarms
{

class CourseApprovalRepository : public Repository<CourseApproval>
{
  public:
    using Repository::Repository;

    unsigned int create(const CourseApproval& a) override;
    std::optional<CourseApproval> findById(unsigned int id) override;
    std::vector<CourseApproval> findAll() override;
    /// Saves assigned_by, status, reviewer and remarks. reviewed_at is set when a reviewer is given.
    bool update(const CourseApproval& a) override;
    bool remove(unsigned int id) override;

    /// A student's approvals; semesterId 0 = every semester.
    std::vector<CourseApproval> findByStudent(unsigned int studentId, unsigned int semesterId = 0);
    /// Approvals a lecturer assigned.
    std::vector<CourseApproval> findAssignedBy(unsigned int facultyId);
    /// Pending approvals for courses in the departments this lecturer heads.
    std::vector<CourseApproval> findPendingForHead(unsigned int facultyId);
    /// Filter by status ("" = all).
    std::vector<CourseApproval> findByStatus(const std::string& status);
    std::optional<CourseApproval> find(unsigned int studentId, unsigned int courseId, unsigned int semesterId);

  private:
    std::vector<CourseApproval> list(const std::string& where, const std::vector<SqlParam>& params);
    static std::string selectSql();
    static CourseApproval fromRow(const Row& row);
};

} // namespace uarms
