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
};

} // namespace uarms
