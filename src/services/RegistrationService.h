#pragma once
/**
 * @file RegistrationService.h
 * @brief Course registration rules: how a student registers for (and drops) semester courses.
 *
 * Rules enforced when registering:
 *  1. Only the student themself or an admin may register a student.
 *  2. The student's status must be Active.
 *  3. The semester's registration must be open and the course must be active.
 *  4. The offering must have a free seat (checked under a row lock, so two
 *     students cannot take the last seat at the same time).
 *  5. No duplicate registration for the same course in the same semester.
 *  6. A course already passed cannot be taken again.
 *  7. The course must have been approved for the student in that semester by
 *     the head of the course's department (see ApprovalService).
 */
#include "db/Database.h"
#include "models/Academic.h"
#include "services/AuthService.h"

#include <vector>

namespace uarms
{

class RegistrationService
{
  public:
    explicit RegistrationService(Database& db) : db_(db) {}

    /// Offerings of approved courses the student can still register for.
    /// @param semesterId 0 = every semester whose registration is open.
    std::vector<CourseOffering> availableOfferings(const Session& actor, unsigned int studentId,
                                                   unsigned int semesterId = 0);

    /// Registers the student. @return the enrollment id.
    /// @throws ValidationError if a rule is broken, AccessDeniedError for the wrong user.
    unsigned int registerCourse(const Session& actor, unsigned int studentId, unsigned int offeringId);

    /// Drops a registration (status becomes 'Dropped'; history is kept).
    /// Students may only drop while registration is open and before a grade exists.
    void dropCourse(const Session& actor, unsigned int studentId, unsigned int enrollmentId);

    /// All of a student's enrollments, newest semester first.
    std::vector<Enrollment> enrollmentsOf(const Session& actor, unsigned int studentId);

  private:
    /// Students may only act on themselves; faculty may not register anyone.
    static void checkActor(const Session& actor, unsigned int studentId);

    Database& db_;
};

} // namespace uarms
