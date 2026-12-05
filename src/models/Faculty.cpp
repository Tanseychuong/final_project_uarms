#include "models/Faculty.h"

#include "core/Errors.h"

#include <algorithm>
#include <ostream>

namespace uarms
{

const std::vector<std::string>& Faculty::ranks()
{
    static const std::vector<std::string> values{"Lecturer", "Senior Lecturer", "Assistant Professor",
                                                 "Associate Professor", "Professor"};
    return values;
}

void Faculty::display(std::ostream& out) const
{
    Person::display(out);
    out << "Staff No.   : " << staffNumber_ << '\n'
        << "Department  : " << (departmentCode_.empty() ? std::to_string(departmentId_) : departmentCode_)
        << '\n'
        << "Rank        : " << academicRank_ << '\n'
        << "Qualified   : " << highestQualification_ << '\n'
        << "Specialism  : " << specialization_ << '\n'
        << "Hired       : " << hireDate_ << '\n';
}

void Faculty::validate() const
{
    Person::validate();
    if (staffNumber_.empty())
        throw ValidationError("Staff number is required.");
    if (departmentId_ == 0)
        throw ValidationError("A lecturer must belong to a department.");
    const auto& all = ranks();
    if (std::find(all.begin(), all.end(), academicRank_) == all.end())
        throw ValidationError("Unknown academic rank: " + academicRank_);
}

} // namespace uarms
