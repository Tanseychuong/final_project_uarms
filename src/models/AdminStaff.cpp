#include "models/AdminStaff.h"

#include <ostream>

namespace uarms
{

void AdminStaff::display(std::ostream& out) const
{
    Person::display(out);
    out << "Staff No.   : " << staffNumber_ << '\n'
        << "Office      : " << office_ << '\n'
        << "Position    : " << position_ << '\n';
}

} // namespace uarms
