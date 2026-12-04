#include "models/Person.h"

#include <ostream>
#include <stdexcept>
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
    if (!v.empty() && v.find('@') == std::string::npos)
        throw std::invalid_argument("Invalid email address: " + v);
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

std::ostream& operator<<(std::ostream& out, const Person& p)
{
    p.display(out);
    return out;
}

} // namespace uarms
