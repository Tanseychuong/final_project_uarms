#pragma once
/**
 * @file UserAccount.h
 * @brief A login linked to one person. The password itself is never held here.
 */
#include "models/Person.h"

#include <string>

namespace uarms
{

struct UserAccount
{
    unsigned int id = 0;
    unsigned int personId = 0;
    std::string username;
    Role role = Role::Student;
    bool isActive = true;
    std::string lastLogin;

    std::string fullName; ///< read-only, for display
};

} // namespace uarms
