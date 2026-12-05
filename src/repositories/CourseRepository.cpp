#include "repositories/CourseRepository.h"

#include "core/Errors.h"

namespace uarms
{

namespace
{
const char* kSelect = "SELECT course_id, code, title, credits, department_id, description, is_active FROM courses";
}

Course CourseRepository::fromRow(const Row& row)
{
    Course c;
    c.id = colUInt(row, "course_id");
    c.code = colText(row, "code");
    c.title = colText(row, "title");
    c.credits = colDouble(row, "credits");
    c.departmentId = colUInt(row, "department_id");
    c.description = colText(row, "description");
    c.isActive = colBool(row, "is_active");
    return c;
}

void CourseRepository::validate(const Course& c)
{
    if (c.code.empty() || c.title.empty())
        throw ValidationError("Course code and title are required.");
    if (c.credits <= 0 || c.credits > 10)
        throw ValidationError("Credits must be greater than 0 and at most 10.");
    if (c.departmentId == 0)
        throw ValidationError("A course must belong to a department.");
}

unsigned int CourseRepository::create(const Course& c)
{
    validate(c);
    db_.execute("INSERT INTO courses (code, title, credits, department_id, description, is_active) "
                "VALUES (?, ?, ?, ?, ?, ?)",
                {c.code, c.title, c.credits, c.departmentId, SqlParam::textOrNull(c.description), c.isActive});
    return static_cast<unsigned int>(db_.lastInsertId());
}

std::optional<Course> CourseRepository::findById(unsigned int id)
{
    auto rows = db_.query(std::string(kSelect) + " WHERE course_id = ?", {id});
    if (rows.empty())
        return std::nullopt;
    return fromRow(rows.front());
}

std::optional<Course> CourseRepository::findByCode(const std::string& code)
{
    auto rows = db_.query(std::string(kSelect) + " WHERE code = ?", {code});
    if (rows.empty())
        return std::nullopt;
    return fromRow(rows.front());
}

std::vector<Course> CourseRepository::findAll()
{
    std::vector<Course> out;
    for (const auto& row : db_.query(std::string(kSelect) + " ORDER BY code"))
        out.push_back(fromRow(row));
    return out;
}

bool CourseRepository::update(const Course& c)
{
    validate(c);
    return db_.execute("UPDATE courses SET code = ?, title = ?, credits = ?, department_id = ?, description = ?, "
                       "is_active = ? WHERE course_id = ?",
                       {c.code, c.title, c.credits, c.departmentId, SqlParam::textOrNull(c.description),
                        c.isActive, c.id}) > 0;
}

bool CourseRepository::remove(unsigned int id)
{
    return db_.execute("DELETE FROM courses WHERE course_id = ?", {id}) > 0;
}

bool CourseRepository::setActive(unsigned int id, bool active)
{
    return db_.execute("UPDATE courses SET is_active = ? WHERE course_id = ?", {active, id}) > 0;
}

void CourseRepository::addToProgramme(unsigned int programmeId, unsigned int courseId, bool isCore,
                                      int recommendedYear)
{
    db_.execute("INSERT INTO programme_courses (programme_id, course_id, is_core, recommended_year) "
                "VALUES (?, ?, ?, ?) ON DUPLICATE KEY UPDATE is_core = VALUES(is_core), "
                "recommended_year = VALUES(recommended_year)",
                {programmeId, courseId, isCore, recommendedYear ? SqlParam(recommendedYear) : SqlParam(nullptr)});
}

bool CourseRepository::removeFromProgramme(unsigned int programmeId, unsigned int courseId)
{
    return db_.execute("DELETE FROM programme_courses WHERE programme_id = ? AND course_id = ?",
                       {programmeId, courseId}) > 0;
}

ResultSet CourseRepository::curriculum(unsigned int programmeId)
{
    return db_.query("SELECT c.course_id, c.code, c.title, c.credits, "
                     "IF(pc.is_core, 'Core', 'Elective') AS type, pc.recommended_year "
                     "FROM programme_courses pc JOIN courses c ON c.course_id = pc.course_id "
                     "WHERE pc.programme_id = ? ORDER BY pc.recommended_year, c.code",
                     {programmeId});
}

} // namespace uarms
