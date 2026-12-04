#include "models/Faculty.h"

#include <ostream>

namespace uarms
{

void Faculty::display(std::ostream& out) const
{
    Person::display(out);
    out << "Staff No.   : " << staffNumber_ << '\n'
        << "Rank        : " << academicRank_ << '\n'
        << "Qualified   : " << highestQualification_ << '\n'
        << "Specialism  : " << specialization_ << '\n';
}

} // namespace uarms
