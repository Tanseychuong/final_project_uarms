#include "models/AdminStaff.h"

#include "core/Errors.h"

#include <ostream>

namespace uarms
{

void AdminStaff::display(std::ostream& out) const
{
    Person::display(out);
    out << "Staff No.   : " << staffNumber_ << '\n'
        << "Office      : " << office_ << '\n'
        << "Position    : " << position_ << '\n'
        << "Hired       : " << hireDate_ << '\n';
}

void AdminStaff::validate() const
{
    Person::validate();
    if (staffNumber_.empty())
        throw ValidationError("Staff number is required.");
    if (office_.empty())
        throw ValidationError("Office is required.");
}

} // namespace uarms
