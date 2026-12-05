#include "repositories/AdminStaffRepository.h"

namespace uarms
{

std::string AdminStaffRepository::selectSql() const
{
    return "SELECT " + personColumns() +
           ", a.staff_number, a.office, a.position, a.hire_date "
           "FROM persons p JOIN admin_staff a ON a.person_id = p.person_id";
}

AdminStaff AdminStaffRepository::fromRow(const Row& row) const
{
    AdminStaff a;
    readPersonFields(a, row);
    a.setStaffNumber(colText(row, "staff_number"));
    a.setOffice(colText(row, "office"));
    a.setPosition(colText(row, "position"));
    a.setHireDate(colText(row, "hire_date"));
    return a;
}

void AdminStaffRepository::insertDetails(const AdminStaff& a, unsigned int personId)
{
    db_.execute("INSERT INTO admin_staff (person_id, staff_number, office, position, hire_date) "
                "VALUES (?, ?, ?, ?, ?)",
                {personId, a.getStaffNumber(), a.getOffice(), SqlParam::textOrNull(a.getPosition()),
                 SqlParam::textOrNull(a.getHireDate())});
}

void AdminStaffRepository::updateDetails(const AdminStaff& a)
{
    db_.execute("UPDATE admin_staff SET staff_number = ?, office = ?, position = ?, hire_date = ? "
                "WHERE person_id = ?",
                {a.getStaffNumber(), a.getOffice(), SqlParam::textOrNull(a.getPosition()),
                 SqlParam::textOrNull(a.getHireDate()), a.getId()});
}

} // namespace uarms
