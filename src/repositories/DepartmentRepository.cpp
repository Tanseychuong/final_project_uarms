#include "repositories/DepartmentRepository.h"

namespace uarms
{

Department DepartmentRepository::fromRow(const Row& row)
{
    Department d;
    d.id = static_cast<unsigned int>(std::stoul(row.at("department_id")));
    d.code = row.at("code");
    d.name = row.at("name");
    return d;
}

unsigned int DepartmentRepository::create(const Department& d)
{
    db_.execute("INSERT INTO departments (code, name) VALUES (?, ?)", {d.code, d.name});
    return static_cast<unsigned int>(db_.lastInsertId());
}

std::optional<Department> DepartmentRepository::findById(unsigned int id)
{
    auto rows = db_.query("SELECT department_id, code, name FROM departments WHERE department_id = ?", {id});
    if (rows.empty())
        return std::nullopt;
    return fromRow(rows.front());
}

std::vector<Department> DepartmentRepository::findAll()
{
    std::vector<Department> out;
    for (const auto& row : db_.query("SELECT department_id, code, name FROM departments ORDER BY code"))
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

} // namespace uarms
