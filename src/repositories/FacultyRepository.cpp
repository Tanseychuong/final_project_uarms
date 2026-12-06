#include "repositories/FacultyRepository.h"

namespace uarms
{

std::string FacultyRepository::selectSql() const
{
    return "SELECT " + personColumns() +
           ", f.staff_number, f.department_id, d.code AS department_code, f.academic_rank, "
           "f.highest_qualification, f.specialization, f.hire_date "
           "FROM persons p JOIN faculty f ON f.person_id = p.person_id "
           "JOIN departments d ON d.department_id = f.department_id";
}

Faculty FacultyRepository::fromRow(const Row& row) const
{
    Faculty f;
    readPersonFields(f, row);
    f.setStaffNumber(colText(row, "staff_number"));
    f.setDepartmentId(colUInt(row, "department_id"));
    f.setDepartmentCode(colText(row, "department_code"));
    f.setAcademicRank(colText(row, "academic_rank"));
    f.setHighestQualification(colText(row, "highest_qualification"));
    f.setSpecialization(colText(row, "specialization"));
    f.setHireDate(colText(row, "hire_date"));
    return f;
}

void FacultyRepository::insertDetails(const Faculty& f, unsigned int personId)
{
    db_.execute("INSERT INTO faculty (person_id, staff_number, department_id, academic_rank, "
                "highest_qualification, specialization, hire_date) VALUES (?, ?, ?, ?, ?, ?, ?)",
                {personId, f.getStaffNumber(), f.getDepartmentId(), f.getAcademicRank(),
                 SqlParam::textOrNull(f.getHighestQualification()), SqlParam::textOrNull(f.getSpecialization()),
                 SqlParam::textOrNull(f.getHireDate())});
}

void FacultyRepository::updateDetails(const Faculty& f)
{
    // A lecturer who moves to another department stops being head of the old one.
    db_.execute("UPDATE departments SET head_faculty_id = NULL WHERE head_faculty_id = ? AND department_id <> ?",
                {f.getId(), f.getDepartmentId()});
    db_.execute("UPDATE faculty SET staff_number = ?, department_id = ?, academic_rank = ?, "
                "highest_qualification = ?, specialization = ?, hire_date = ? WHERE person_id = ?",
                {f.getStaffNumber(), f.getDepartmentId(), f.getAcademicRank(),
                 SqlParam::textOrNull(f.getHighestQualification()), SqlParam::textOrNull(f.getSpecialization()),
                 SqlParam::textOrNull(f.getHireDate()), f.getId()});
}

std::vector<Faculty> FacultyRepository::findByDepartment(unsigned int departmentId)
{
    std::vector<Faculty> out;
    for (const auto& row : db_.query(selectSql() + " WHERE f.department_id = ? ORDER BY p.last_name", {departmentId}))
        out.push_back(fromRow(row));
    return out;
}

} // namespace uarms
