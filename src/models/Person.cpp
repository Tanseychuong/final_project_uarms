#include "models/Person.h"

#include "core/Errors.h"

#include <ostream>
#include <utility>

namespace uarms
{

std::string toString(Role role)
{
    switch (role)
    {
    case Role::Student: return "Student";
    case Role::Faculty: return "Faculty";
    case Role::Admin: return "Admin";
    }
    return "Unknown";
}

Person::Person(std::string firstName, std::string lastName, std::string email)
    : firstName_(std::move(firstName)), lastName_(std::move(lastName))
{
    setEmail(email);
}

std::string Person::getFullName() const
{
    return middleName_.empty() ? firstName_ + " " + lastName_
                               : firstName_ + " " + middleName_ + " " + lastName_;
}

void Person::setEmail(const std::string& v)
{
    const auto at = v.find('@');
    if (!v.empty() && (at == std::string::npos || at == 0 || v.find('.', at) == std::string::npos))
        throw ValidationError("Invalid email address: " + v);
    email_ = v;
}

void Person::display(std::ostream& out) const
{
    out << "Name        : " << getFullName() << '\n'
        << "Role        : " << toString(getRole()) << '\n'
        << "Email       : " << email_ << '\n'
        << "Phone       : " << phone_ << '\n'
        << "Gender      : " << gender_ << '\n'
        << "Nationality : " << nationality_ << '\n';
}

void Person::validate() const
{
    if (firstName_.empty())
        throw ValidationError("First name is required.");
    if (lastName_.empty())
        throw ValidationError("Last name is required.");
    if (email_.empty())
        throw ValidationError("Email is required.");
    if (!gender_.empty() && gender_ != "Male" && gender_ != "Female" && gender_ != "Other")
        throw ValidationError("Gender must be Male, Female or Other.");
}

std::ostream& operator<<(std::ostream& out, const Person& p)
{
    p.display(out);
    return out;
}

} // namespace uarms
