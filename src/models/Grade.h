#pragma once
/**
 * @file Grade.h
 * @brief A grade awarded for one enrollment, plus the grading scale entries.
 *
 * Grade is a proper class (not a struct) because it protects an invariant:
 * the score must always be between 0 and 100. The setter enforces it.
 */
#include <string>
#include <vector>

namespace uarms
{

/// One row of the grade_scale table, e.g. "B+" = 75.00-79.99 = 3.5 points.
struct GradeBand
{
    std::string letter;
    double minScore = 0.0;
    double maxScore = 0.0;
    double gradePoint = 0.0;
};

class Grade
{
  public:
    Grade() = default;
    Grade(unsigned int enrollmentId, double score);

    unsigned int getId() const { return id_; }
    void setId(unsigned int v) { id_ = v; }
    unsigned int getEnrollmentId() const { return enrollmentId_; }
    void setEnrollmentId(unsigned int v) { enrollmentId_ = v; }

    double getScore() const { return score_; }
    /// @throws ValidationError if the score is outside 0-100.
    void setScore(double v);

    const std::string& getLetter() const { return letter_; }
    void setLetter(const std::string& v) { letter_ = v; }

    unsigned int getGradedBy() const { return gradedBy_; }
    void setGradedBy(unsigned int v) { gradedBy_ = v; }
    const std::string& getGradedAt() const { return gradedAt_; }
    void setGradedAt(const std::string& v) { gradedAt_ = v; }

    /// Picks the band whose range contains score (bands sorted any way).
    /// @throws ValidationError if no band matches.
    static const GradeBand& bandFor(double score, const std::vector<GradeBand>& scale);

  private:
    unsigned int id_ = 0;
    unsigned int enrollmentId_ = 0;
    double score_ = 0.0;
    std::string letter_;
    unsigned int gradedBy_ = 0; ///< faculty person_id
    std::string gradedAt_;
};

} // namespace uarms
