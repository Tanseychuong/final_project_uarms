#pragma once
/**
 * @file Faculty.h
 * @brief A lecturer, built from the fields on the Academic Staff Application form.
 */
#include "models/Person.h"

namespace uarms
{

class Faculty : public Person
{
  public:
    using Person::Person;

    Role getRole() const override { return Role::Faculty; }
    void display(std::ostream& out) const override;

    const std::string& getStaffNumber() const { return staffNumber_; }
    void setStaffNumber(const std::string& v) { staffNumber_ = v; }
    unsigned int getDepartmentId() const { return departmentId_; }
    void setDepartmentId(unsigned int v) { departmentId_ = v; }
    const std::string& getAcademicRank() const { return academicRank_; }
    void setAcademicRank(const std::string& v) { academicRank_ = v; }
    const std::string& getHighestQualification() const { return highestQualification_; }
    void setHighestQualification(const std::string& v) { highestQualification_ = v; }
    const std::string& getSpecialization() const { return specialization_; }
    void setSpecialization(const std::string& v) { specialization_ = v; }
    const std::string& getHireDate() const { return hireDate_; }
    void setHireDate(const std::string& v) { hireDate_ = v; }

  private:
    std::string staffNumber_;
    unsigned int departmentId_ = 0;
    std::string academicRank_ = "Lecturer";
    std::string highestQualification_;
    std::string specialization_;
    std::string hireDate_;
};

} // namespace uarms
