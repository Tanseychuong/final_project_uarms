#pragma once
// =============================================================================
// AuditEntry (Figure 5): one row of audit_log - who changed what, from which
// value to which. Written by the app (logins, approvals, payments ...) and by
// the grade triggers.
// =============================================================================

namespace UARMS
{
public ref class AuditEntry
{
  public:
    property long long AuditId;
    property int UserId;              ///< 0 = unknown / system
    property System::String^ Username; ///< joined in for display
    property System::String^ Action;
    property System::String^ TableName;
    property int RecordId;
    property System::String^ OldValue;
    property System::String^ NewValue;
    property System::DateTime LoggedAt;
};
} // namespace UARMS
