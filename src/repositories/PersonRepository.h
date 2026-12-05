#pragma once
/**
 * @file PersonRepository.h
 * @brief Shared CRUD logic for every Person subtype (Student, Faculty, AdminStaff).
 *
 * The database stores a person in two tables: the shared `persons` row and a
 * subtype row (`students`, `faculty` or `admin_staff`) with the same id. This
 * template writes both inside one Transaction, so a half-saved person can never
 * exist. It uses the Template Method pattern: create/update/findAll are written
 * once here and call small virtual "hooks" that each subclass fills in.
 */
#include "core/Errors.h"
#include "models/Person.h"
#include "repositories/Repository.h"

#include <string>
#include <type_traits>

namespace uarms
{

template <typename T>
class PersonRepository : public Repository<T>
{
    static_assert(std::is_base_of_v<Person, T>, "PersonRepository<T> needs T to derive from Person");

  public:
    using Repository<T>::Repository;

    /// Validates, then inserts the persons row and the subtype row in one transaction.
    unsigned int create(const T& item) override
    {
        item.validate();
        Transaction tx(this->db_);
        this->db_.execute("INSERT INTO persons (first_name, middle_name, last_name, date_of_birth, gender, "
                          "nationality, email, phone, address, person_type) "
                          "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?)",
                          {item.getFirstName(), SqlParam::textOrNull(item.getMiddleName()), item.getLastName(),
                           SqlParam::textOrNull(item.getDateOfBirth()), SqlParam::textOrNull(item.getGender()),
                           SqlParam::textOrNull(item.getNationality()), item.getEmail(),
                           SqlParam::textOrNull(item.getPhone()), SqlParam::textOrNull(item.getAddress()),
                           personType()});
        const auto id = static_cast<unsigned int>(this->db_.lastInsertId());
        insertDetails(item, id);
        tx.commit();
        return id;
    }

    std::optional<T> findById(unsigned int id) override
    {
        auto rows = this->db_.query(selectSql() + " WHERE p.person_id = ?", {id});
        if (rows.empty())
            return std::nullopt;
        return fromRow(rows.front());
    }

    std::vector<T> findAll() override { return findPage(0, 1000000); }

    /// One page of records, sorted by name. Lists never load 10,000 people at once.
    std::vector<T> findPage(unsigned int offset, unsigned int limit)
    {
        std::vector<T> out;
        for (const auto& row :
             this->db_.query(selectSql() + " ORDER BY p.last_name, p.first_name LIMIT ? OFFSET ?", {limit, offset}))
            out.push_back(fromRow(row));
        return out;
    }

    /// Searches name, email and the subtype's number column (partial match).
    std::vector<T> search(const std::string& text)
    {
        std::vector<T> out;
        const std::string like = "%" + text + "%";
        for (const auto& row : this->db_.query(selectSql() +
                                                   " WHERE CONCAT_WS(' ', p.first_name, p.middle_name, p.last_name) "
                                                   "LIKE ? OR p.email LIKE ? OR " +
                                                   numberColumn() + " LIKE ? ORDER BY p.last_name LIMIT 50",
                                               {like, like, like}))
            out.push_back(fromRow(row));
        return out;
    }

    /// Number of people of this type.
    unsigned int count()
    {
        auto rows = this->db_.query("SELECT COUNT(*) AS n FROM persons WHERE person_type = ?", {personType()});
        return rows.empty() ? 0u : colUInt(rows.front(), "n");
    }

    /// Validates, then updates both rows in one transaction.
    bool update(const T& item) override
    {
        if (item.getId() == 0)
            throw ValidationError("Cannot update a record that has not been saved yet.");
        item.validate();
        Transaction tx(this->db_);
        this->db_.execute("UPDATE persons SET first_name = ?, middle_name = ?, last_name = ?, date_of_birth = ?, "
                          "gender = ?, nationality = ?, email = ?, phone = ?, address = ? WHERE person_id = ?",
                          {item.getFirstName(), SqlParam::textOrNull(item.getMiddleName()), item.getLastName(),
                           SqlParam::textOrNull(item.getDateOfBirth()), SqlParam::textOrNull(item.getGender()),
                           SqlParam::textOrNull(item.getNationality()), item.getEmail(),
                           SqlParam::textOrNull(item.getPhone()), SqlParam::textOrNull(item.getAddress()),
                           item.getId()});
        updateDetails(item);
        tx.commit();
        return true;
    }

    /// Deletes the persons row; the subtype row and login cascade with it.
    /// MySQL refuses (FK RESTRICT) if the person still has enrolments or payments.
    bool remove(unsigned int id) override
    {
        return this->db_.execute("DELETE FROM persons WHERE person_id = ? AND person_type = ?",
                                 {id, personType()}) > 0;
    }

  protected:
    // --- Hooks each subclass implements ------------------------------------------
    /// Value stored in persons.person_type ("Student", "Faculty" or "Admin").
    virtual std::string personType() const = 0;
    /// SELECT ... FROM persons p JOIN <subtype> ... (no WHERE / ORDER BY).
    virtual std::string selectSql() const = 0;
    /// Qualified column holding the person's number, e.g. "s.student_number".
    virtual std::string numberColumn() const = 0;
    virtual T fromRow(const Row& row) const = 0;
    virtual void insertDetails(const T& item, unsigned int personId) = 0;
    virtual void updateDetails(const T& item) = 0;

    /// Columns of the persons table, prefixed with "p." - use inside selectSql().
    static std::string personColumns()
    {
        return "p.person_id, p.first_name, p.middle_name, p.last_name, p.date_of_birth, p.gender, "
               "p.nationality, p.email, p.phone, p.address";
    }

    /// Copies the shared persons columns into any Person subtype.
    static void readPersonFields(Person& p, const Row& row)
    {
        p.setId(colUInt(row, "person_id"));
        p.setFirstName(colText(row, "first_name"));
        p.setMiddleName(colText(row, "middle_name"));
        p.setLastName(colText(row, "last_name"));
        p.setDateOfBirth(colText(row, "date_of_birth"));
        p.setGender(colText(row, "gender"));
        p.setNationality(colText(row, "nationality"));
        p.setEmail(colText(row, "email"));
        p.setPhone(colText(row, "phone"));
        p.setAddress(colText(row, "address"));
    }
};

} // namespace uarms
