#pragma once
/**
 * @file GradeService.h
 * @brief How a faculty member assigns grades, with access control and an audit trail.
 *
 * A lecturer can only see class lists for, and grade, the offerings they teach.
 * The letter grade is never typed in: it is derived from the score using the
 * grade_scale table, so it can never disagree with the score.
 */
#include "db/Database.h"
#include "models/Academic.h"
#include "models/Grade.h"
#include "services/AuthService.h"

#include <vector>

namespace uarms
{

class GradeService
{
  public:
    explicit GradeService(Database& db) : db_(db) {}

    /// Offerings taught by the logged-in lecturer.
    std::vector<CourseOffering> myOfferings(const Session& actor);

    /// Class list (enrollment_id, student_number, student_name, status, score, letter).
    /// Faculty: own offerings only. Admin: any offering.
    ResultSet classList(const Session& actor, unsigned int offeringId);

    /// Creates or updates the grade for one enrollment and marks it Completed.
    /// @return the saved grade (with its letter).
    Grade recordGrade(const Session& actor, unsigned int enrollmentId, double score);

    /// Deletes a grade (e.g. entered for the wrong student); enrollment goes back to Registered.
    void removeGrade(const Session& actor, unsigned int enrollmentId);

  private:
    /// Throws unless actor is Faculty and teaches the offering that enrollmentId belongs to.
    /// @return the offering's course code (for audit messages).
    std::string checkOwnsEnrollment(const Session& actor, unsigned int enrollmentId);

    Database& db_;
};

} // namespace uarms
