#include "repositories/StudentRepository.h"

#include <algorithm>
#include <cstdio>

namespace uarms
{

std::string StudentRepository::selectSql() const
{
    return "SELECT " + personColumns() +
           ", s.student_number, s.programme_id, pr.code AS programme_code, s.admission_year, "
           "s.expected_grad_year, s.previous_school, s.guardian_name, s.guardian_phone, s.status "
           "FROM persons p JOIN students s ON s.person_id = p.person_id "
           "JOIN programmes pr ON pr.programme_id = s.programme_id";
}

Student StudentRepository::fromRow(const Row& row) const
{
    Student s;
    readPersonFields(s, row);
    s.setStudentNumber(colText(row, "student_number"));
    s.setProgrammeId(colUInt(row, "programme_id"));
    s.setProgrammeCode(colText(row, "programme_code"));
    s.setAdmissionYear(colInt(row, "admission_year"));
    s.setExpectedGradYear(colInt(row, "expected_grad_year"));
    s.setPreviousSchool(colText(row, "previous_school"));
    s.setGuardianName(colText(row, "guardian_name"));
    s.setGuardianPhone(colText(row, "guardian_phone"));
    s.setStatus(colText(row, "status"));
    return s;
}

void StudentRepository::insertDetails(const Student& s, unsigned int personId)
{
    db_.execute("INSERT INTO students (person_id, student_number, programme_id, admission_year, "
                "expected_grad_year, previous_school, guardian_name, guardian_phone, status) "
                "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)",
                {personId, s.getStudentNumber(), s.getProgrammeId(), s.getAdmissionYear(),
                 s.getExpectedGradYear() ? SqlParam(s.getExpectedGradYear()) : SqlParam(nullptr),
                 SqlParam::textOrNull(s.getPreviousSchool()), SqlParam::textOrNull(s.getGuardianName()),
                 SqlParam::textOrNull(s.getGuardianPhone()), s.getStatus()});
}

void StudentRepository::updateDetails(const Student& s)
{
    db_.execute("UPDATE students SET student_number = ?, programme_id = ?, admission_year = ?, "
                "expected_grad_year = ?, previous_school = ?, guardian_name = ?, guardian_phone = ?, status = ? "
                "WHERE person_id = ?",
                {s.getStudentNumber(), s.getProgrammeId(), s.getAdmissionYear(),
                 s.getExpectedGradYear() ? SqlParam(s.getExpectedGradYear()) : SqlParam(nullptr),
                 SqlParam::textOrNull(s.getPreviousSchool()), SqlParam::textOrNull(s.getGuardianName()),
                 SqlParam::textOrNull(s.getGuardianPhone()), s.getStatus(), s.getId()});
}

std::optional<Student> StudentRepository::findByNumber(const std::string& studentNumber)
{
    auto rows = db_.query(selectSql() + " WHERE s.student_number = ?", {studentNumber});
    if (rows.empty())
        return std::nullopt;
    return fromRow(rows.front());
}

std::string StudentRepository::nextStudentNumber(int admissionYear)
{
    const std::string prefix = std::to_string(admissionYear) + "-";
    auto rows = db_.query("SELECT MAX(CAST(SUBSTRING(student_number, 6) AS UNSIGNED)) AS last_seq "
                          "FROM students WHERE student_number LIKE ?",
                          {prefix + "%"});
    const int next = (rows.empty() ? 0 : colInt(rows.front(), "last_seq")) + 1;
    char buf[8];
    std::snprintf(buf, sizeof buf, "%04d", std::min(next, 9999));
    return prefix + buf;
}

bool StudentRepository::setStatus(unsigned int personId, const std::string& status)
{
    return db_.execute("UPDATE students SET status = ? WHERE person_id = ?", {status, personId}) > 0;
}

std::vector<Student> StudentRepository::findByProgramme(unsigned int programmeId)
{
    std::vector<Student> out;
    for (const auto& row :
         db_.query(selectSql() + " WHERE s.programme_id = ? ORDER BY s.student_number", {programmeId}))
        out.push_back(fromRow(row));
    return out;
}

} // namespace uarms
