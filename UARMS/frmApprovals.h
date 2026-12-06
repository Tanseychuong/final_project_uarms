#pragma once
#include "Placeholder.h"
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
	/// Course approvals.
	///   Lecturer: assigns students to courses (sent to the head of department) and
	///             sees the requests they made.
	///   Head of department: also approves / rejects requests for their department's courses.
	///   Admin (Registry): sees every request, can assign (and approve at once), and can
	///             approve, reject or delete any request.
	/// </summary>
	public ref class frmApprovals : public System::Windows::Forms::Form
	{
		User^ user;
		bool loading = false;

	public:
		frmApprovals(User^ user)
		{
			InitializeComponent();
			this->user = user;
			Placeholder::Set(txtNote, L"Optional note for the head of department");
			Placeholder::Set(txtRemarks, L"Remarks for the decision (optional)");

			chkApproveNow->Visible = user->IsAdmin;
			String^ heads = CourseRules::HeadedDepartments(user);
			if (user->IsAdmin)
				lblInfo->Text = L"Registry: you can assign, approve, reject or delete any request.";
			else if (heads->Length > 0)
				lblInfo->Text = "You are head of " + heads + ": approve or reject requests for its courses. "
				"Requests you made are listed too.";
			else
				lblInfo->Text = L"Requests you assign go to the head of the course's department for approval.";
			if (!user->IsAdmin && heads->Length == 0) {
				btnApprove->Visible = false;
				btnReject->Visible = false;
				txtRemarks->Visible = false;
				btnWithdraw->Text = L"Withdraw";
			}

			cboFilter->Items->AddRange(gcnew cli::array<Object^>{ "Pending", "Approved", "Rejected", "All" });
			cboFilter->SelectedIndex = 0;
			LoadLists();
			LoadRequests();
		}

	protected:
		~frmApprovals()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::GroupBox^ grpAssign;
	private: System::Windows::Forms::Label^ lblStudent;
	private: System::Windows::Forms::ComboBox^ cboStudent;
	private: System::Windows::Forms::Label^ lblSemester;
	private: System::Windows::Forms::ComboBox^ cboSemester;
	private: System::Windows::Forms::Label^ lblCourse;
	private: System::Windows::Forms::ComboBox^ cboOffering;
	private: System::Windows::Forms::Label^ lblNote;
	private: System::Windows::Forms::TextBox^ txtNote;
	private: System::Windows::Forms::CheckBox^ chkApproveNow;
	private: System::Windows::Forms::Button^ btnAssign;
	private: System::Windows::Forms::Label^ lblRequests;
	private: System::Windows::Forms::Label^ lblShow;
	private: System::Windows::Forms::ComboBox^ cboFilter;
	private: System::Windows::Forms::DataGridView^ dgvRequests;
	private: System::Windows::Forms::TextBox^ txtRemarks;
	private: System::Windows::Forms::Button^ btnApprove;
	private: System::Windows::Forms::Button^ btnReject;
	private: System::Windows::Forms::Button^ btnWithdraw;
	private: System::Windows::Forms::Button^ btnClose;
	private: System::Windows::Forms::Label^ lblInfo;

	private:
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->grpAssign = (gcnew System::Windows::Forms::GroupBox());
			this->lblStudent = (gcnew System::Windows::Forms::Label());
			this->cboStudent = (gcnew System::Windows::Forms::ComboBox());
			this->lblSemester = (gcnew System::Windows::Forms::Label());
			this->cboSemester = (gcnew System::Windows::Forms::ComboBox());
			this->lblCourse = (gcnew System::Windows::Forms::Label());
			this->cboOffering = (gcnew System::Windows::Forms::ComboBox());
			this->lblNote = (gcnew System::Windows::Forms::Label());
			this->txtNote = (gcnew System::Windows::Forms::TextBox());
			this->chkApproveNow = (gcnew System::Windows::Forms::CheckBox());
			this->btnAssign = (gcnew System::Windows::Forms::Button());
			this->lblRequests = (gcnew System::Windows::Forms::Label());
			this->lblShow = (gcnew System::Windows::Forms::Label());
			this->cboFilter = (gcnew System::Windows::Forms::ComboBox());
			this->dgvRequests = (gcnew System::Windows::Forms::DataGridView());
			this->txtRemarks = (gcnew System::Windows::Forms::TextBox());
			this->btnApprove = (gcnew System::Windows::Forms::Button());
			this->btnReject = (gcnew System::Windows::Forms::Button());
			this->btnWithdraw = (gcnew System::Windows::Forms::Button());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			this->lblInfo = (gcnew System::Windows::Forms::Label());
			this->grpAssign->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvRequests))->BeginInit();
			this->SuspendLayout();
			//
			// grpAssign
			//
			this->grpAssign->Controls->Add(this->lblStudent);
			this->grpAssign->Controls->Add(this->cboStudent);
			this->grpAssign->Controls->Add(this->lblSemester);
			this->grpAssign->Controls->Add(this->cboSemester);
			this->grpAssign->Controls->Add(this->lblCourse);
			this->grpAssign->Controls->Add(this->cboOffering);
			this->grpAssign->Controls->Add(this->lblNote);
			this->grpAssign->Controls->Add(this->txtNote);
			this->grpAssign->Controls->Add(this->chkApproveNow);
			this->grpAssign->Controls->Add(this->btnAssign);
			this->grpAssign->Location = System::Drawing::Point(20, 12);
			this->grpAssign->Name = L"grpAssign";
			this->grpAssign->Size = System::Drawing::Size(1000, 160);
			this->grpAssign->TabIndex = 0;
			this->grpAssign->TabStop = false;
			this->grpAssign->Text = L"Assign a course to a student";
			//
			// lblStudent
			//
			this->lblStudent->AutoSize = true;
			this->lblStudent->Location = System::Drawing::Point(20, 34);
			this->lblStudent->Name = L"lblStudent";
			this->lblStudent->Size = System::Drawing::Size(66, 23);
			this->lblStudent->TabIndex = 0;
			this->lblStudent->Text = L"Student:";
			//
			// cboStudent
			//
			this->cboStudent->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboStudent->Location = System::Drawing::Point(110, 30);
			this->cboStudent->Name = L"cboStudent";
			this->cboStudent->Size = System::Drawing::Size(400, 31);
			this->cboStudent->TabIndex = 1;
			//
			// lblSemester
			//
			this->lblSemester->AutoSize = true;
			this->lblSemester->Location = System::Drawing::Point(540, 34);
			this->lblSemester->Name = L"lblSemester";
			this->lblSemester->Size = System::Drawing::Size(78, 23);
			this->lblSemester->TabIndex = 2;
			this->lblSemester->Text = L"Semester:";
			//
			// cboSemester
			//
			this->cboSemester->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboSemester->Location = System::Drawing::Point(630, 30);
			this->cboSemester->Name = L"cboSemester";
			this->cboSemester->Size = System::Drawing::Size(350, 31);
			this->cboSemester->TabIndex = 3;
			this->cboSemester->SelectedIndexChanged += gcnew System::EventHandler(this, &frmApprovals::cboSemester_SelectedIndexChanged);
			//
			// lblCourse
			//
			this->lblCourse->AutoSize = true;
			this->lblCourse->Location = System::Drawing::Point(20, 76);
			this->lblCourse->Name = L"lblCourse";
			this->lblCourse->Size = System::Drawing::Size(62, 23);
			this->lblCourse->TabIndex = 4;
			this->lblCourse->Text = L"Course:";
			//
			// cboOffering
			//
			this->cboOffering->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboOffering->Location = System::Drawing::Point(110, 72);
			this->cboOffering->Name = L"cboOffering";
			this->cboOffering->Size = System::Drawing::Size(870, 31);
			this->cboOffering->TabIndex = 5;
			//
			// lblNote
			//
			this->lblNote->AutoSize = true;
			this->lblNote->Location = System::Drawing::Point(20, 118);
			this->lblNote->Name = L"lblNote";
			this->lblNote->Size = System::Drawing::Size(48, 23);
			this->lblNote->TabIndex = 6;
			this->lblNote->Text = L"Note:";
			//
			// txtNote
			//
			this->txtNote->Location = System::Drawing::Point(110, 114);
			this->txtNote->MaxLength = 255;
			this->txtNote->Name = L"txtNote";
			this->txtNote->Size = System::Drawing::Size(470, 30);
			this->txtNote->TabIndex = 7;
			//
			// chkApproveNow
			//
			this->chkApproveNow->AutoSize = true;
			this->chkApproveNow->Checked = true;
			this->chkApproveNow->CheckState = System::Windows::Forms::CheckState::Checked;
			this->chkApproveNow->Location = System::Drawing::Point(600, 116);
			this->chkApproveNow->Name = L"chkApproveNow";
			this->chkApproveNow->Size = System::Drawing::Size(186, 27);
			this->chkApproveNow->TabIndex = 8;
			this->chkApproveNow->Text = L"Approve immediately";
			this->chkApproveNow->UseVisualStyleBackColor = true;
			//
			// btnAssign
			//
			this->btnAssign->BackColor = System::Drawing::Color::White;
			this->btnAssign->Location = System::Drawing::Point(810, 111);
			this->btnAssign->Name = L"btnAssign";
			this->btnAssign->Size = System::Drawing::Size(170, 36);
			this->btnAssign->TabIndex = 9;
			this->btnAssign->Text = L"Assign course";
			this->btnAssign->UseVisualStyleBackColor = false;
			this->btnAssign->Click += gcnew System::EventHandler(this, &frmApprovals::btnAssign_Click);
			//
			// lblRequests
			//
			this->lblRequests->AutoSize = true;
			this->lblRequests->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->lblRequests->Location = System::Drawing::Point(20, 190);
			this->lblRequests->Name = L"lblRequests";
			this->lblRequests->Size = System::Drawing::Size(144, 23);
			this->lblRequests->TabIndex = 1;
			this->lblRequests->Text = L"Approval requests";
			//
			// lblShow
			//
			this->lblShow->AutoSize = true;
			this->lblShow->Location = System::Drawing::Point(760, 190);
			this->lblShow->Name = L"lblShow";
			this->lblShow->Size = System::Drawing::Size(51, 23);
			this->lblShow->TabIndex = 2;
			this->lblShow->Text = L"Show:";
			//
			// cboFilter
			//
			this->cboFilter->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboFilter->Location = System::Drawing::Point(820, 186);
			this->cboFilter->Name = L"cboFilter";
			this->cboFilter->Size = System::Drawing::Size(200, 31);
			this->cboFilter->TabIndex = 3;
			this->cboFilter->SelectedIndexChanged += gcnew System::EventHandler(this, &frmApprovals::cboFilter_SelectedIndexChanged);
			//
			// dgvRequests
			//
			this->dgvRequests->AllowUserToAddRows = false;
			this->dgvRequests->AllowUserToDeleteRows = false;
			this->dgvRequests->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvRequests->BackgroundColor = System::Drawing::Color::White;
			this->dgvRequests->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvRequests->Location = System::Drawing::Point(20, 225);
			this->dgvRequests->MultiSelect = false;
			this->dgvRequests->Name = L"dgvRequests";
			this->dgvRequests->ReadOnly = true;
			this->dgvRequests->RowHeadersVisible = false;
			this->dgvRequests->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvRequests->Size = System::Drawing::Size(1000, 300);
			this->dgvRequests->TabIndex = 4;
			this->dgvRequests->SelectionChanged += gcnew System::EventHandler(this, &frmApprovals::dgvRequests_SelectionChanged);
			//
			// txtRemarks
			//
			this->txtRemarks->Location = System::Drawing::Point(20, 543);
			this->txtRemarks->MaxLength = 255;
			this->txtRemarks->Name = L"txtRemarks";
			this->txtRemarks->Size = System::Drawing::Size(400, 30);
			this->txtRemarks->TabIndex = 5;
			//
			// btnApprove
			//
			this->btnApprove->BackColor = System::Drawing::Color::Honeydew;
			this->btnApprove->Location = System::Drawing::Point(440, 540);
			this->btnApprove->Name = L"btnApprove";
			this->btnApprove->Size = System::Drawing::Size(130, 36);
			this->btnApprove->TabIndex = 6;
			this->btnApprove->Text = L"Approve";
			this->btnApprove->UseVisualStyleBackColor = false;
			this->btnApprove->Click += gcnew System::EventHandler(this, &frmApprovals::btnApprove_Click);
			//
			// btnReject
			//
			this->btnReject->BackColor = System::Drawing::Color::MistyRose;
			this->btnReject->Location = System::Drawing::Point(580, 540);
			this->btnReject->Name = L"btnReject";
			this->btnReject->Size = System::Drawing::Size(130, 36);
			this->btnReject->TabIndex = 7;
			this->btnReject->Text = L"Reject";
			this->btnReject->UseVisualStyleBackColor = false;
			this->btnReject->Click += gcnew System::EventHandler(this, &frmApprovals::btnReject_Click);
			//
			// btnWithdraw
			//
			this->btnWithdraw->BackColor = System::Drawing::Color::White;
			this->btnWithdraw->Location = System::Drawing::Point(720, 540);
			this->btnWithdraw->Name = L"btnWithdraw";
			this->btnWithdraw->Size = System::Drawing::Size(170, 36);
			this->btnWithdraw->TabIndex = 8;
			this->btnWithdraw->Text = L"Withdraw / Delete";
			this->btnWithdraw->UseVisualStyleBackColor = false;
			this->btnWithdraw->Click += gcnew System::EventHandler(this, &frmApprovals::btnWithdraw_Click);
			//
			// btnClose
			//
			this->btnClose->BackColor = System::Drawing::Color::White;
			this->btnClose->Location = System::Drawing::Point(910, 540);
			this->btnClose->Name = L"btnClose";
			this->btnClose->Size = System::Drawing::Size(110, 36);
			this->btnClose->TabIndex = 9;
			this->btnClose->Text = L"Close";
			this->btnClose->UseVisualStyleBackColor = false;
			this->btnClose->Click += gcnew System::EventHandler(this, &frmApprovals::btnClose_Click);
			//
			// lblInfo
			//
			this->lblInfo->AutoSize = true;
			this->lblInfo->ForeColor = System::Drawing::Color::DimGray;
			this->lblInfo->Location = System::Drawing::Point(20, 590);
			this->lblInfo->Name = L"lblInfo";
			this->lblInfo->Size = System::Drawing::Size(0, 23);
			this->lblInfo->TabIndex = 10;
			//
			// frmApprovals
			//
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 23);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::WhiteSmoke;
			this->ClientSize = System::Drawing::Size(1040, 630);
			this->Controls->Add(this->lblInfo);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->btnWithdraw);
			this->Controls->Add(this->btnReject);
			this->Controls->Add(this->btnApprove);
			this->Controls->Add(this->txtRemarks);
			this->Controls->Add(this->dgvRequests);
			this->Controls->Add(this->cboFilter);
			this->Controls->Add(this->lblShow);
			this->Controls->Add(this->lblRequests);
			this->Controls->Add(this->grpAssign);
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmApprovals";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Course Approvals";
			this->grpAssign->ResumeLayout(false);
			this->grpAssign->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvRequests))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

	// ---- Loading ------------------------------------------------------------------------
	void LoadLists() {
		try {
			loading = true;
			cboStudent->DisplayMember = "display";
			cboStudent->ValueMember = "person_id";
			cboStudent->DataSource = Db::Fill(
				"SELECT s.person_id, CONCAT(s.student_number, '  -  ', p.first_name, ' ', p.last_name, "
				"       '  (', pr.code, ')') AS display "
				"FROM students s JOIN persons p ON p.person_id = s.person_id "
				"JOIN programmes pr ON pr.programme_id = s.programme_id "
				"WHERE s.status = 'Active' ORDER BY s.student_number");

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
			LoadOfferings();
		}
		catch (Exception^ ex) {
			loading = false;
			MessageBox::Show(Db::FriendlyError(ex), "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	void LoadOfferings() {
		if (cboSemester->SelectedValue == nullptr) return;
		MySqlCommand^ cmd = gcnew MySqlCommand(
			"SELECT o.offering_id, CONCAT(c.code, ' ', o.section, '  -  ', c.title, '   [', d.code, "
			"       IFNULL(CONCAT(', ', p.first_name, ' ', p.last_name), ''), ']') AS display "
			"FROM course_offerings o JOIN courses c ON c.course_id = o.course_id "
			"JOIN departments d ON d.department_id = c.department_id "
			"LEFT JOIN persons p ON p.person_id = o.faculty_id "
			"WHERE o.semester_id = @sem AND c.is_active = 1 ORDER BY c.code, o.section");
		cmd->Parameters->AddWithValue("@sem", cboSemester->SelectedValue);
		cboOffering->DisplayMember = "display";
		cboOffering->ValueMember = "offering_id";
		cboOffering->DataSource = Db::Fill(cmd);
	}

	void LoadRequests() {
		try {
			String^ filter = cboFilter->SelectedItem == nullptr ? "Pending" : cboFilter->SelectedItem->ToString();
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"SELECT a.approval_id, c.department_id, a.assigned_by AS assigned_by_id, "
				"       st.student_number AS 'Student No.', CONCAT(ps.first_name, ' ', ps.last_name) AS 'Student', "
				"       c.code AS 'Course', c.title AS 'Title', d.code AS 'Dept', "
				"       CONCAT(s.academic_year, ' ', s.term) AS 'Semester', a.status AS 'Status', "
				"       CONCAT(pa.first_name, ' ', pa.last_name) AS 'Assigned by', "
				"       CONCAT(pr.first_name, ' ', pr.last_name) AS 'Decided by', a.remarks AS 'Remarks' "
				"FROM course_approvals a "
				"JOIN students st ON st.person_id = a.student_id JOIN persons ps ON ps.person_id = a.student_id "
				"JOIN courses c ON c.course_id = a.course_id JOIN departments d ON d.department_id = c.department_id "
				"JOIN semesters s ON s.semester_id = a.semester_id "
				"LEFT JOIN persons pa ON pa.person_id = a.assigned_by "
				"LEFT JOIN persons pr ON pr.person_id = a.reviewed_by "
				"WHERE (@isAdmin = 1 OR d.head_faculty_id = @me OR a.assigned_by = @me) "
				"  AND (@status = 'All' OR a.status = @status) "
				"ORDER BY s.start_date DESC, FIELD(a.status, 'Pending', 'Approved', 'Rejected'), st.student_number, c.code");
			cmd->Parameters->AddWithValue("@isAdmin", user->IsAdmin ? 1 : 0);
			cmd->Parameters->AddWithValue("@me", user->PersonId);
			cmd->Parameters->AddWithValue("@status", filter);
			DataTable^ dt = Db::Fill(cmd);
			dgvRequests->DataSource = dt;
			dgvRequests->Columns["approval_id"]->Visible = false;
			dgvRequests->Columns["department_id"]->Visible = false;
			dgvRequests->Columns["assigned_by_id"]->Visible = false;
			dgvRequests->Columns["Title"]->FillWeight = 180;
			lblRequests->Text = String::Format("Approval requests ({0})", dt->Rows->Count);
			UpdateButtons();
		}
		catch (Exception^ ex) {
			MessageBox::Show(Db::FriendlyError(ex), "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	/// Enables Approve / Reject / Withdraw only when the selected request allows it.
	void UpdateButtons() {
		DataGridViewRow^ row = dgvRequests->CurrentRow;
		bool any = row != nullptr;
		bool pending = any && row->Cells["Status"]->Value->ToString() == "Pending";
		bool canDecide = any && CourseRules::CanDecide(user, Convert::ToInt32(row->Cells["department_id"]->Value));
		bool mine = any && row->Cells["assigned_by_id"]->Value != DBNull::Value &&
			Convert::ToInt32(row->Cells["assigned_by_id"]->Value) == user->PersonId;
		btnApprove->Enabled = canDecide && (pending || user->IsAdmin);
		btnReject->Enabled = canDecide && (pending || user->IsAdmin);
		btnWithdraw->Enabled = any && (user->IsAdmin || (mine && pending));
	}

	int SelectedApprovalId() {
		if (dgvRequests->CurrentRow == nullptr)
			throw gcnew InvalidOperationException("Select a request in the list first.");
		return Convert::ToInt32(dgvRequests->CurrentRow->Cells["approval_id"]->Value);
	}

	void ShowError(Exception^ ex) {
		bool rule = dynamic_cast<InvalidOperationException^>(ex) != nullptr;
		MessageBox::Show(rule ? ex->Message : Db::FriendlyError(ex), rule ? (String^)"Not allowed" : (String^)"Database Error",
			MessageBoxButtons::OK, MessageBoxIcon::Warning);
	}

	// ---- Events ---------------------------------------------------------------------------
	private: System::Void cboSemester_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
		if (loading) return;
		try { LoadOfferings(); }
		catch (Exception^ ex) { ShowError(ex); }
	}

	private: System::Void cboFilter_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
		if (user != nullptr) LoadRequests();
	}

	private: System::Void dgvRequests_SelectionChanged(System::Object^ sender, System::EventArgs^ e) {
		if (user == nullptr) return;
		try { UpdateButtons(); }
		catch (Exception^) {}
	}

	private: System::Void btnAssign_Click(System::Object^ sender, System::EventArgs^ e) {
		try {
			if (cboStudent->SelectedValue == nullptr || cboOffering->SelectedValue == nullptr)
				throw gcnew InvalidOperationException("Choose a student, a semester and a course.");
			bool approveNow = user->IsAdmin && chkApproveNow->Checked;
			CourseRules::Assign(user, Convert::ToInt32(cboStudent->SelectedValue),
				Convert::ToInt32(cboOffering->SelectedValue), txtNote->Text, approveNow);
			MessageBox::Show(approveNow ? (String^)"Course assigned and approved. The student can now register for it."
				: (String^)"Course assigned. It is waiting for the head of department's approval.",
				"Course Approvals", MessageBoxButtons::OK, MessageBoxIcon::Information);
			txtNote->Clear();
			LoadRequests();
		}
		catch (Exception^ ex) { ShowError(ex); }
	}

	private: System::Void btnApprove_Click(System::Object^ sender, System::EventArgs^ e) {
		try {
			CourseRules::Decide(user, SelectedApprovalId(), true, txtRemarks->Text);
			txtRemarks->Clear();
			LoadRequests();
		}
		catch (Exception^ ex) { ShowError(ex); }
	}

	private: System::Void btnReject_Click(System::Object^ sender, System::EventArgs^ e) {
		try {
			int id = SelectedApprovalId();
			if (String::IsNullOrWhiteSpace(txtRemarks->Text) &&
				MessageBox::Show("Reject without a reason? The student will see the remarks.", "Reject",
					MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes)
				return;
			CourseRules::Decide(user, id, false, txtRemarks->Text);
			txtRemarks->Clear();
			LoadRequests();
		}
		catch (Exception^ ex) { ShowError(ex); }
	}

	private: System::Void btnWithdraw_Click(System::Object^ sender, System::EventArgs^ e) {
		try {
			int id = SelectedApprovalId();
			if (MessageBox::Show(user->IsAdmin ? (String^)"Delete this request?" : (String^)"Withdraw this request?", "Course Approvals",
				MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes)
				return;
			CourseRules::Withdraw(user, id);
			LoadRequests();
		}
		catch (Exception^ ex) { ShowError(ex); }
	}

	private: System::Void btnClose_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	};
}
