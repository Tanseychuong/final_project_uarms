#include "repositories/CourseOfferingRepository.h"

#include "core/Errors.h"

namespace uarms
{

std::string CourseOfferingRepository::selectSql()
{
    return "SELECT o.offering_id, o.course_id, o.semester_id, o.faculty_id, o.section, o.capacity, "
           "c.code AS course_code, c.title AS course_title, c.credits, "
           "CONCAT(s.academic_year, ' ', s.term) AS semester_label, "
           "CONCAT(p.first_name, ' ', p.last_name) AS lecturer_name, "
           "(SELECT COUNT(*) FROM enrollments e WHERE e.offering_id = o.offering_id "
           "   AND e.status <> 'Dropped') AS enrolled "
           "FROM course_offerings o "
           "JOIN courses c ON c.course_id = o.course_id "
           "JOIN semesters s ON s.semester_id = o.semester_id "
           "LEFT JOIN persons p ON p.person_id = o.faculty_id";
}

CourseOffering CourseOfferingRepository::fromRow(const Row& row)
{
    CourseOffering o;
    o.id = colUInt(row, "offering_id");
    o.courseId = colUInt(row, "course_id");
    o.semesterId = colUInt(row, "semester_id");
    o.facultyId = colUInt(row, "faculty_id");
    o.section = colText(row, "section");
    o.capacity = colInt(row, "capacity");
    o.courseCode = colText(row, "course_code");
    o.courseTitle = colText(row, "course_title");
    o.credits = colDouble(row, "credits");
    o.semesterLabel = colText(row, "semester_label");
    o.lecturerName = colText(row, "lecturer_name");
    o.enrolledCount = colInt(row, "enrolled");
    return o;
}

std::vector<CourseOffering> CourseOfferingRepository::list(const std::string& where,
                                                           const std::vector<SqlParam>& params)
{
    std::vector<CourseOffering> out;
    for (const auto& row : db_.query(selectSql() + where + " ORDER BY s.start_date DESC, c.code, o.section", params))
        out.push_back(fromRow(row));
    return out;
}

unsigned int CourseOfferingRepository::create(const CourseOffering& o)
{
    if (o.courseId == 0 || o.semesterId == 0)
        throw ValidationError("An offering needs a course and a semester.");
    if (o.capacity < 1)
        throw ValidationError("Capacity must be at least 1.");
    db_.execute("INSERT INTO course_offerings (course_id, semester_id, faculty_id, section, capacity) "
                "VALUES (?, ?, ?, ?, ?)",
                {o.courseId, o.semesterId, SqlParam::idOrNull(o.facultyId), o.section, o.capacity});
    return static_cast<unsigned int>(db_.lastInsertId());
}

std::optional<CourseOffering> CourseOfferingRepository::findById(unsigned int id)
{
    auto rows = db_.query(selectSql() + " WHERE o.offering_id = ?", {id});
    if (rows.empty())
        return std::nullopt;
    return fromRow(rows.front());
}

std::vector<CourseOffering> CourseOfferingRepository::findAll()
{
    return list("", {});
}

bool CourseOfferingRepository::update(const CourseOffering& o)
{
    if (o.capacity < o.enrolledCount)
        throw ValidationError("Capacity cannot be lower than the " + std::to_string(o.enrolledCount) +
                              " students already enrolled.");
    return db_.execute("UPDATE course_offerings SET course_id = ?, semester_id = ?, faculty_id = ?, section = ?, "
                       "capacity = ? WHERE offering_id = ?",
                       {o.courseId, o.semesterId, SqlParam::idOrNull(o.facultyId), o.section, o.capacity,
                        o.id}) > 0;
}

bool CourseOfferingRepository::remove(unsigned int id)
{
    return db_.execute("DELETE FROM course_offerings WHERE offering_id = ?", {id}) > 0;
}

std::vector<CourseOffering> CourseOfferingRepository::findBySemester(unsigned int semesterId)
{
    return list(" WHERE o.semester_id = ?", {semesterId});
}

std::vector<CourseOffering> CourseOfferingRepository::findByFaculty(unsigned int facultyId)
{
    return list(" WHERE o.faculty_id = ?", {facultyId});
}

std::vector<CourseOffering> CourseOfferingRepository::findOpenForStudent(unsigned int studentId,
                                                                         unsigned int semesterId)
{
    // Open semester, active course, approved for this student and semester,
    // and the student is not already registered for that course this semester.
    std::string where = " WHERE s.registration_open = 1 AND c.is_active = 1 "
                        "AND EXISTS (SELECT 1 FROM course_approvals a WHERE a.student_id = ? "
                        "            AND a.course_id = o.course_id AND a.semester_id = o.semester_id "
                        "            AND a.status = 'Approved') "
                        "AND NOT EXISTS (SELECT 1 FROM enrollments e2 "
                        "                JOIN course_offerings o2 ON o2.offering_id = e2.offering_id "
                        "                WHERE e2.student_id = ? AND o2.course_id = o.course_id "
                        "                AND o2.semester_id = o.semester_id AND e2.status <> 'Dropped')";
    std::vector<SqlParam> params{studentId, studentId};
    if (semesterId)
    {
        where += " AND o.semester_id = ?";
        params.emplace_back(semesterId);
    }
    return list(where, params);
}

} // namespace uarms
