#include "repositories/DepartmentRepository.h"

#include "core/Errors.h"

namespace uarms
{

std::string DepartmentRepository::selectSql()
{
    return "SELECT d.department_id, d.code, d.name, d.head_faculty_id, "
           "CONCAT(p.first_name, ' ', p.last_name) AS head_name "
           "FROM departments d LEFT JOIN persons p ON p.person_id = d.head_faculty_id";
}

Department DepartmentRepository::fromRow(const Row& row)
{
    Department d;
    d.id = colUInt(row, "department_id");
    d.code = colText(row, "code");
    d.name = colText(row, "name");
    d.headId = colUInt(row, "head_faculty_id");
    d.headName = colText(row, "head_name");
    return d;
}

unsigned int DepartmentRepository::create(const Department& d)
{
    // A brand-new department has no lecturers yet, so no head: appoint one later with setHead().
    db_.execute("INSERT INTO departments (code, name) VALUES (?, ?)", {d.code, d.name});
    return static_cast<unsigned int>(db_.lastInsertId());
}

std::optional<Department> DepartmentRepository::findById(unsigned int id)
{
    auto rows = db_.query(selectSql() + " WHERE d.department_id = ?", {id});
    if (rows.empty())
        return std::nullopt;
    return fromRow(rows.front());
}

std::vector<Department> DepartmentRepository::findAll()
{
    std::vector<Department> out;
    for (const auto& row : db_.query(selectSql() + " ORDER BY d.code"))
        out.push_back(fromRow(row));
    return out;
}

bool DepartmentRepository::update(const Department& d)
{
    return db_.execute("UPDATE departments SET code = ?, name = ? WHERE department_id = ?",
                       {d.code, d.name, d.id}) > 0;
}

bool DepartmentRepository::remove(unsigned int id)
{
    // Fails with a DatabaseError (FK constraint) if programmes/courses still reference it.
    return db_.execute("DELETE FROM departments WHERE department_id = ?", {id}) > 0;
}

void DepartmentRepository::setHead(unsigned int departmentId, unsigned int facultyId)
{
    if (facultyId != 0)
    {
        auto rows = db_.query("SELECT department_id FROM faculty WHERE person_id = ?", {facultyId});
        if (rows.empty())
            throw ValidationError("No lecturer with id " + std::to_string(facultyId) + ".");
        if (colUInt(rows.front(), "department_id") != departmentId)
            throw ValidationError("The head of department must be a lecturer in that department.");
    }
    if (db_.execute("UPDATE departments SET head_faculty_id = ? WHERE department_id = ?",
                    {SqlParam::idOrNull(facultyId), departmentId}) == 0 &&
        !findById(departmentId))
        throw ValidationError("No such department.");
}

std::vector<Department> DepartmentRepository::findHeadedBy(unsigned int facultyId)
{
    std::vector<Department> out;
    for (const auto& row : db_.query(selectSql() + " WHERE d.head_faculty_id = ? ORDER BY d.code", {facultyId}))
        out.push_back(fromRow(row));
    return out;
}

} // namespace uarms
