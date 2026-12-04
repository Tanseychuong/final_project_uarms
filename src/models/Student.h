#pragma once
/**
 * @file Student.h
 * @brief A student, built from the fields on the Admission Application form.
 */
#include "models/Person.h"

namespace uarms
{

class Student : public Person
{
  public:
    using Person::Person;

    Role getRole() const override { return Role::Student; }
    void display(std::ostream& out) const override;

    const std::string& getStudentNumber() const { return studentNumber_; }
    void setStudentNumber(const std::string& v) { studentNumber_ = v; }
    unsigned int getProgrammeId() const { return programmeId_; }
    void setProgrammeId(unsigned int v) { programmeId_ = v; }
    int getAdmissionYear() const { return admissionYear_; }
    void setAdmissionYear(int v) { admissionYear_ = v; }
    const std::string& getPreviousSchool() const { return previousSchool_; }
    void setPreviousSchool(const std::string& v) { previousSchool_ = v; }
    const std::string& getGuardianName() const { return guardianName_; }
    void setGuardianName(const std::string& v) { guardianName_ = v; }
    const std::string& getGuardianPhone() const { return guardianPhone_; }
    void setGuardianPhone(const std::string& v) { guardianPhone_ = v; }
    const std::string& getStatus() const { return status_; }
    void setStatus(const std::string& v) { status_ = v; }

  private:
    std::string studentNumber_;
    unsigned int programmeId_ = 0;
    int admissionYear_ = 0;
    std::string previousSchool_;
    std::string guardianName_;
    std::string guardianPhone_;
    std::string status_ = "Active";
};

} // namespace uarms
