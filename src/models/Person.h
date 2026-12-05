#pragma once
/**
 * @file Person.h
 * @brief Abstract base class for every human user of UARMS.
 *
 * Student, Faculty and AdminStaff inherit from Person (required by the brief).
 * Shared personal details live here; each subclass adds its own fields and
 * overrides the pure virtual functions (polymorphism).
 */
#include <iosfwd>
#include <string>

namespace uarms
{

enum class Role
{
    Student,
    Faculty,
    Admin
};

std::string toString(Role role);

class Person
{
  public:
    Person() = default;
    Person(std::string firstName, std::string lastName, std::string email);
    virtual ~Person() = default;

    // --- Polymorphic interface -------------------------------------------
    virtual Role getRole() const = 0;
    /// Prints a human-readable profile (each subclass adds its own fields).
    virtual void display(std::ostream& out) const;
    /// Checks required fields before saving. Subclasses call the base version first.
    /// @throws ValidationError naming the first missing/invalid field.
    virtual void validate() const;

    // --- Getters / setters (encapsulation) -------------------------------
    unsigned int getId() const { return id_; }
    void setId(unsigned int id) { id_ = id; }

    const std::string& getFirstName() const { return firstName_; }
    void setFirstName(const std::string& v) { firstName_ = v; }
    const std::string& getMiddleName() const { return middleName_; }
    void setMiddleName(const std::string& v) { middleName_ = v; }
    const std::string& getLastName() const { return lastName_; }
    void setLastName(const std::string& v) { lastName_ = v; }
    std::string getFullName() const;

    const std::string& getDateOfBirth() const { return dateOfBirth_; }
    void setDateOfBirth(const std::string& v) { dateOfBirth_ = v; }
    const std::string& getGender() const { return gender_; }
    void setGender(const std::string& v) { gender_ = v; }
    const std::string& getNationality() const { return nationality_; }
    void setNationality(const std::string& v) { nationality_ = v; }
    const std::string& getEmail() const { return email_; }
    void setEmail(const std::string& v);
    const std::string& getPhone() const { return phone_; }
    void setPhone(const std::string& v) { phone_ = v; }
    const std::string& getAddress() const { return address_; }
    void setAddress(const std::string& v) { address_ = v; }

  protected:
    unsigned int id_ = 0; ///< persons.person_id (0 = not yet saved)
    std::string firstName_;
    std::string middleName_;
    std::string lastName_;
    std::string dateOfBirth_; ///< YYYY-MM-DD
    std::string gender_;
    std::string nationality_;
    std::string email_;
    std::string phone_;
    std::string address_;
};

std::ostream& operator<<(std::ostream& out, const Person& p);

} // namespace uarms
