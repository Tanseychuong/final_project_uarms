#pragma once
/**
 * @file Errors.h
 * @brief Application-level exceptions (business rules and access control).
 *
 * DatabaseError (db/Database.h) covers MySQL failures. The two classes here
 * cover everything the application itself refuses to do, so the UI can show
 * a clear message instead of a raw SQL error.
 */
#include <stdexcept>
#include <string>

namespace uarms
{

/// A rule of the university was broken (e.g. course is full, registration closed).
class ValidationError : public std::runtime_error
{
  public:
    explicit ValidationError(const std::string& msg) : std::runtime_error(msg) {}
};

/// The logged-in user tried to touch data that is not theirs (e.g. grading another lecturer's class).
class AccessDeniedError : public std::runtime_error
{
  public:
    explicit AccessDeniedError(const std::string& msg) : std::runtime_error(msg) {}
};

} // namespace uarms
