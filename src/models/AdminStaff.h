#pragma once
/**
 * @file AdminStaff.h
 * @brief Registry / administrative staff who manage records.
 */
#include "models/Person.h"

namespace uarms
{

class AdminStaff : public Person
{
  public:
    using Person::Person;

    Role getRole() const override { return Role::Admin; }
    void display(std::ostream& out) const override;
    /// Adds the staff checks (staff number, office).
    void validate() const override;

    const std::string& getStaffNumber() const { return staffNumber_; }
    void setStaffNumber(const std::string& v) { staffNumber_ = v; }
    const std::string& getOffice() const { return office_; }
    void setOffice(const std::string& v) { office_ = v; }
    const std::string& getPosition() const { return position_; }
    void setPosition(const std::string& v) { position_ = v; }
    const std::string& getHireDate() const { return hireDate_; }
    void setHireDate(const std::string& v) { hireDate_ = v; }

  private:
    std::string staffNumber_;
    std::string office_ = "Registry";
    std::string position_;
    std::string hireDate_;
};

} // namespace uarms
