#include "data/AppSettings.h"
#include "core/Exceptions.h"
#include "data/DatabaseManager.h"

using namespace System;

namespace UARMS
{
String^ AppSettings::get(String^ key, String^ fallback)
{
    Object^ v = DatabaseManager::getInstance()->scalar(
        "SELECT setting_value FROM app_settings WHERE setting_key = @p0", key);
    return v == nullptr ? fallback : v->ToString();
}

void AppSettings::set(String^ key, String^ value)
{
    DatabaseManager::getInstance()->execute(
        "INSERT INTO app_settings (setting_key, setting_value) VALUES (@p0, @p1) "
        "ON DUPLICATE KEY UPDATE setting_value = VALUES(setting_value)",
        key, value);
}

String^ AppSettings::institutionName()
{
    if (cachedInstitution == nullptr)
    {
        try
        {
            cachedInstitution = get(InstitutionKey, "");
        }
        catch (Exception^)
        {
            return ""; // a report must still print if the setting cannot be read
        }
    }
    return cachedInstitution;
}

void AppSettings::setInstitutionName(String^ name)
{
    name = name == nullptr ? "" : name->Trim();
    if (name->Length == 0)
        throw gcnew ValidationException("Enter the name of your institution.");
    if (name->Length > MaxInstitutionLength)
        throw gcnew ValidationException("The institution name can be at most " + MaxInstitutionLength.ToString() +
                                        " characters.");
    set(InstitutionKey, name);
    cachedInstitution = name;
}
} // namespace UARMS
