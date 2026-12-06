#pragma once
/**
 * @file Academic.h
 * @brief Plain data classes for the academic catalogue: Programme, Course,
 *        Semester, CourseOffering, Enrollment and CourseApproval.
 *
 * These mirror one table each. They hold data only; the rules that act on them
 * live in the services (RegistrationService, GradeService) and the SQL lives in
 * the repositories. Optional foreign keys use 0 to mean "none" (SQL NULL).
 */
#include <string>

namespace uarms
{

/// A degree programme (e.g. BSc Computer Science) offered by a department.
struct Programme
{
    unsigned int id = 0;
    unsigned int departmentId = 0;
    std::string code;              ///< e.g. BSCS
    std::string name;
    std::string degreeType = "BSc"; ///< BSc, BA, MSc, MA, PhD, Diploma
    int durationYears = 4;
    double requiredCredits = 40.0;  ///< credits needed to graduate
    bool isActive = true;
};

/// A course in the catalogue (e.g. CS313). Taught many times through CourseOffering.
struct Course
{
    unsigned int id = 0;
    std::string code;
    std::string title;
    double credits = 1.0;
    unsigned int departmentId = 0;
    std::string description;
    bool isActive = true; ///< retired courses are deactivated, never deleted
};

/// An academic term, e.g. Fall of 2026/2027.
struct Semester
{
    unsigned int id = 0;
    std::string academicYear;     ///< e.g. 2026/2027
    std::string term = "Fall";    ///< Fall, Spring, Summer
    std::string startDate;        ///< YYYY-MM-DD
    std::string endDate;          ///< YYYY-MM-DD
    bool registrationOpen = false; ///< students may only register while this is true

    /// Human-readable label such as "2026/2027 Fall".
    std::string label() const { return academicYear + " " + term; }
};

/// A course taught in a particular semester by a particular lecturer (a "class").
struct CourseOffering
{
    unsigned int id = 0;
    unsigned int courseId = 0;
    unsigned int semesterId = 0;
    unsigned int facultyId = 0; ///< 0 = no lecturer assigned yet
    std::string section = "A";
    int capacity = 60;

    // Read-only details joined in by the repository for display.
    std::string courseCode;
    std::string courseTitle;
    double credits = 0.0;
    std::string semesterLabel;
    std::string lecturerName;
    int enrolledCount = 0;

    /// Seats still free.
    int seatsLeft() const { return capacity - enrolledCount; }
};

/// A student's registration in one course offering.
struct Enrollment
{
    unsigned int id = 0;
    unsigned int studentId = 0;
    unsigned int offeringId = 0;
    std::string status = "Registered"; ///< Registered, Dropped, Completed
    std::string enrolledOn;

    // Read-only details for display.
    std::string courseCode;
    std::string courseTitle;
    std::string semesterLabel;
    std::string letter; ///< grade letter if graded
};

/**
 * A lecturer's request that a student take a course in a semester, and the head
 * of department's decision on it. Students can only register for Approved courses.
 */
struct CourseApproval
{
    unsigned int id = 0;
    unsigned int studentId = 0;
    unsigned int courseId = 0;
    unsigned int semesterId = 0;
    unsigned int assignedBy = 0;     ///< lecturer who assigned the course (0 = unknown)
    std::string status = "Pending";  ///< Pending, Approved, Rejected
    unsigned int reviewedBy = 0;     ///< head of department who decided (0 = not yet)
    std::string remarks;

    // Read-only details joined in by the repository for display.
    std::string assignedAt;
    std::string reviewedAt;
    std::string studentNumber;
    std::string studentName;
    std::string courseCode;
    std::string courseTitle;
    double credits = 0.0;
    unsigned int departmentId = 0; ///< the course's department (whose head decides)
    std::string departmentCode;
    std::string semesterLabel;
    std::string assignedByName;
    std::string reviewedByName;

};

} // namespace uarms
