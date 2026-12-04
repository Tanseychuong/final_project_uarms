#include "models/Student.h"

#include <ostream>

namespace uarms
{

void Student::display(std::ostream& out) const
{
    Person::display(out); // reuse the base-class part, then add our own
    out << "Student No. : " << studentNumber_ << '\n'
        << "Programme ID: " << programmeId_ << '\n'
        << "Admitted    : " << admissionYear_ << '\n'
        << "Status      : " << status_ << '\n';
}

} // namespace uarms
