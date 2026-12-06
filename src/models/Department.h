#pragma once
/**
 * @file Department.h
 * @brief Simple data class for an academic department.
 */
#include <string>

namespace uarms
{

struct Department
{
    unsigned int id = 0;
    std::string code;
    std::string name;
    /// Head of department (a lecturer of this department). 0 = no head appointed.
    /// The head approves the courses lecturers assign to students.
    unsigned int headId = 0;
    std::string headName; ///< read-only, joined in by the repository
};

} // namespace uarms
