#include "repositories/GradeRepository.h"

namespace uarms
{

namespace
{
const char* kSelect = "SELECT grade_id, enrollment_id, score, letter, graded_by, graded_at FROM grades";
}

Grade GradeRepository::fromRow(const Row& row)
{
    Grade g;
    g.setId(colUInt(row, "grade_id"));
    g.setEnrollmentId(colUInt(row, "enrollment_id"));
    g.setScore(colDouble(row, "score"));
    g.setLetter(colText(row, "letter"));
    g.setGradedBy(colUInt(row, "graded_by"));
    g.setGradedAt(colText(row, "graded_at"));
    return g;
}

unsigned int GradeRepository::create(const Grade& g)
{
    db_.execute("INSERT INTO grades (enrollment_id, score, letter, graded_by) VALUES (?, ?, ?, ?)",
                {g.getEnrollmentId(), g.getScore(), g.getLetter(), SqlParam::idOrNull(g.getGradedBy())});
    return static_cast<unsigned int>(db_.lastInsertId());
}

std::optional<Grade> GradeRepository::findById(unsigned int id)
{
    auto rows = db_.query(std::string(kSelect) + " WHERE grade_id = ?", {id});
    if (rows.empty())
        return std::nullopt;
    return fromRow(rows.front());
}

std::optional<Grade> GradeRepository::findByEnrollment(unsigned int enrollmentId)
{
    auto rows = db_.query(std::string(kSelect) + " WHERE enrollment_id = ?", {enrollmentId});
    if (rows.empty())
        return std::nullopt;
    return fromRow(rows.front());
}

std::vector<Grade> GradeRepository::findAll()
{
    std::vector<Grade> out;
    for (const auto& row : db_.query(std::string(kSelect) + " ORDER BY grade_id"))
        out.push_back(fromRow(row));
    return out;
}

bool GradeRepository::update(const Grade& g)
{
    return db_.execute("UPDATE grades SET score = ?, letter = ?, graded_by = ? WHERE grade_id = ?",
                       {g.getScore(), g.getLetter(), SqlParam::idOrNull(g.getGradedBy()), g.getId()}) > 0;
}

bool GradeRepository::remove(unsigned int id)
{
    return db_.execute("DELETE FROM grades WHERE grade_id = ?", {id}) > 0;
}

std::vector<GradeBand> GradeRepository::scale()
{
    std::vector<GradeBand> out;
    for (const auto& row :
         db_.query("SELECT letter, min_score, max_score, grade_point FROM grade_scale ORDER BY min_score DESC"))
        out.push_back({colText(row, "letter"), colDouble(row, "min_score"), colDouble(row, "max_score"),
                       colDouble(row, "grade_point")});
    return out;
}

std::string GradeRepository::degreeClassFor(double cgpa)
{
    auto rows = db_.query("SELECT class_name FROM degree_classes WHERE ? BETWEEN min_cgpa AND max_cgpa "
                          "ORDER BY rank_order LIMIT 1",
                          {cgpa});
    return rows.empty() ? std::string() : colText(rows.front(), "class_name");
}

} // namespace uarms
