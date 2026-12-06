#include "repositories/CourseApprovalRepository.h"

namespace uarms
{

std::string CourseApprovalRepository::selectSql()
{
    return "SELECT a.approval_id, a.student_id, a.course_id, a.semester_id, a.assigned_by, a.status, "
           "a.reviewed_by, a.remarks, a.assigned_at, a.reviewed_at, "
           "st.student_number, CONCAT(ps.first_name, ' ', ps.last_name) AS student_name, "
           "c.code AS course_code, c.title AS course_title, c.credits, c.department_id, "
           "d.code AS department_code, CONCAT(s.academic_year, ' ', s.term) AS semester_label, "
           "CONCAT(pa.first_name, ' ', pa.last_name) AS assigned_by_name, "
           "CONCAT(pr.first_name, ' ', pr.last_name) AS reviewed_by_name "
           "FROM course_approvals a "
           "JOIN students st ON st.person_id = a.student_id "
           "JOIN persons ps ON ps.person_id = a.student_id "
           "JOIN courses c ON c.course_id = a.course_id "
           "JOIN departments d ON d.department_id = c.department_id "
           "JOIN semesters s ON s.semester_id = a.semester_id "
           "LEFT JOIN persons pa ON pa.person_id = a.assigned_by "
           "LEFT JOIN persons pr ON pr.person_id = a.reviewed_by";
}

CourseApproval CourseApprovalRepository::fromRow(const Row& row)
{
    CourseApproval a;
    a.id = colUInt(row, "approval_id");
    a.studentId = colUInt(row, "student_id");
    a.courseId = colUInt(row, "course_id");
    a.semesterId = colUInt(row, "semester_id");
    a.assignedBy = colUInt(row, "assigned_by");
    a.status = colText(row, "status");
    a.reviewedBy = colUInt(row, "reviewed_by");
    a.remarks = colText(row, "remarks");
    a.assignedAt = colText(row, "assigned_at");
    a.reviewedAt = colText(row, "reviewed_at");
    a.studentNumber = colText(row, "student_number");
    a.studentName = colText(row, "student_name");
    a.courseCode = colText(row, "course_code");
    a.courseTitle = colText(row, "course_title");
    a.credits = colDouble(row, "credits");
    a.departmentId = colUInt(row, "department_id");
    a.departmentCode = colText(row, "department_code");
    a.semesterLabel = colText(row, "semester_label");
    a.assignedByName = colText(row, "assigned_by_name");
    a.reviewedByName = colText(row, "reviewed_by_name");
    return a;
}

std::vector<CourseApproval> CourseApprovalRepository::list(const std::string& where,
                                                           const std::vector<SqlParam>& params)
{
    std::vector<CourseApproval> out;
    for (const auto& row :
         db_.query(selectSql() + where + " ORDER BY s.start_date DESC, st.student_number, c.code", params))
        out.push_back(fromRow(row));
    return out;
}

unsigned int CourseApprovalRepository::create(const CourseApproval& a)
{
    db_.execute("INSERT INTO course_approvals (student_id, course_id, semester_id, assigned_by, status, remarks) "
                "VALUES (?, ?, ?, ?, ?, ?)",
                {a.studentId, a.courseId, a.semesterId, SqlParam::idOrNull(a.assignedBy), a.status,
                 SqlParam::textOrNull(a.remarks)});
    return static_cast<unsigned int>(db_.lastInsertId());
}

std::optional<CourseApproval> CourseApprovalRepository::findById(unsigned int id)
{
    auto rows = db_.query(selectSql() + " WHERE a.approval_id = ?", {id});
    if (rows.empty())
        return std::nullopt;
    return fromRow(rows.front());
}

std::vector<CourseApproval> CourseApprovalRepository::findAll()
{
    return list("", {});
}

bool CourseApprovalRepository::update(const CourseApproval& a)
{
    return db_.execute("UPDATE course_approvals SET assigned_by = ?, status = ?, reviewed_by = ?, "
                       "reviewed_at = IF(? IS NULL, NULL, NOW()), remarks = ? WHERE approval_id = ?",
                       {SqlParam::idOrNull(a.assignedBy), a.status, SqlParam::idOrNull(a.reviewedBy),
                        SqlParam::idOrNull(a.reviewedBy), SqlParam::textOrNull(a.remarks), a.id}) > 0;
}

bool CourseApprovalRepository::remove(unsigned int id)
{
    return db_.execute("DELETE FROM course_approvals WHERE approval_id = ?", {id}) > 0;
}

std::vector<CourseApproval> CourseApprovalRepository::findByStudent(unsigned int studentId, unsigned int semesterId)
{
    if (semesterId)
        return list(" WHERE a.student_id = ? AND a.semester_id = ?", {studentId, semesterId});
    return list(" WHERE a.student_id = ?", {studentId});
}

std::vector<CourseApproval> CourseApprovalRepository::findAssignedBy(unsigned int facultyId)
{
    return list(" WHERE a.assigned_by = ?", {facultyId});
}

std::vector<CourseApproval> CourseApprovalRepository::findPendingForHead(unsigned int facultyId)
{
    return list(" WHERE a.status = 'Pending' AND d.head_faculty_id = ?", {facultyId});
}

std::vector<CourseApproval> CourseApprovalRepository::findByStatus(const std::string& status)
{
    if (status.empty())
        return findAll();
    return list(" WHERE a.status = ?", {status});
}

std::optional<CourseApproval> CourseApprovalRepository::find(unsigned int studentId, unsigned int courseId,
                                                             unsigned int semesterId)
{
    auto rows = db_.query(selectSql() + " WHERE a.student_id = ? AND a.course_id = ? AND a.semester_id = ?",
                          {studentId, courseId, semesterId});
    if (rows.empty())
        return std::nullopt;
    return fromRow(rows.front());
}

} // namespace uarms
