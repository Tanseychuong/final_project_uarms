#pragma once
/**
 * @file Fee.h
 * @brief Fee data classes: what is billed (FeeItem) and what is paid (FeePayment).
 */
#include <string>
#include <vector>

namespace uarms
{

/// A charge for a semester, either for everyone or for one programme.
struct FeeItem
{
    unsigned int id = 0;
    unsigned int programmeId = 0; ///< 0 = applies to every programme
    unsigned int semesterId = 0;
    std::string description;
    double amount = 0.0;

    // Read-only, for display.
    std::string programmeCode; ///< empty = all programmes
    std::string semesterLabel;
};

/// Money received from (or on behalf of) a student.
struct FeePayment
{
    unsigned int id = 0;
    unsigned int studentId = 0;
    unsigned int semesterId = 0;
    double amount = 0.0;
    std::string method = "Bank"; ///< Cash, Bank, MobileMoney, Card, Scholarship
    std::string reference;
    std::string paidOn;
    unsigned int recordedBy = 0; ///< admin_staff person_id

    // Read-only, for display.
    std::string studentNumber;
    std::string semesterLabel;

    /// Allowed values of the method column.
    static const std::vector<std::string>& methods()
    {
        static const std::vector<std::string> values{"Cash", "Bank", "MobileMoney", "Card", "Scholarship"};
        return values;
    }
};

} // namespace uarms
