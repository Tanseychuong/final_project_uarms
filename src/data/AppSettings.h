#pragma once
//
// AppSettings: settings of this installation, kept in the app_settings table so
// every computer that uses the same database sees the same values.
// The Registry changes them from the user menu (Institution...).
//

namespace UARMS
{
public ref class AppSettings abstract sealed
{
  public:
    /// The stored value, or fallback when the setting has never been saved.
    static System::String^ get(System::String^ key, System::String^ fallback);
    static void set(System::String^ key, System::String^ value);

    /// The institution printed on reports and transcripts (e.g. "Accra Technical University").
    static System::String^ institutionName();
    static void setInstitutionName(System::String^ name);
    /// Forgets the cached values (after connecting to another database).
    static void clearCache() { cachedInstitution = nullptr; }

    static initonly System::String^ InstitutionKey = "institution_name";
    static const int MaxInstitutionLength = 120;

  private:
    static System::String^ cachedInstitution = nullptr;
};
} // namespace UARMS
