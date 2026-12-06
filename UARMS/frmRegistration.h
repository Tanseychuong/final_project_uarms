#pragma once
#include "User.h"
#include "Db.h"
#include "CourseRules.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySql::Data::MySqlClient;

	/// <summary>
	/// Course registration.
	///   Student: registers themself for courses the head of department approved, while
	///            the semester's registration is open, and can drop them again.
	///   Admin:   picks any student and registers / drops for them (also after registration
	///            has closed). The admin cannot register themself - they are not a student.
	/// Lecturers do not use this form: they assign courses in Course Approvals instead.
	/// </summary>
	public ref class frmRegistration : public System::Windows::Forms::Form
	{
		User^ user;
		bool loading = false;

	public:
		frmRegistration(User^ user)
		{
			InitializeComponent();
			this->user = user;
			cboStudent->Enabled = user->IsAdmin;
			chkLate->Visible = user->IsAdmin;
			if (user->IsAdmin) {
				this->Text = L"Register a Student for Courses";
				btnRegister->Text = L"Register student";
			}
			LoadLists();
		}

	protected:
		~frmRegistration()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ lblStudent;
	private: System::Windows::Forms::ComboBox^ cboStudent;
	private: System::Windows::Forms::Label^ lblSemester;
	private: System::Windows::Forms::ComboBox^ cboSemester;
	private: System::Windows::Forms::Label^ lblStatus;
	private: System::Windows::Forms::Label^ lblAvailable;
	private: System::Windows::Forms::DataGridView^ dgvAvailable;
	private: System::Windows::Forms::CheckBox^ chkLate;
	private: System::Windows::Forms::Button^ btnRegister;
	private: System::Windows::Forms::Label^ lblRegistered;
	private: System::Windows::Forms::DataGridView^ dgvRegistered;
	private: System::Windows::Forms::Label^ lblCredits;
	private: System::Windows::Forms::Button^ btnDrop;
	private: System::Windows::Forms::Button^ btnClose;

	private:
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->lblStudent = (gcnew System::Windows::Forms::Label());
			this->cboStudent = (gcnew System::Windows::Forms::ComboBox());
			this->lblSemester = (gcnew System::Windows::Forms::Label());
			this->cboSemester = (gcnew System::Windows::Forms::ComboBox());
			this->lblStatus = (gcnew System::Windows::Forms::Label());
			this->lblAvailable = (gcnew System::Windows::Forms::Label());
			this->dgvAvailable = (gcnew System::Windows::Forms::DataGridView());
			this->chkLate = (gcnew System::Windows::Forms::CheckBox());
			this->btnRegister = (gcnew System::Windows::Forms::Button());
			this->lblRegistered = (gcnew System::Windows::Forms::Label());
			this->dgvRegistered = (gcnew System::Windows::Forms::DataGridView());
			this->lblCredits = (gcnew System::Windows::Forms::Label());
			this->btnDrop = (gcnew System::Windows::Forms::Button());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvAvailable))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvRegistered))->BeginInit();
			this->SuspendLayout();
			//
			// lblStudent
			//
			this->lblStudent->AutoSize = true;
			this->lblStudent->Location = System::Drawing::Point(30, 24);
			this->lblStudent->Name = L"lblStudent";
			this->lblStudent->Size = System::Drawing::Size(66, 23);
			this->lblStudent->TabIndex = 0;
			this->lblStudent->Text = L"Student:";
			//
			// cboStudent
			//
			this->cboStudent->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboStudent->Location = System::Drawing::Point(115, 20);
			this->cboStudent->Name = L"cboStudent";
			this->cboStudent->Size = System::Drawing::Size(400, 31);
			this->cboStudent->TabIndex = 1;
			this->cboStudent->SelectedIndexChanged += gcnew System::EventHandler(this, &frmRegistration::selection_Changed);
			//
			// lblSemester
			//
			this->lblSemester->AutoSize = true;
			this->lblSemester->Location = System::Drawing::Point(540, 24);
			this->lblSemester->Name = L"lblSemester";
			this->lblSemester->Size = System::Drawing::Size(78, 23);
			this->lblSemester->TabIndex = 2;
			this->lblSemester->Text = L"Semester:";
			//
			// cboSemester
			//
			this->cboSemester->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboSemester->Location = System::Drawing::Point(625, 20);
			this->cboSemester->Name = L"cboSemester";
			this->cboSemester->Size = System::Drawing::Size(345, 31);
			this->cboSemester->TabIndex = 3;
			this->cboSemester->SelectedIndexChanged += gcnew System::EventHandler(this, &frmRegistration::selection_Changed);
			//
			// lblStatus
			//
			this->lblStatus->AutoSize = true;
			this->lblStatus->ForeColor = System::Drawing::Color::DimGray;
			this->lblStatus->Location = System::Drawing::Point(30, 62);
			this->lblStatus->Name = L"lblStatus";
			this->lblStatus->Size = System::Drawing::Size(0, 23);
			this->lblStatus->TabIndex = 4;
			//
			// lblAvailable
			//
			this->lblAvailable->AutoSize = true;
			this->lblAvailable->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->lblAvailable->Location = System::Drawing::Point(30, 96);
			this->lblAvailable->Name = L"lblAvailable";
			this->lblAvailable->Size = System::Drawing::Size(381, 23);
			this->lblAvailable->TabIndex = 5;
			this->lblAvailable->Text = L"Approved courses (not registered yet)";
			//
			// dgvAvailable
			//
			this->dgvAvailable->AllowUserToAddRows = false;
			this->dgvAvailable->AllowUserToDeleteRows = false;
			this->dgvAvailable->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvAvailable->BackgroundColor = System::Drawing::Color::White;
			this->dgvAvailable->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvAvailable->Location = System::Drawing::Point(30, 126);
			this->dgvAvailable->MultiSelect = false;
			this->dgvAvailable->Name = L"dgvAvailable";
			this->dgvAvailable->ReadOnly = true;
			this->dgvAvailable->RowHeadersVisible = false;
			this->dgvAvailable->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvAvailable->Size = System::Drawing::Size(940, 170);
			this->dgvAvailable->TabIndex = 6;
			//
			// chkLate
			//
			this->chkLate->AutoSize = true;
			this->chkLate->Location = System::Drawing::Point(30, 310);
			this->chkLate->Name = L"chkLate";
			this->chkLate->Size = System::Drawing::Size(410, 27);
			this->chkLate->TabIndex = 7;
			this->chkLate->Text = L"Late registration (allowed after registration has closed)";
			this->chkLate->UseVisualStyleBackColor = true;
			//
			// btnRegister
			//
			this->btnRegister->BackColor = System::Drawing::Color::Maroon;
			this->btnRegister->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnRegister->ForeColor = System::Drawing::Color::White;
			this->btnRegister->Location = System::Drawing::Point(790, 305);
			this->btnRegister->Name = L"btnRegister";
			this->btnRegister->Size = System::Drawing::Size(180, 36);
			this->btnRegister->TabIndex = 8;
			this->btnRegister->Text = L"Register";
			this->btnRegister->UseVisualStyleBackColor = false;
			this->btnRegister->Click += gcnew System::EventHandler(this, &frmRegistration::btnRegister_Click);
			//
			// lblRegistered
			//
			this->lblRegistered->AutoSize = true;
			this->lblRegistered->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->lblRegistered->Location = System::Drawing::Point(30, 356);
			this->lblRegistered->Name = L"lblRegistered";
			this->lblRegistered->Size = System::Drawing::Size(159, 23);
			this->lblRegistered->TabIndex = 9;
			this->lblRegistered->Text = L"Registered courses";
			//
			// dgvRegistered
			//
			this->dgvRegistered->AllowUserToAddRows = false;
			this->dgvRegistered->AllowUserToDeleteRows = false;
			this->dgvRegistered->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvRegistered->BackgroundColor = System::Drawing::Color::White;
			this->dgvRegistered->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvRegistered->Location = System::Drawing::Point(30, 386);
			this->dgvRegistered->MultiSelect = false;
			this->dgvRegistered->Name = L"dgvRegistered";
			this->dgvRegistered->ReadOnly = true;
			this->dgvRegistered->RowHeadersVisible = false;
			this->dgvRegistered->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvRegistered->Size = System::Drawing::Size(940, 160);
			this->dgvRegistered->TabIndex = 10;
			//
			// lblCredits
			//
			this->lblCredits->AutoSize = true;
			this->lblCredits->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->lblCredits->ForeColor = System::Drawing::Color::Maroon;
			this->lblCredits->Location = System::Drawing::Point(30, 566);
			this->lblCredits->Name = L"lblCredits";
			this->lblCredits->Size = System::Drawing::Size(0, 23);
			this->lblCredits->TabIndex = 11;
			//
			// btnDrop
			//
			this->btnDrop->BackColor = System::Drawing::Color::White;
			this->btnDrop->Location = System::Drawing::Point(670, 560);
			this->btnDrop->Name = L"btnDrop";
			this->btnDrop->Size = System::Drawing::Size(170, 36);
			this->btnDrop->TabIndex = 12;
			this->btnDrop->Text = L"Drop selected";
			this->btnDrop->UseVisualStyleBackColor = false;
			this->btnDrop->Click += gcnew System::EventHandler(this, &frmRegistration::btnDrop_Click);
			//
			// btnClose
			//
			this->btnClose->BackColor = System::Drawing::Color::White;
			this->btnClose->Location = System::Drawing::Point(860, 560);
			this->btnClose->Name = L"btnClose";
			this->btnClose->Size = System::Drawing::Size(110, 36);
			this->btnClose->TabIndex = 13;
			this->btnClose->Text = L"Close";
			this->btnClose->UseVisualStyleBackColor = false;
			this->btnClose->Click += gcnew System::EventHandler(this, &frmRegistration::btnClose_Click);
			//
			// frmRegistration
			//
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 23);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::WhiteSmoke;
			this->ClientSize = System::Drawing::Size(1000, 615);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->btnDrop);
			this->Controls->Add(this->lblCredits);
			this->Controls->Add(this->dgvRegistered);
			this->Controls->Add(this->lblRegistered);
			this->Controls->Add(this->btnRegister);
			this->Controls->Add(this->chkLate);
			this->Controls->Add(this->dgvAvailable);
			this->Controls->Add(this->lblAvailable);
			this->Controls->Add(this->lblStatus);
			this->Controls->Add(this->cboSemester);
			this->Controls->Add(this->lblSemester);
			this->Controls->Add(this->cboStudent);
			this->Controls->Add(this->lblStudent);
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmRegistration";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Register Courses";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvAvailable))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvRegistered))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

	// ---- Loading ------------------------------------------------------------------------
	void LoadLists() {
		try {
			loading = true;
			// A student only ever sees themself; the admin sees every active student.
			MySqlCommand^ students = gcnew MySqlCommand(
				"SELECT s.person_id, CONCAT(s.student_number, '  -  ', p.first_name, ' ', p.last_name, "
				"       '  (', pr.code, ')') AS display "
				"FROM students s JOIN persons p ON p.person_id = s.person_id "
				"JOIN programmes pr ON pr.programme_id = s.programme_id "
				"WHERE (@isAdmin = 1 AND s.status = 'Active') OR s.person_id = @me ORDER BY s.student_number");
			students->Parameters->AddWithValue("@isAdmin", user->IsAdmin ? 1 : 0);
			students->Parameters->AddWithValue("@me", user->PersonId);
			cboStudent->DisplayMember = "display";
			cboStudent->ValueMember = "person_id";
			cboStudent->DataSource = Db::Fill(students);

			DataTable^ sems = Db::Fill(
				"SELECT semester_id, CONCAT(academic_year, ' ', term, "
				"       IF(registration_open, '   (registration open)', '')) AS display, registration_open "
				"FROM semesters ORDER BY start_date DESC");
			cboSemester->DisplayMember = "display";
			cboSemester->ValueMember = "semester_id";
			cboSemester->DataSource = sems;
			for (int i = 0; i < sems->Rows->Count; i++)  // default: the semester open for registration
				if (Convert::ToInt32(sems->Rows[i]["registration_open"]) == 1) { cboSemester->SelectedIndex = i; break; }
			loading = false;
			LoadCourses();
		}
		catch (Exception^ ex) {
			loading = false;
			ShowError(ex);
		}
	}

	void LoadCourses() {
		if (cboStudent->SelectedValue == nullptr || cboSemester->SelectedValue == nullptr) {
			dgvAvailable->DataSource = nullptr;
			dgvRegistered->DataSource = nullptr;
			lblStatus->Text = user->IsStudent ? (String^)"Your student record was not found." : (String^)"There are no active students.";
			return;
		}
		Object^ student = cboStudent->SelectedValue;
		Object^ semester = cboSemester->SelectedValue;

		// Offerings this semester whose course is Approved for the student and not yet registered
		MySqlCommand^ available = gcnew MySqlCommand(
			"SELECT o.offering_id, c.code AS 'Code', c.title AS 'Course', o.section AS 'Section', c.credits AS 'Credits', "
			"       IFNULL(CONCAT(p.first_name, ' ', p.last_name), 'TBA') AS 'Lecturer', "
			"       o.capacity - (SELECT COUNT(*) FROM enrollments x WHERE x.offering_id = o.offering_id "
			"                     AND x.status <> 'Dropped') AS 'Seats left' "
			"FROM course_approvals a "
			"JOIN course_offerings o ON o.course_id = a.course_id AND o.semester_id = a.semester_id "
			"JOIN courses c ON c.course_id = o.course_id "
			"LEFT JOIN persons p ON p.person_id = o.faculty_id "
			"WHERE a.student_id = @s AND a.semester_id = @sem AND a.status = 'Approved' "
			"  AND NOT EXISTS (SELECT 1 FROM enrollments e JOIN course_offerings o2 ON o2.offering_id = e.offering_id "
			"                  WHERE e.student_id = a.student_id AND o2.course_id = a.course_id "
			"                    AND o2.semester_id = a.semester_id AND e.status <> 'Dropped') "
			"ORDER BY c.code, o.section");
		available->Parameters->AddWithValue("@s", student);
		available->Parameters->AddWithValue("@sem", semester);
		DataTable^ av = Db::Fill(available);
		dgvAvailable->DataSource = av;
		dgvAvailable->Columns["offering_id"]->Visible = false;
		dgvAvailable->Columns["Course"]->FillWeight = 250;
		lblAvailable->Text = String::Format("Approved courses, not registered yet ({0})", av->Rows->Count);

		MySqlCommand^ registered = gcnew MySqlCommand(
			"SELECT e.enrollment_id, c.code AS 'Code', c.title AS 'Course', o.section AS 'Section', "
			"       c.credits AS 'Credits', e.status AS 'Status', g.letter AS 'Grade' "
			"FROM enrollments e JOIN course_offerings o ON o.offering_id = e.offering_id "
			"JOIN courses c ON c.course_id = o.course_id "
			"LEFT JOIN grades g ON g.enrollment_id = e.enrollment_id "
			"WHERE e.student_id = @s AND o.semester_id = @sem AND e.status <> 'Dropped' ORDER BY c.code");
		registered->Parameters->AddWithValue("@s", student);
		registered->Parameters->AddWithValue("@sem", semester);
		DataTable^ reg = Db::Fill(registered);
		dgvRegistered->DataSource = reg;
		dgvRegistered->Columns["enrollment_id"]->Visible = false;
		dgvRegistered->Columns["Course"]->FillWeight = 250;
		Decimal credits = 0;
		for each (DataRow ^ r in reg->Rows) credits += Convert::ToDecimal(r["Credits"]);
		lblCredits->Text = String::Format("{0} course(s), {1} credits", reg->Rows->Count, credits.ToString("0.#"));

		// Status line: is registration open, and what is still waiting for approval
		DataRowView^ sem = safe_cast<DataRowView^>(cboSemester->SelectedItem);
		bool open = Convert::ToInt32(sem["registration_open"]) == 1;
		MySqlCommand^ waiting = gcnew MySqlCommand(
			"SELECT SUM(status = 'Pending'), SUM(status = 'Rejected') FROM course_approvals "
			"WHERE student_id = @s AND semester_id = @sem");
		waiting->Parameters->AddWithValue("@s", student);
		waiting->Parameters->AddWithValue("@sem", semester);
		DataTable^ w = Db::Fill(waiting);
		int pending = w->Rows[0][0] == DBNull::Value ? 0 : Convert::ToInt32(w->Rows[0][0]);
		int rejected = w->Rows[0][1] == DBNull::Value ? 0 : Convert::ToInt32(w->Rows[0][1]);
		lblStatus->Text = String::Format("Registration is {0} for this semester.   Waiting for head-of-department approval: {1}   Rejected: {2}",
			open ? (String^)"OPEN" : (String^)"CLOSED", pending, rejected);
		lblStatus->ForeColor = open ? Color::DarkGreen : Color::DimGray;
	}

	void ShowError(Exception^ ex) {
		bool rule = dynamic_cast<InvalidOperationException^>(ex) != nullptr;
		MessageBox::Show(rule ? ex->Message : Db::FriendlyError(ex), rule ? (String^)"Not allowed" : (String^)"Database Error",
			MessageBoxButtons::OK, MessageBoxIcon::Warning);
	}

	// ---- Events ---------------------------------------------------------------------------
	private: System::Void selection_Changed(System::Object^ sender, System::EventArgs^ e) {
		if (loading || user == nullptr) return;
		try { LoadCourses(); }
		catch (Exception^ ex) { ShowError(ex); }
	}

	private: System::Void btnRegister_Click(System::Object^ sender, System::EventArgs^ e) {
		try {
			if (dgvAvailable->CurrentRow == nullptr)
				throw gcnew InvalidOperationException("Select an approved course in the top list first.");
			DataGridViewRow^ row = dgvAvailable->CurrentRow;
			CourseRules::Register(user, Convert::ToInt32(cboStudent->SelectedValue),
				Convert::ToInt32(row->Cells["offering_id"]->Value), user->IsAdmin && chkLate->Checked);
			MessageBox::Show(String::Format("{0} registered.", row->Cells["Code"]->Value), this->Text,
				MessageBoxButtons::OK, MessageBoxIcon::Information);
			LoadCourses();
		}
		catch (Exception^ ex) { ShowError(ex); }
	}

	private: System::Void btnDrop_Click(System::Object^ sender, System::EventArgs^ e) {
		try {
			if (dgvRegistered->CurrentRow == nullptr)
				throw gcnew InvalidOperationException("Select a registered course in the bottom list first.");
			DataGridViewRow^ row = dgvRegistered->CurrentRow;
			if (MessageBox::Show(String::Format("Drop {0}?", row->Cells["Code"]->Value), this->Text, MessageBoxButtons::YesNo,
				MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes)
				return;
			CourseRules::Drop(user, Convert::ToInt32(row->Cells["enrollment_id"]->Value));
			LoadCourses();
		}
		catch (Exception^ ex) { ShowError(ex); }
	}

	private: System::Void btnClose_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	};
}
