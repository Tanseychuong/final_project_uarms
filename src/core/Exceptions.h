#pragma once
// =============================================================================
// Exception classes (Figure 6, <<exception classes>>).
// Every layer reports problems by throwing one of these; the forms catch
// them and show the message to the user.
// =============================================================================

namespace UARMS
{
/// Bad input or a broken business rule (e.g. "Registration is closed").
public ref class ValidationException : public System::Exception
{
  public:
    ValidationException(System::String^ message) : System::Exception(message) {}
};

/// A MySQL error, re-thrown with a readable message (the original is kept as InnerException).
public ref class DatabaseException : public System::Exception
{
  public:
    DatabaseException(System::String^ message) : System::Exception(message) {}
    DatabaseException(System::String^ message, System::Exception^ inner) : System::Exception(message, inner) {}
};

/// The logged-in user is not allowed to do this (AuthService::can returned false).
public ref class AccessDeniedException : public System::Exception
{
  public:
    AccessDeniedException(System::String^ message) : System::Exception(message) {}
};
} // namespace UARMS
