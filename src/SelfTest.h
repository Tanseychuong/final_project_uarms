#pragma once
// =============================================================================
// Developer self-test (not part of the UML; used to check a build quickly).
//
//   uarms.exe --selftest [database]
//       Logs in as each demo role, opens every page of that role's menu off
//       screen and loads its data. Prints PASS / FAIL per page.
//
//   uarms.exe --selftest <scratch database> --workflow
//       Also runs the course request life cycle (Figure 7) and the access
//       rules as the real demo users. It CHANGES data, so it refuses to run
//       on the database named "uarms". Load a scratch copy first.
//
//   uarms.exe --selftest [database] --screenshots <folder>
//       Draws the login window and every page of each role off screen and
//       saves them as PNG files (for checking the look without clicking).
//       Add --theme "<scheme name>" to draw them in another colour scheme.
// =============================================================================

namespace UARMS
{
public ref class SelfTest abstract sealed
{
  public:
    /// Returns 0 when everything passed (used as the process exit code).
    static int run(System::String^ connectionString, array<System::String^>^ args);

  private:
    static int pages();
    static int workflow();
    static void screenshots(System::String^ folder);
};
} // namespace UARMS
