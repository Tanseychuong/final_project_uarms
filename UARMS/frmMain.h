#pragma once

#include "User.h"
#include "frmDepartment.h"
#include "frmProgrammes.h"
#include "frmCourses.h"
#include "frmTranscript.h"
#include "frmGraduatingList.h"
#include "frmMyCourses.h"
#include "frmFees.h"
#include "frmApprovals.h"
#include "frmRegistration.h"
#include "CourseRules.h"
#include "Dashboard.h"
#include "frmLogin.h"
#include "frmStudents.h"
#include "frmFaculty.h"
#include "frmFeePayments.h"
#include "frmSemesters.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Main MDI window. Nobody gets in without signing in: if no logged-in user is passed in,
	/// the login form is shown first (and the window closes if the login is cancelled).
	/// The window shows a dashboard for the type of user (see Dashboard.h).
	/// Menus are shown according to the logged-in user's role:
	///   Student -> Student menu, Faculty -> Faculty menu (+ approvals for heads of department),
	///   Admin   -> everything: the Student menu works on any student (register a student,
	///              transcripts, fees - the admin never registers themself), the Faculty menu
	///              covers every class and every approval, plus Administration, Setup and Reports.
	/// </summary>
	public ref class frmMain : public System::Windows::Forms::Form
	{
		User^ user;              // the authenticated user passed in from mainProgram.cpp
		bool loggingOut = false;
		bool notSignedIn = false; // login was cancelled: close without asking
		Panel^ pnlDashboard;
		Dashboard^ dashboard;

	public:
		/// true if the window was closed with File > Log Out (mainProgram then shows the login again)
		property bool LoggedOut { bool get() { return loggingOut; } }

		/// Opens the login form first, then the main window for whoever signs in.
		frmMain()
		{
			InitializeComponent();
			Setup(nullptr);
		}

		frmMain(User^ user)
		{
			InitializeComponent();
			Setup(user);
		}

	private:
		void Setup(User^ user)
		{
			if (user == nullptr || !user->IsAuthenticated) {
				frmLogin login;
				login.ShowDialog();
				user = login.user;
			}
			this->user = user;
			if (user == nullptr || !user->IsAuthenticated) {
				notSignedIn = true;   // nothing may be shown without a login
				this->Load += gcnew EventHandler(this, &frmMain::closeOnLoad);
				return;
			}

			tsslUser->Text = "Logged in as: " + user->FullName + " (" + user->Username + ")   |   Role: " + user->Role.ToString();

			// Role-based access: students and lecturers see their own menu; the admin sees all of them
			studentToolStripMenuItem->Visible = user->IsStudent || user->IsAdmin;
			facultyToolStripMenuItem->Visible = user->IsFaculty || user->IsAdmin;
			administrationToolStripMenuItem->Visible = user->IsAdmin;
			systemSetupToolStripMenuItem->Visible = user->IsAdmin;
			reportsToolStripMenuItem->Visible = user->IsAdmin;

			// Course approvals: lecturers assign, heads of department / the admin approve
			ToolStripMenuItem^ approvals = gcnew ToolStripMenuItem(L"Course Approvals", nullptr,
				gcnew EventHandler(this, &frmMain::approvalsToolStripMenuItem_Click));
			facultyToolStripMenuItem->DropDownItems->Add(approvals);

			if (user->IsAdmin) {
				// the admin acts on behalf of students and lecturers, never as one
				studentToolStripMenuItem->Text = L"Students";
				registerCoursesToolStripMenuItem->Text = L"Register a Student for Courses";
				myTranscriptToolStripMenuItem->Text = L"Student Transcripts";
				myFeesToolStripMenuItem->Text = L"Student Fees";
				facultyToolStripMenuItem->Text = L"Teaching";
				myCoursesToolStripMenuItem->Text = L"All Courses && Class Lists";
				approvals->Text = L"Course Approvals (approve / assign)";
			}
			else if (user->IsFaculty && CourseRules::HeadedDepartments(user)->Length > 0) {
				approvals->Text = L"Course Approvals (head of department)";
			}

			BuildDashboard(approvals);
		}

		/// The home screen: figures, quick actions and a list for the logged-in type of user.
		void BuildDashboard(ToolStripMenuItem^ approvals)
		{
			pnlDashboard = gcnew Panel();
			pnlDashboard->Dock = DockStyle::Fill;
			this->Controls->Add(pnlDashboard);
			pnlDashboard->BringToFront();   // fill the space between the menu and the status bar

			try {
				dashboard = gcnew Dashboard(pnlDashboard, user);
			}
			catch (Exception^ ex) {
				MessageBox::Show(Db::FriendlyError(ex), "Dashboard", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			if (user->IsAdmin) {
				dashboard->AddAction(L"Register a student", registerCoursesToolStripMenuItem);
				dashboard->AddAction(L"Course approvals", approvals);
				dashboard->AddAction(L"Student transcripts", transcriptToolStripMenuItem);
				dashboard->AddAction(L"Student fees", myFeesToolStripMenuItem);
				dashboard->AddAction(L"Courses", coursesToolStripMenuItem);
				dashboard->AddAction(L"Graduating list", graduatingListToolStripMenuItem);
			}
			else if (user->IsFaculty) {
				dashboard->AddAction(L"My courses and class lists", myCoursesToolStripMenuItem);
				dashboard->AddAction(L"Enter grades", enterGradesToolStripMenuItem);
				dashboard->AddAction(L"Course approvals", approvals);
			}
			else {
				dashboard->AddAction(L"Register courses", registerCoursesToolStripMenuItem);
				dashboard->AddAction(L"My transcript", myTranscriptToolStripMenuItem);
				dashboard->AddAction(L"My fees", myFeesToolStripMenuItem);
			}
			// refresh the figures whenever the window comes back (e.g. after a form was closed)
			this->Activated += gcnew EventHandler(this, &frmMain::refreshDashboard);
		}

		void refreshDashboard(Object^, EventArgs^) {
			if (dashboard != nullptr) dashboard->Refresh();
		}

		void closeOnLoad(Object^, EventArgs^) { this->Close(); }

	public:

	protected:
		~frmMain()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::MenuStrip^ menuStrip1;
	private: System::Windows::Forms::ToolStripMenuItem^ fileToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ logOutToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ exitToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ studentToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ registerCoursesToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ myTranscriptToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ myFeesToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ facultyToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ myCoursesToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ enterGradesToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ administrationToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ studentsToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ facultyMembersToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ adminStaffToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ feePaymentsToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ systemSetupToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ departmentsToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ programmesToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ coursesToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ semestersToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ reportsToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ transcriptToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ graduatingListToolStripMenuItem;
	private: System::Windows::Forms::StatusStrip^ statusStrip1;
	private: System::Windows::Forms::ToolStripStatusLabel^ tsslUser;

	private:
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->menuStrip1 = (gcnew System::Windows::Forms::MenuStrip());
			this->fileToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->logOutToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->exitToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->studentToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->registerCoursesToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->myTranscriptToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->myFeesToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->facultyToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->myCoursesToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->enterGradesToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->administrationToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->studentsToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->facultyMembersToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->adminStaffToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->feePaymentsToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->systemSetupToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->departmentsToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->programmesToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->coursesToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->semestersToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->reportsToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->transcriptToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->graduatingListToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->statusStrip1 = (gcnew System::Windows::Forms::StatusStrip());
			this->tsslUser = (gcnew System::Windows::Forms::ToolStripStatusLabel());
			this->menuStrip1->SuspendLayout();
			this->statusStrip1->SuspendLayout();
			this->SuspendLayout();
			//
			// menuStrip1
			//
			this->menuStrip1->ImageScalingSize = System::Drawing::Size(20, 20);
			this->menuStrip1->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(6) {
				this->fileToolStripMenuItem,
					this->studentToolStripMenuItem, this->facultyToolStripMenuItem, this->administrationToolStripMenuItem,
					this->systemSetupToolStripMenuItem, this->reportsToolStripMenuItem
			});
			this->menuStrip1->Location = System::Drawing::Point(0, 0);
			this->menuStrip1->Name = L"menuStrip1";
			this->menuStrip1->Size = System::Drawing::Size(1100, 28);
			this->menuStrip1->TabIndex = 0;
			this->menuStrip1->Text = L"menuStrip1";
			//
			// fileToolStripMenuItem
			//
			this->fileToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(2) {
				this->logOutToolStripMenuItem,
					this->exitToolStripMenuItem
			});
			this->fileToolStripMenuItem->Name = L"fileToolStripMenuItem";
			this->fileToolStripMenuItem->Size = System::Drawing::Size(46, 24);
			this->fileToolStripMenuItem->Text = L"File";
			//
			// logOutToolStripMenuItem
			//
			this->logOutToolStripMenuItem->Name = L"logOutToolStripMenuItem";
			this->logOutToolStripMenuItem->Size = System::Drawing::Size(224, 26);
			this->logOutToolStripMenuItem->Text = L"Log Out";
			this->logOutToolStripMenuItem->Click += gcnew System::EventHandler(this, &frmMain::logOutToolStripMenuItem_Click);
			//
			// exitToolStripMenuItem
			//
			this->exitToolStripMenuItem->Name = L"exitToolStripMenuItem";
			this->exitToolStripMenuItem->Size = System::Drawing::Size(224, 26);
			this->exitToolStripMenuItem->Text = L"Exit";
			this->exitToolStripMenuItem->Click += gcnew System::EventHandler(this, &frmMain::exitToolStripMenuItem_Click);
			//
			// studentToolStripMenuItem
			//
			this->studentToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(3) {
				this->registerCoursesToolStripMenuItem,
					this->myTranscriptToolStripMenuItem, this->myFeesToolStripMenuItem
			});
			this->studentToolStripMenuItem->Name = L"studentToolStripMenuItem";
			this->studentToolStripMenuItem->Size = System::Drawing::Size(74, 24);
			this->studentToolStripMenuItem->Text = L"Student";
			//
			// registerCoursesToolStripMenuItem
			//
			this->registerCoursesToolStripMenuItem->Name = L"registerCoursesToolStripMenuItem";
			this->registerCoursesToolStripMenuItem->Size = System::Drawing::Size(224, 26);
			this->registerCoursesToolStripMenuItem->Text = L"Register Courses";
			this->registerCoursesToolStripMenuItem->Click += gcnew System::EventHandler(this, &frmMain::registerCoursesToolStripMenuItem_Click);
			//
			// myTranscriptToolStripMenuItem
			//
			this->myTranscriptToolStripMenuItem->Name = L"myTranscriptToolStripMenuItem";
			this->myTranscriptToolStripMenuItem->Size = System::Drawing::Size(224, 26);
			this->myTranscriptToolStripMenuItem->Text = L"My Transcript";
			this->myTranscriptToolStripMenuItem->Click += gcnew System::EventHandler(this, &frmMain::transcriptToolStripMenuItem_Click);
			//
			// myFeesToolStripMenuItem
			//
			this->myFeesToolStripMenuItem->Name = L"myFeesToolStripMenuItem";
			this->myFeesToolStripMenuItem->Size = System::Drawing::Size(224, 26);
			this->myFeesToolStripMenuItem->Text = L"My Fees";
			this->myFeesToolStripMenuItem->Click += gcnew System::EventHandler(this, &frmMain::myFeesToolStripMenuItem_Click);
			//
			// facultyToolStripMenuItem
			//
			this->facultyToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(2) {
				this->myCoursesToolStripMenuItem,
					this->enterGradesToolStripMenuItem
			});
			this->facultyToolStripMenuItem->Name = L"facultyToolStripMenuItem";
			this->facultyToolStripMenuItem->Size = System::Drawing::Size(68, 24);
			this->facultyToolStripMenuItem->Text = L"Faculty";
			//
			// myCoursesToolStripMenuItem
			//
			this->myCoursesToolStripMenuItem->Name = L"myCoursesToolStripMenuItem";
			this->myCoursesToolStripMenuItem->Size = System::Drawing::Size(260, 26);
			this->myCoursesToolStripMenuItem->Text = L"My Courses && Class Lists";
			this->myCoursesToolStripMenuItem->Click += gcnew System::EventHandler(this, &frmMain::myCoursesToolStripMenuItem_Click);
			//
			// enterGradesToolStripMenuItem
			//
			this->enterGradesToolStripMenuItem->Name = L"enterGradesToolStripMenuItem";
			this->enterGradesToolStripMenuItem->Size = System::Drawing::Size(260, 26);
			this->enterGradesToolStripMenuItem->Text = L"Enter Grades";
			this->enterGradesToolStripMenuItem->Click += gcnew System::EventHandler(this, &frmMain::myCoursesToolStripMenuItem_Click);
			//
			// administrationToolStripMenuItem
			//
			this->administrationToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(4) {
				this->studentsToolStripMenuItem,
					this->facultyMembersToolStripMenuItem, this->adminStaffToolStripMenuItem, this->feePaymentsToolStripMenuItem
			});
			this->administrationToolStripMenuItem->Name = L"administrationToolStripMenuItem";
			this->administrationToolStripMenuItem->Size = System::Drawing::Size(121, 24);
			this->administrationToolStripMenuItem->Text = L"Administration";
			//
			// studentsToolStripMenuItem
			//
			this->studentsToolStripMenuItem->Name = L"studentsToolStripMenuItem";
			this->studentsToolStripMenuItem->Size = System::Drawing::Size(260, 26);
			this->studentsToolStripMenuItem->Text = L"Register Students";
			this->studentsToolStripMenuItem->Click += gcnew System::EventHandler(this, &frmMain::studentsToolStripMenuItem_Click);
			//
			// facultyMembersToolStripMenuItem
			//
			this->facultyMembersToolStripMenuItem->Name = L"facultyMembersToolStripMenuItem";
			this->facultyMembersToolStripMenuItem->Size = System::Drawing::Size(260, 26);
			this->facultyMembersToolStripMenuItem->Text = L"Register Faculty";
			this->facultyMembersToolStripMenuItem->Click += gcnew System::EventHandler(this, &frmMain::facultyMembersToolStripMenuItem_Click);
			//
			// adminStaffToolStripMenuItem
			//
			this->adminStaffToolStripMenuItem->Name = L"adminStaffToolStripMenuItem";
			this->adminStaffToolStripMenuItem->Size = System::Drawing::Size(260, 26);
			this->adminStaffToolStripMenuItem->Text = L"Admin Staff && Users";
			this->adminStaffToolStripMenuItem->Click += gcnew System::EventHandler(this, &frmMain::notAvailable_Click);
			//
			// feePaymentsToolStripMenuItem
			//
			this->feePaymentsToolStripMenuItem->Name = L"feePaymentsToolStripMenuItem";
			this->feePaymentsToolStripMenuItem->Size = System::Drawing::Size(260, 26);
			this->feePaymentsToolStripMenuItem->Text = L"Fee Payments";
			this->feePaymentsToolStripMenuItem->Click += gcnew System::EventHandler(this, &frmMain::feePaymentsToolStripMenuItem_Click);
			//
			// systemSetupToolStripMenuItem
			//
			this->systemSetupToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(4) {
				this->departmentsToolStripMenuItem,
					this->programmesToolStripMenuItem, this->coursesToolStripMenuItem, this->semestersToolStripMenuItem
			});
			this->systemSetupToolStripMenuItem->Name = L"systemSetupToolStripMenuItem";
			this->systemSetupToolStripMenuItem->Size = System::Drawing::Size(112, 24);
			this->systemSetupToolStripMenuItem->Text = L"System Setup";
			//
			// departmentsToolStripMenuItem
			//
			this->departmentsToolStripMenuItem->Name = L"departmentsToolStripMenuItem";
			this->departmentsToolStripMenuItem->Size = System::Drawing::Size(260, 26);
			this->departmentsToolStripMenuItem->Text = L"Departments";
			this->departmentsToolStripMenuItem->Click += gcnew System::EventHandler(this, &frmMain::departmentsToolStripMenuItem_Click);
			//
			// programmesToolStripMenuItem
			//
			this->programmesToolStripMenuItem->Name = L"programmesToolStripMenuItem";
			this->programmesToolStripMenuItem->Size = System::Drawing::Size(260, 26);
			this->programmesToolStripMenuItem->Text = L"Programmes";
			this->programmesToolStripMenuItem->Click += gcnew System::EventHandler(this, &frmMain::programmesToolStripMenuItem_Click);
			//
			// coursesToolStripMenuItem
			//
			this->coursesToolStripMenuItem->Name = L"coursesToolStripMenuItem";
			this->coursesToolStripMenuItem->Size = System::Drawing::Size(260, 26);
			this->coursesToolStripMenuItem->Text = L"Courses";
			this->coursesToolStripMenuItem->Click += gcnew System::EventHandler(this, &frmMain::coursesToolStripMenuItem_Click);
			//
			// semestersToolStripMenuItem
			//
			this->semestersToolStripMenuItem->Name = L"semestersToolStripMenuItem";
			this->semestersToolStripMenuItem->Size = System::Drawing::Size(260, 26);
			this->semestersToolStripMenuItem->Text = L"Semesters && Course Offerings";
			this->semestersToolStripMenuItem->Click += gcnew System::EventHandler(this, &frmMain::semestersToolStripMenuItem_Click);
			//
			// reportsToolStripMenuItem
			//
			this->reportsToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(2) {
				this->transcriptToolStripMenuItem,
					this->graduatingListToolStripMenuItem
			});
			this->reportsToolStripMenuItem->Name = L"reportsToolStripMenuItem";
			this->reportsToolStripMenuItem->Size = System::Drawing::Size(74, 24);
			this->reportsToolStripMenuItem->Text = L"Reports";
			//
			// transcriptToolStripMenuItem
			//
			this->transcriptToolStripMenuItem->Name = L"transcriptToolStripMenuItem";
			this->transcriptToolStripMenuItem->Size = System::Drawing::Size(224, 26);
			this->transcriptToolStripMenuItem->Text = L"Student Transcript";
			this->transcriptToolStripMenuItem->Click += gcnew System::EventHandler(this, &frmMain::transcriptToolStripMenuItem_Click);
			//
			// graduatingListToolStripMenuItem
			//
			this->graduatingListToolStripMenuItem->Name = L"graduatingListToolStripMenuItem";
			this->graduatingListToolStripMenuItem->Size = System::Drawing::Size(224, 26);
			this->graduatingListToolStripMenuItem->Text = L"Graduating List";
			this->graduatingListToolStripMenuItem->Click += gcnew System::EventHandler(this, &frmMain::graduatingListToolStripMenuItem_Click);
			//
			// statusStrip1
			//
			this->statusStrip1->ImageScalingSize = System::Drawing::Size(20, 20);
			this->statusStrip1->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(1) { this->tsslUser });
			this->statusStrip1->Location = System::Drawing::Point(0, 674);
			this->statusStrip1->Name = L"statusStrip1";
			this->statusStrip1->Size = System::Drawing::Size(1100, 26);
			this->statusStrip1->TabIndex = 1;
			this->statusStrip1->Text = L"statusStrip1";
			//
			// tsslUser
			//
			this->tsslUser->Name = L"tsslUser";
			this->tsslUser->Size = System::Drawing::Size(97, 20);
			this->tsslUser->Text = L"Logged in as:";
			//
			// frmMain
			//
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1100, 700);
			this->Controls->Add(this->statusStrip1);
			this->Controls->Add(this->menuStrip1);
			this->IsMdiContainer = true;
			this->MainMenuStrip = this->menuStrip1;
			this->Name = L"frmMain";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"UARMS - University Academic Record Management System";
			this->WindowState = System::Windows::Forms::FormWindowState::Maximized;
			this->FormClosing += gcnew System::Windows::Forms::FormClosingEventHandler(this, &frmMain::frmMain_FormClosing);
			this->menuStrip1->ResumeLayout(false);
			this->menuStrip1->PerformLayout();
			this->statusStrip1->ResumeLayout(false);
			this->statusStrip1->PerformLayout();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

	// Confirm before closing the application (not asked when logging out)
	private: System::Void frmMain_FormClosing(System::Object^ sender, System::Windows::Forms::FormClosingEventArgs^ e) {
		if (loggingOut || notSignedIn) return;
		if (MessageBox::Show("Do you want to exit?", "Confirm Exit", MessageBoxButtons::YesNo,
			MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) {
			e->Cancel = true;
		}
	}

	private: System::Void logOutToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		loggingOut = true;
		Db::Audit(user->UserId, "LOGOUT", "user_accounts", user->UserId.ToString(), nullptr);
		this->Close();
	}

	private: System::Void exitToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}

	// ---- Administration (Admin) ------------------------------------------------
	private: System::Void studentsToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		frmStudents frm(user);
		frm.ShowDialog(this);
	}

	private: System::Void facultyMembersToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		frmFaculty frm(user);
		frm.ShowDialog(this);
	}

	private: System::Void feePaymentsToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		frmFeePayments frm(user);
		frm.ShowDialog(this);
	}

	// ---- System Setup (Admin) ------------------------------------------------
	private: System::Void departmentsToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		frmDepartment frm(user);
		frm.ShowDialog(this);
	}

	private: System::Void programmesToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		frmProgrammes frm(user);
		frm.ShowDialog(this);
	}

	private: System::Void coursesToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		frmCourses frm(user);
		frm.ShowDialog(this);
	}

	private: System::Void semestersToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		frmSemesters frm(user);
		frm.ShowDialog(this);
	}

	// ---- Reports ------------------------------------------------------------------
	// Admin: any student. Student: frmTranscript locks itself to the logged-in student.
	private: System::Void transcriptToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		frmTranscript frm(user);
		frm.ShowDialog(this);
	}

	private: System::Void graduatingListToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		frmGraduatingList frm;
		frm.ShowDialog(this);
	}

	// ---- Faculty / Student ------------------------------------------------------
	private: System::Void myCoursesToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		frmMyCourses frm(user);
		frm.ShowDialog(this);
	}

	// Student: register myself. Admin: register any student (frmRegistration checks the role).
	private: System::Void registerCoursesToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		frmRegistration frm(user);
		frm.ShowDialog(this);
	}

	private: System::Void approvalsToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		frmApprovals frm(user);
		frm.ShowDialog(this);
	}

	private: System::Void myFeesToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		frmFees frm(user);
		frm.ShowDialog(this);
	}

	// Menu items whose forms have not been built yet (see docs/PLAN.md)
	private: System::Void notAvailable_Click(System::Object^ sender, System::EventArgs^ e) {
		ToolStripItem^ item = safe_cast<ToolStripItem^>(sender);
		MessageBox::Show(item->Text->Replace("&&", "&") + " is not available yet.", "UARMS",
			MessageBoxButtons::OK, MessageBoxIcon::Information);
	}
	};
}
