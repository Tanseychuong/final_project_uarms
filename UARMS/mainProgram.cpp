#include "frmLogin.h"
#include "frmMain.h"
#include "Student.h"     // Person hierarchy (used by the Students / Faculty forms)
#include "Faculty.h"
#include "AdminStaff.h"

using namespace System;
using namespace System::Windows::Forms;

// Entry point: Login -> Main window -> (Log Out -> Login again) or Exit
[STAThread]
int main(array<String^>^ args) {
	Application::EnableVisualStyles();
	Application::SetCompatibleTextRenderingDefault(false);

	while (true) {
		UARMS::frmLogin frmlogin;
		frmlogin.ShowDialog();
		UARMS::User^ user = frmlogin.user;

		if (user == nullptr || !user->IsAuthenticated)
			break;   // login cancelled

		UARMS::frmMain frmmain(user);
		Application::Run(% frmmain);

		if (!frmmain.LoggedOut)
			break;   // closed the main window = exit the app
	}
	return 0;
}
