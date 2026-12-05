#pragma once
/**
 * @file Student.h
 * @brief A student, built from the fields on the Admission Application form.
 *
 * Inherits name, contact and personal details from Person and adds the
 * admission details (programme, year of admission, previous school, guardian).
 */
#include "models/Person.h"

#include <vector>

namespace uarms
{

class Student : public Person
{
  public:
    using Person::Person;

    Role getRole() const override { return Role::Student; }
    void display(std::ostream& out) const override;
    /// Adds the admission-form checks (student number, programme, year, status).
    void validate() const override;

    const std::string& getStudentNumber() const { return studentNumber_; }
    void setStudentNumber(const std::string& v) { studentNumber_ = v; }
    unsigned int getProgrammeId() const { return programmeId_; }
    void setProgrammeId(unsigned int v) { programmeId_ = v; }
    /// Programme code (read-only, filled in by StudentRepository for display).
    const std::string& getProgrammeCode() const { return programmeCode_; }
    void setProgrammeCode(const std::string& v) { programmeCode_ = v; }
    int getAdmissionYear() const { return admissionYear_; }
    void setAdmissionYear(int v) { admissionYear_ = v; }
    int getExpectedGradYear() const { return expectedGradYear_; }
    void setExpectedGradYear(int v) { expectedGradYear_ = v; }
    const std::string& getPreviousSchool() const { return previousSchool_; }
    void setPreviousSchool(const std::string& v) { previousSchool_ = v; }
    const std::string& getGuardianName() const { return guardianName_; }
    void setGuardianName(const std::string& v) { guardianName_ = v; }
    const std::string& getGuardianPhone() const { return guardianPhone_; }
    void setGuardianPhone(const std::string& v) { guardianPhone_ = v; }
    const std::string& getStatus() const { return status_; }
    void setStatus(const std::string& v) { status_ = v; }

    /// Allowed values of the status column.
    static const std::vector<std::string>& statuses();

  private:
    std::string studentNumber_;
    unsigned int programmeId_ = 0;
    std::string programmeCode_;
    int admissionYear_ = 0;
    int expectedGradYear_ = 0; ///< 0 = not set
    std::string previousSchool_;
    std::string guardianName_;
    std::string guardianPhone_;
    std::string status_ = "Active";
};

} // namespace uarms
