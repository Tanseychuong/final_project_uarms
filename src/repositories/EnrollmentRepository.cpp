#include "repositories/EnrollmentRepository.h"

namespace uarms
{

std::string EnrollmentRepository::selectSql()
{
    return "SELECT e.enrollment_id, e.student_id, e.offering_id, e.status, e.enrolled_on, "
           "c.code AS course_code, c.title AS course_title, "
           "CONCAT(s.academic_year, ' ', s.term) AS semester_label, g.letter "
           "FROM enrollments e "
           "JOIN course_offerings o ON o.offering_id = e.offering_id "
           "JOIN courses c ON c.course_id = o.course_id "
           "JOIN semesters s ON s.semester_id = o.semester_id "
           "LEFT JOIN grades g ON g.enrollment_id = e.enrollment_id";
}

Enrollment EnrollmentRepository::fromRow(const Row& row)
{
    Enrollment e;
    e.id = colUInt(row, "enrollment_id");
    e.studentId = colUInt(row, "student_id");
    e.offeringId = colUInt(row, "offering_id");
    e.status = colText(row, "status");
    e.enrolledOn = colText(row, "enrolled_on");
    e.courseCode = colText(row, "course_code");
    e.courseTitle = colText(row, "course_title");
    e.semesterLabel = colText(row, "semester_label");
    e.letter = colText(row, "letter");
    return e;
}

unsigned int EnrollmentRepository::create(const Enrollment& e)
{
    db_.execute("INSERT INTO enrollments (student_id, offering_id, status) VALUES (?, ?, ?)",
                {e.studentId, e.offeringId, e.status});
    return static_cast<unsigned int>(db_.lastInsertId());
}

std::optional<Enrollment> EnrollmentRepository::findById(unsigned int id)
{
    auto rows = db_.query(selectSql() + " WHERE e.enrollment_id = ?", {id});
    if (rows.empty())
        return std::nullopt;
    return fromRow(rows.front());
}

std::vector<Enrollment> EnrollmentRepository::findAll()
{
    std::vector<Enrollment> out;
    for (const auto& row : db_.query(selectSql() + " ORDER BY e.enrollment_id"))
        out.push_back(fromRow(row));
    return out;
}

bool EnrollmentRepository::update(const Enrollment& e)
{
    return db_.execute("UPDATE enrollments SET status = ? WHERE enrollment_id = ?", {e.status, e.id}) > 0;
}

bool EnrollmentRepository::remove(unsigned int id)
{
    return db_.execute("DELETE FROM enrollments WHERE enrollment_id = ?", {id}) > 0;
}

std::vector<Enrollment> EnrollmentRepository::findByStudent(unsigned int studentId)
{
    std::vector<Enrollment> out;
    for (const auto& row :
         db_.query(selectSql() + " WHERE e.student_id = ? ORDER BY s.start_date DESC, c.code", {studentId}))
        out.push_back(fromRow(row));
    return out;
}

std::optional<Enrollment> EnrollmentRepository::findByStudentAndOffering(unsigned int studentId,
                                                                         unsigned int offeringId)
{
    auto rows = db_.query(selectSql() + " WHERE e.student_id = ? AND e.offering_id = ?", {studentId, offeringId});
    if (rows.empty())
        return std::nullopt;
    return fromRow(rows.front());
}

ResultSet EnrollmentRepository::classList(unsigned int offeringId)
{
    return db_.query("SELECT e.enrollment_id, st.student_number, "
                     "CONCAT(p.first_name, ' ', p.last_name) AS student_name, e.status, g.score, g.letter "
                     "FROM enrollments e "
                     "JOIN students st ON st.person_id = e.student_id "
                     "JOIN persons p ON p.person_id = e.student_id "
                     "LEFT JOIN grades g ON g.enrollment_id = e.enrollment_id "
                     "WHERE e.offering_id = ? AND e.status <> 'Dropped' "
                     "ORDER BY p.last_name, p.first_name",
                     {offeringId});
}

} // namespace uarms
