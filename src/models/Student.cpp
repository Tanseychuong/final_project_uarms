#include "models/Student.h"

#include "core/Errors.h"

#include <algorithm>
#include <ostream>

namespace uarms
{

const std::vector<std::string>& Student::statuses()
{
    static const std::vector<std::string> values{"Active", "Suspended", "Withdrawn", "Graduated"};
    return values;
}

void Student::display(std::ostream& out) const
{
    Person::display(out); // reuse the base-class part, then add our own
    out << "Student No. : " << studentNumber_ << '\n'
        << "Programme   : " << (programmeCode_.empty() ? std::to_string(programmeId_) : programmeCode_) << '\n'
        << "Admitted    : " << admissionYear_ << '\n'
        << "Grad. year  : " << (expectedGradYear_ ? std::to_string(expectedGradYear_) : "") << '\n'
        << "Prev. school: " << previousSchool_ << '\n'
        << "Guardian    : " << guardianName_ << " (" << guardianPhone_ << ")\n"
        << "Status      : " << status_ << '\n';
}

void Student::validate() const
{
    Person::validate();
    if (studentNumber_.empty())
        throw ValidationError("Student number is required.");
    if (programmeId_ == 0)
        throw ValidationError("A student must belong to a programme.");
    if (admissionYear_ < 1990 || admissionYear_ > 2100)
        throw ValidationError("Admission year must be between 1990 and 2100.");
    if (expectedGradYear_ != 0 && expectedGradYear_ < admissionYear_)
        throw ValidationError("Expected graduation year cannot be before the admission year.");
    const auto& all = statuses();
    if (std::find(all.begin(), all.end(), status_) == all.end())
        throw ValidationError("Unknown student status: " + status_);
}

} // namespace uarms
