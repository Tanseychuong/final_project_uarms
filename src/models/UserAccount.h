#pragma once
// =============================================================================
// UserAccount (Figure 4): a login. Belongs to exactly one Person. Passwords
// are never stored: only a random salt and SHA-256(salt + password).
// =============================================================================
#include "core/Enums.h"

namespace UARMS
{
ref class Person;

public ref class UserAccount
{
  public:
    literal int MaxFailedAttempts = 5; ///< the account is deactivated after this many wrong passwords

    property int UserId;
    property System::String^ Username;
    property System::String^ PasswordHash;
    property System::String^ PasswordSalt;
    property Role AccountRole;
    property bool IsActive;
    property int FailedAttempts;
    property System::Nullable<System::DateTime> LastLogin;
    property Person^ Owner; ///< the person this login belongs to (loaded at login)
    property System::String^ OwnerName; ///< display name of the owner, joined in by the repository

    /// Which person row the account points at (exactly one is non-zero).
    property int StudentKey;
    property int FacultyKey;
    property int AdminKey;

    UserAccount() { IsActive = true; }

    /// True if plain hashes to the stored hash with the stored salt.
    bool verifyPassword(System::String^ plain);
    /// Checks the strength rules, then stores a new random salt and hash.
    void setPassword(System::String^ plain);
    /// Counts a wrong password; deactivates the account at MaxFailedAttempts.
    void recordFailedAttempt();
    void deactivate() { IsActive = false; }

    /// SHA-256 of salt + plain as 64 lower-case hex digits (same as MySQL SHA2(CONCAT(salt, plain), 256)).
    static System::String^ hash(System::String^ salt, System::String^ plain);
    static System::String^ makeSalt();
    /// Throws ValidationException unless the password has 6+ characters with a letter and a digit.
    static void checkStrength(System::String^ plain);

    virtual System::String^ ToString() override { return Username; }
};
} // namespace UARMS
