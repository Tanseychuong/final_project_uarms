#pragma once
#include "Placeholder.h"
#include "User.h"
#include "Db.h"
#include "Faculty.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySql::Data::MySqlClient;

	/// <summary>
	/// Register Faculty (admin only). Same pattern as Register Students, using the Faculty class:
	/// Save creates the person, the faculty record and a login account (role Faculty) in one
	/// transaction. "Head of department" makes this lecturer the head of their department.
	/// A lecturer who teaches a course offering or heads a department cannot be deleted.
	/// </summary>
	public ref class frmFaculty : public System::Windows::Forms::Form
	{
		User^ user;
		int globalPersonID = 0;   // person_id of the lecturer selected in the grid (0 = none)

	public:
		frmFaculty(User^ user)
		{
			InitializeComponent();
			this->user = user;
			Placeholder::Set(txtStaffNo, L"e.g. FAC-010");
			Placeholder::Set(txtFirstName, L"Type the first name");
			Placeholder::Set(txtLastName, L"Type the last name");
			Placeholder::Set(txtEmail, L"e.g. name@ashesi.edu.gh");
			Placeholder::Set(txtPhone, L"e.g. 024 123 4567");
			Placeholder::Set(txtUsername, L"Login name, e.g. kmensah");
			Placeholder::Set(txtPassword, L"At least 6 characters (only when adding)");
			Placeholder::Set(txtSearch, L"Search by staff number, name or department");

			// Security: only the admin may open this form (checked here, not only in the menu)
			if (user == nullptr || !user->IsAdmin) {
				MessageBox::Show("Only the administrator can register faculty.", "Access Denied",
					MessageBoxButtons::OK, MessageBoxIcon::Stop);
				this->Load += gcnew EventHandler(this, &frmFaculty::CloseForm);
				return;
			}
			cboGender->Items->AddRange(gcnew cli::array<Object^>{ "Male", "Female", "Other" });
			// the ranks allowed by faculty.academic_rank in schema.sql
			cboRank->Items->AddRange(gcnew cli::array<Object^>{ "Lecturer", "Senior Lecturer",
				"Assistant Professor", "Associate Professor", "Professor" });
			LoadDepartments();
			LoadData();
			ClearForm();
		}

	protected:
		~frmFaculty()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ lblStaffNo;
	private: System::Windows::Forms::TextBox^ txtStaffNo;
	private: System::Windows::Forms::Label^ lblDepartment;
	private: System::Windows::Forms::ComboBox^ cboDepartment;
	private: System::Windows::Forms::Label^ lblFirstName;
	private: System::Windows::Forms::TextBox^ txtFirstName;
	private: System::Windows::Forms::Label^ lblLastName;
	private: System::Windows::Forms::TextBox^ txtLastName;
	private: System::Windows::Forms::Label^ lblGender;
	private: System::Windows::Forms::ComboBox^ cboGender;
	private: System::Windows::Forms::Label^ lblRank;
	private: System::Windows::Forms::ComboBox^ cboRank;
	private: System::Windows::Forms::Label^ lblEmail;
	private: System::Windows::Forms::TextBox^ txtEmail;
	private: System::Windows::Forms::Label^ lblPhone;
	private: System::Windows::Forms::TextBox^ txtPhone;
	private: System::Windows::Forms::Label^ lblUsername;
	private: System::Windows::Forms::TextBox^ txtUsername;
	private: System::Windows::Forms::Label^ lblPassword;
	private: System::Windows::Forms::TextBox^ txtPassword;
	private: System::Windows::Forms::CheckBox^ chkHead;
	private: System::Windows::Forms::Button^ btnSave;
	private: System::Windows::Forms::Button^ btnUpdate;
	private: System::Windows::Forms::Button^ btnDelete;
	private: System::Windows::Forms::Button^ btnClear;
	private: System::Windows::Forms::Button^ btnClose;
	private: System::Windows::Forms::Label^ lblDescribe;
	private: System::Windows::Forms::Label^ lblSearch;
	private: System::Windows::Forms::TextBox^ txtSearch;
	private: System::Windows::Forms::DataGridView^ dataGridView1;

	private:
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->lblStaffNo = (gcnew System::Windows::Forms::Label());
			this->txtStaffNo = (gcnew System::Windows::Forms::TextBox());
			this->lblDepartment = (gcnew System::Windows::Forms::Label());
			this->cboDepartment = (gcnew System::Windows::Forms::ComboBox());
			this->lblFirstName = (gcnew System::Windows::Forms::Label());
			this->txtFirstName = (gcnew System::Windows::Forms::TextBox());
			this->lblLastName = (gcnew System::Windows::Forms::Label());
			this->txtLastName = (gcnew System::Windows::Forms::TextBox());
			this->lblGender = (gcnew System::Windows::Forms::Label());
			this->cboGender = (gcnew System::Windows::Forms::ComboBox());
			this->lblRank = (gcnew System::Windows::Forms::Label());
			this->cboRank = (gcnew System::Windows::Forms::ComboBox());
			this->lblEmail = (gcnew System::Windows::Forms::Label());
			this->txtEmail = (gcnew System::Windows::Forms::TextBox());
			this->lblPhone = (gcnew System::Windows::Forms::Label());
			this->txtPhone = (gcnew System::Windows::Forms::TextBox());
			this->lblUsername = (gcnew System::Windows::Forms::Label());
			this->txtUsername = (gcnew System::Windows::Forms::TextBox());
			this->lblPassword = (gcnew System::Windows::Forms::Label());
			this->txtPassword = (gcnew System::Windows::Forms::TextBox());
			this->chkHead = (gcnew System::Windows::Forms::CheckBox());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnDelete = (gcnew System::Windows::Forms::Button());
			this->btnClear = (gcnew System::Windows::Forms::Button());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			this->lblDescribe = (gcnew System::Windows::Forms::Label());
			this->lblSearch = (gcnew System::Windows::Forms::Label());
			this->txtSearch = (gcnew System::Windows::Forms::TextBox());
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			this->SuspendLayout();
			//
			// lblStaffNo
			//
			this->lblStaffNo->AutoSize = true;
			this->lblStaffNo->Text = L"Staff No.:";
			this->lblStaffNo->Location = System::Drawing::Point(30, 23);
			this->lblStaffNo->Name = L"lblStaffNo";
			this->lblStaffNo->Size = System::Drawing::Size(80, 23);
			this->lblStaffNo->TabIndex = 0;
			//
			// txtStaffNo
			//
			this->txtStaffNo->CharacterCasing = System::Windows::Forms::CharacterCasing::Upper;
			this->txtStaffNo->MaxLength = 20;
			this->txtStaffNo->Location = System::Drawing::Point(165, 20);
			this->txtStaffNo->Name = L"txtStaffNo";
			this->txtStaffNo->Size = System::Drawing::Size(300, 30);
			this->txtStaffNo->TabIndex = 1;
			//
			// lblDepartment
			//
			this->lblDepartment->AutoSize = true;
			this->lblDepartment->Text = L"Department:";
			this->lblDepartment->Location = System::Drawing::Point(490, 23);
			this->lblDepartment->Name = L"lblDepartment";
			this->lblDepartment->Size = System::Drawing::Size(88, 23);
			this->lblDepartment->TabIndex = 2;
			//
			// cboDepartment
			//
			this->cboDepartment->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboDepartment->Location = System::Drawing::Point(625, 20);
			this->cboDepartment->Name = L"cboDepartment";
			this->cboDepartment->Size = System::Drawing::Size(300, 31);
			this->cboDepartment->TabIndex = 3;
			//
			// lblFirstName
			//
			this->lblFirstName->AutoSize = true;
			this->lblFirstName->Text = L"First Name:";
			this->lblFirstName->Location = System::Drawing::Point(30, 63);
			this->lblFirstName->Name = L"lblFirstName";
			this->lblFirstName->Size = System::Drawing::Size(88, 23);
			this->lblFirstName->TabIndex = 4;
			//
			// txtFirstName
			//
			this->txtFirstName->MaxLength = 50;
			this->txtFirstName->Location = System::Drawing::Point(165, 60);
			this->txtFirstName->Name = L"txtFirstName";
			this->txtFirstName->Size = System::Drawing::Size(300, 30);
			this->txtFirstName->TabIndex = 5;
			//
			// lblLastName
			//
			this->lblLastName->AutoSize = true;
			this->lblLastName->Text = L"Last Name:";
			this->lblLastName->Location = System::Drawing::Point(490, 63);
			this->lblLastName->Name = L"lblLastName";
			this->lblLastName->Size = System::Drawing::Size(80, 23);
			this->lblLastName->TabIndex = 6;
			//
			// txtLastName
			//
			this->txtLastName->MaxLength = 50;
			this->txtLastName->Location = System::Drawing::Point(625, 60);
			this->txtLastName->Name = L"txtLastName";
			this->txtLastName->Size = System::Drawing::Size(300, 30);
			this->txtLastName->TabIndex = 7;
			//
			// lblGender
			//
			this->lblGender->AutoSize = true;
			this->lblGender->Text = L"Gender:";
			this->lblGender->Location = System::Drawing::Point(30, 103);
			this->lblGender->Name = L"lblGender";
			this->lblGender->Size = System::Drawing::Size(56, 23);
			this->lblGender->TabIndex = 8;
			//
			// cboGender
			//
			this->cboGender->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboGender->Location = System::Drawing::Point(165, 100);
			this->cboGender->Name = L"cboGender";
			this->cboGender->Size = System::Drawing::Size(300, 31);
			this->cboGender->TabIndex = 9;
			//
			// lblRank
			//
			this->lblRank->AutoSize = true;
			this->lblRank->Text = L"Rank:";
			this->lblRank->Location = System::Drawing::Point(490, 103);
			this->lblRank->Name = L"lblRank";
			this->lblRank->Size = System::Drawing::Size(40, 23);
			this->lblRank->TabIndex = 10;
			//
			// cboRank
			//
			this->cboRank->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboRank->Location = System::Drawing::Point(625, 100);
			this->cboRank->Name = L"cboRank";
			this->cboRank->Size = System::Drawing::Size(300, 31);
			this->cboRank->TabIndex = 11;
			//
			// lblEmail
			//
			this->lblEmail->AutoSize = true;
			this->lblEmail->Text = L"E-mail:";
			this->lblEmail->Location = System::Drawing::Point(30, 143);
			this->lblEmail->Name = L"lblEmail";
			this->lblEmail->Size = System::Drawing::Size(56, 23);
			this->lblEmail->TabIndex = 12;
			//
			// txtEmail
			//
			this->txtEmail->CharacterCasing = System::Windows::Forms::CharacterCasing::Lower;
			this->txtEmail->MaxLength = 120;
			this->txtEmail->Location = System::Drawing::Point(165, 140);
			this->txtEmail->Name = L"txtEmail";
			this->txtEmail->Size = System::Drawing::Size(300, 30);
			this->txtEmail->TabIndex = 13;
			//
			// lblPhone
			//
			this->lblPhone->AutoSize = true;
			this->lblPhone->Text = L"Phone:";
			this->lblPhone->Location = System::Drawing::Point(490, 143);
			this->lblPhone->Name = L"lblPhone";
			this->lblPhone->Size = System::Drawing::Size(48, 23);
			this->lblPhone->TabIndex = 14;
			//
			// txtPhone
			//
			this->txtPhone->MaxLength = 25;
			this->txtPhone->Location = System::Drawing::Point(625, 140);
			this->txtPhone->Name = L"txtPhone";
			this->txtPhone->Size = System::Drawing::Size(300, 30);
			this->txtPhone->TabIndex = 15;
			//
			// lblUsername
			//
			this->lblUsername->AutoSize = true;
			this->lblUsername->Text = L"Username:";
			this->lblUsername->Location = System::Drawing::Point(30, 183);
			this->lblUsername->Name = L"lblUsername";
			this->lblUsername->Size = System::Drawing::Size(72, 23);
			this->lblUsername->TabIndex = 16;
			//
			// txtUsername
			//
			this->txtUsername->CharacterCasing = System::Windows::Forms::CharacterCasing::Lower;
			this->txtUsername->MaxLength = 50;
			this->txtUsername->Location = System::Drawing::Point(165, 180);
			this->txtUsername->Name = L"txtUsername";
			this->txtUsername->Size = System::Drawing::Size(300, 30);
			this->txtUsername->TabIndex = 17;
			//
			// lblPassword
			//
			this->lblPassword->AutoSize = true;
			this->lblPassword->Text = L"Temp. Password:";
			this->lblPassword->Location = System::Drawing::Point(490, 183);
			this->lblPassword->Name = L"lblPassword";
			this->lblPassword->Size = System::Drawing::Size(120, 23);
			this->lblPassword->TabIndex = 18;
			//
			// txtPassword
			//
			this->txtPassword->MaxLength = 50;
			this->txtPassword->Location = System::Drawing::Point(625, 180);
			this->txtPassword->Name = L"txtPassword";
			this->txtPassword->Size = System::Drawing::Size(300, 30);
			this->txtPassword->TabIndex = 19;
			//
			// chkHead
			//
			this->chkHead->AutoSize = true;
			this->chkHead->Text = L"Head of department (of the department chosen above)";
			this->chkHead->UseVisualStyleBackColor = true;
			this->chkHead->Location = System::Drawing::Point(165, 222);
			this->chkHead->Name = L"chkHead";
			this->chkHead->Size = System::Drawing::Size(489, 27);
			this->chkHead->TabIndex = 20;
			//
			// btnSave
			//
			this->btnSave->BackColor = System::Drawing::Color::Maroon;
			this->btnSave->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnSave->ForeColor = System::Drawing::Color::White;
			this->btnSave->Text = L"Save";
			this->btnSave->UseVisualStyleBackColor = false;
			this->btnSave->Click += gcnew System::EventHandler(this, &frmFaculty::btnSave_Click);
			this->btnSave->Location = System::Drawing::Point(165, 265);
			this->btnSave->Name = L"btnSave";
			this->btnSave->Size = System::Drawing::Size(110, 34);
			this->btnSave->TabIndex = 21;
			//
			// btnUpdate
			//
			this->btnUpdate->BackColor = System::Drawing::Color::White;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = false;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmFaculty::btnUpdate_Click);
			this->btnUpdate->Location = System::Drawing::Point(290, 265);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(110, 34);
			this->btnUpdate->TabIndex = 22;
			//
			// btnDelete
			//
			this->btnDelete->BackColor = System::Drawing::Color::White;
			this->btnDelete->Text = L"Delete";
			this->btnDelete->UseVisualStyleBackColor = false;
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmFaculty::btnDelete_Click);
			this->btnDelete->Location = System::Drawing::Point(415, 265);
			this->btnDelete->Name = L"btnDelete";
			this->btnDelete->Size = System::Drawing::Size(110, 34);
			this->btnDelete->TabIndex = 23;
			//
			// btnClear
			//
			this->btnClear->BackColor = System::Drawing::Color::White;
			this->btnClear->Text = L"Clear";
			this->btnClear->UseVisualStyleBackColor = false;
			this->btnClear->Click += gcnew System::EventHandler(this, &frmFaculty::btnClear_Click);
			this->btnClear->Location = System::Drawing::Point(540, 265);
			this->btnClear->Name = L"btnClear";
			this->btnClear->Size = System::Drawing::Size(110, 34);
			this->btnClear->TabIndex = 24;
			//
			// btnClose
			//
			this->btnClose->BackColor = System::Drawing::Color::White;
			this->btnClose->Text = L"Close";
			this->btnClose->UseVisualStyleBackColor = false;
			this->btnClose->Click += gcnew System::EventHandler(this, &frmFaculty::btnClose_Click);
			this->btnClose->Location = System::Drawing::Point(665, 265);
			this->btnClose->Name = L"btnClose";
			this->btnClose->Size = System::Drawing::Size(110, 34);
			this->btnClose->TabIndex = 25;
			//
			// lblDescribe
			//
			this->lblDescribe->AutoSize = true;
			this->lblDescribe->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->lblDescribe->ForeColor = System::Drawing::Color::Maroon;
			this->lblDescribe->Text = L"Click a lecturer in the list to see their details.";
			this->lblDescribe->Location = System::Drawing::Point(30, 335);
			this->lblDescribe->Name = L"lblDescribe";
			this->lblDescribe->Size = System::Drawing::Size(900, 23);
			this->lblDescribe->TabIndex = 26;
			//
			// lblSearch
			//
			this->lblSearch->AutoSize = true;
			this->lblSearch->Text = L"Search:";
			this->lblSearch->Location = System::Drawing::Point(30, 378);
			this->lblSearch->Name = L"lblSearch";
			this->lblSearch->Size = System::Drawing::Size(56, 23);
			this->lblSearch->TabIndex = 27;
			//
			// txtSearch
			//
			this->txtSearch->Location = System::Drawing::Point(165, 375);
			this->txtSearch->Name = L"txtSearch";
			this->txtSearch->Size = System::Drawing::Size(400, 30);
			this->txtSearch->TextChanged += gcnew System::EventHandler(this, &frmFaculty::txtSearch_TextChanged);
			this->txtSearch->TabIndex = 28;
			//
			// dataGridView1
			//
			this->dataGridView1->AllowUserToAddRows = false;
			this->dataGridView1->AllowUserToDeleteRows = false;
			this->dataGridView1->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dataGridView1->BackgroundColor = System::Drawing::Color::White;
			this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dataGridView1->MultiSelect = false;
			this->dataGridView1->ReadOnly = true;
			this->dataGridView1->RowHeadersVisible = false;
			this->dataGridView1->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dataGridView1->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmFaculty::dataGridView1_CellClick);
			this->dataGridView1->Location = System::Drawing::Point(30, 420);
			this->dataGridView1->Name = L"dataGridView1";
			this->dataGridView1->Size = System::Drawing::Size(900, 215);
			this->dataGridView1->TabIndex = 29;
			//
			// frmFaculty
			//
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 23);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::WhiteSmoke;
			this->ClientSize = System::Drawing::Size(960, 655);
			this->Controls->Add(this->dataGridView1);
			this->Controls->Add(this->txtSearch);
			this->Controls->Add(this->lblSearch);
			this->Controls->Add(this->lblDescribe);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->chkHead);
			this->Controls->Add(this->txtPassword);
			this->Controls->Add(this->lblPassword);
			this->Controls->Add(this->txtUsername);
			this->Controls->Add(this->lblUsername);
			this->Controls->Add(this->txtPhone);
			this->Controls->Add(this->lblPhone);
			this->Controls->Add(this->txtEmail);
			this->Controls->Add(this->lblEmail);
			this->Controls->Add(this->cboRank);
			this->Controls->Add(this->lblRank);
			this->Controls->Add(this->cboGender);
			this->Controls->Add(this->lblGender);
			this->Controls->Add(this->txtLastName);
			this->Controls->Add(this->lblLastName);
			this->Controls->Add(this->txtFirstName);
			this->Controls->Add(this->lblFirstName);
			this->Controls->Add(this->cboDepartment);
			this->Controls->Add(this->lblDepartment);
			this->Controls->Add(this->txtStaffNo);
			this->Controls->Add(this->lblStaffNo);
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmFaculty";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Register Faculty";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	void CloseForm(Object^, EventArgs^) { this->Close(); }

	// ---- Loading --------------------------------------------------------------------------
	void LoadDepartments() {
		try {
			cboDepartment->DataSource = Db::Fill(
				"SELECT department_id, CONCAT(code, ' - ', name) AS display FROM departments ORDER BY code");
			cboDepartment->DisplayMember = "display";
			cboDepartment->ValueMember = "department_id";
			cboDepartment->SelectedIndex = -1;
		}
		catch (Exception^ ex) {
			MessageBox::Show(Db::FriendlyError(ex), "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	void LoadData() {
		try {
			dataGridView1->DataSource = Db::Fill(
				"SELECT p.person_id AS 'ID', f.staff_number AS 'Staff No.', "
				"       CONCAT(p.first_name, ' ', p.last_name) AS 'Name', d.code AS 'Department', "
				"       f.academic_rank AS 'Rank', "
				"       IFNULL((SELECT GROUP_CONCAT(h.code) FROM departments h WHERE h.head_faculty_id = p.person_id), '') AS 'Head of', "
				"       p.email AS 'E-mail', u.username AS 'Username', "
				"       p.first_name, p.last_name, p.gender, p.phone, f.department_id, f.specialization "
				"FROM faculty f JOIN persons p ON p.person_id = f.person_id "
				"JOIN departments d ON d.department_id = f.department_id "
				"LEFT JOIN user_accounts u ON u.person_id = p.person_id "
				"ORDER BY f.staff_number");
			// hidden columns: used to fill the boxes when a row is clicked
			for each (String^ col in gcnew cli::array<String^>{ "ID", "first_name", "last_name", "gender",
				"phone", "department_id", "specialization" })
				dataGridView1->Columns[col]->Visible = false;
			dataGridView1->Columns["Name"]->FillWeight = 160;
			dataGridView1->Columns["E-mail"]->FillWeight = 170;
			txtSearch_TextChanged(nullptr, nullptr);   // keep the current search applied
		}
		catch (Exception^ ex) {
			MessageBox::Show(Db::FriendlyError(ex), "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	void ClearForm() {
		globalPersonID = 0;
		txtStaffNo->Text = "";
		txtFirstName->Text = "";
		txtLastName->Text = "";
		cboGender->SelectedIndex = -1;
		txtEmail->Text = "";
		txtPhone->Text = "";
		cboDepartment->SelectedIndex = -1;
		cboRank->SelectedIndex = 0;   // Lecturer
		txtUsername->Text = "";
		txtPassword->Text = "";
		chkHead->Checked = false;
		lblDescribe->Text = "Click a lecturer in the list to see their details.";
		dataGridView1->ClearSelection();
		txtStaffNo->Focus();
	}

	// ---- From the boxes to a Faculty object -------------------------------------------------
	String^ specialization;   // not edited on this form; kept so Describe() shows it

	/// Builds a Faculty object from the boxes and validates it. Shows the problem and
	/// returns nullptr if the data is not valid.
	Faculty^ ReadFaculty(bool showErrors) {
		Faculty^ f = gcnew Faculty();
		try {
			f->PersonId = globalPersonID;
			f->StaffNumber = txtStaffNo->Text->Trim();
			f->FirstName = txtFirstName->Text->Trim();
			f->LastName = txtLastName->Text->Trim();
			f->Gender = cboGender->SelectedIndex < 0 ? nullptr : cboGender->Text;
			f->Email = txtEmail->Text->Trim();          // the Email property checks the format itself
			f->Phone = txtPhone->Text->Trim();
			f->DepartmentId = cboDepartment->SelectedValue == nullptr ? 0 : Convert::ToInt32(cboDepartment->SelectedValue);
			f->AcademicRank = cboRank->Text;
			f->Specialization = specialization;
		}
		catch (ArgumentException^ ex) {
			if (showErrors)
				MessageBox::Show(ex->Message, "Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return nullptr;
		}
		if (!showErrors) return f;
		String^ error = f->Validate();   // virtual: Faculty::Validate() runs Person::Validate() first
		if (error != nullptr) {
			MessageBox::Show(error, "Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return nullptr;
		}
		return f;
	}

	/// True if a value is already used by another person (personId is the one being edited).
	bool Taken(String^ sql, String^ value, int personId) {
		MySqlCommand^ cmd = gcnew MySqlCommand(sql);
		cmd->Parameters->AddWithValue("@v", value);
		cmd->Parameters->AddWithValue("@id", personId);
		return Convert::ToInt32(Db::Scalar(cmd)) > 0;
	}

	/// Refuses duplicate staff numbers, e-mails and usernames with a clear message.
	bool NoDuplicates(Faculty^ f, String^ username) {
		String^ problem = nullptr;
		if (Taken("SELECT COUNT(*) FROM faculty WHERE staff_number = @v AND person_id <> @id", f->StaffNumber, f->PersonId))
			problem = "Staff number " + f->StaffNumber + " is already used by another lecturer.";
		else if (Taken("SELECT COUNT(*) FROM persons WHERE email = @v AND person_id <> @id", f->Email, f->PersonId))
			problem = "The e-mail " + f->Email + " is already used by someone else.";
		else if (username->Length > 0 &&
			Taken("SELECT COUNT(*) FROM user_accounts WHERE username = @v AND person_id <> @id", username, f->PersonId))
			problem = "The username " + username + " is already taken.";
		if (problem == nullptr) return true;
		MessageBox::Show(problem, "Duplicate", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		return false;
	}

	/// If "Head of department" is ticked and the department already has another head, ask first.
	bool ConfirmNewHead(Faculty^ f) {
		if (!chkHead->Checked) return true;
		MySqlCommand^ cmd = gcnew MySqlCommand(
			"SELECT CONCAT(p.first_name, ' ', p.last_name) FROM departments d JOIN persons p ON p.person_id = d.head_faculty_id "
			"WHERE d.department_id = @dept AND d.head_faculty_id <> @id");
		cmd->Parameters->AddWithValue("@dept", f->DepartmentId);
		cmd->Parameters->AddWithValue("@id", f->PersonId);
		Object^ current = Db::Scalar(cmd);
		if (current == nullptr) return true;
		return MessageBox::Show(current->ToString() + " is the current head of this department.\n\nMake "
			+ f->FullName + " the head instead?", "Head of Department", MessageBoxButtons::YesNo,
			MessageBoxIcon::Question) == System::Windows::Forms::DialogResult::Yes;
	}

	static Object^ NullIfEmpty(String^ text) {
		return String::IsNullOrWhiteSpace(text) ? (Object^)DBNull::Value : (Object^)text->Trim();
	}

	/// Runs one statement inside the open transaction, with every value from the Faculty object.
	MySqlCommand^ Run(String^ sql, MySqlConnection^ conn, MySqlTransaction^ tx, Faculty^ f) {
		MySqlCommand^ cmd = gcnew MySqlCommand(sql, conn, tx);
		cmd->Parameters->AddWithValue("@id", f->PersonId);
		cmd->Parameters->AddWithValue("@first", f->FirstName);
		cmd->Parameters->AddWithValue("@last", f->LastName);
		cmd->Parameters->AddWithValue("@gender", NullIfEmpty(f->Gender));
		cmd->Parameters->AddWithValue("@email", f->Email);
		cmd->Parameters->AddWithValue("@phone", NullIfEmpty(f->Phone));
		cmd->Parameters->AddWithValue("@number", f->StaffNumber);
		cmd->Parameters->AddWithValue("@dept", f->DepartmentId);
		cmd->Parameters->AddWithValue("@rank", f->AcademicRank);
		cmd->Parameters->AddWithValue("@hired", f->HireDate);
		cmd->Parameters->AddWithValue("@user", txtUsername->Text->Trim());
		cmd->Parameters->AddWithValue("@pwd", txtPassword->Text);
		cmd->Parameters->AddWithValue("@salt", Guid::NewGuid().ToString("N"));   // 32 random characters
		cmd->ExecuteNonQuery();
		return cmd;
	}

	// The password is stored exactly the way frmLogin checks it: SHA2(CONCAT(salt, password), 256)
	static String^ InsertAccount() {
		return "INSERT INTO user_accounts (person_id, username, password_salt, password_hash, role) "
			"VALUES (@id, @user, @salt, SHA2(CONCAT(@salt, @pwd), 256), 'Faculty')";
	}

	/// Head of department: first remove this lecturer as head anywhere, then set the new department.
	void SaveHead(MySqlConnection^ conn, MySqlTransaction^ tx, Faculty^ f) {
		Run("UPDATE departments SET head_faculty_id = NULL WHERE head_faculty_id = @id", conn, tx, f);
		if (chkHead->Checked)
			Run("UPDATE departments SET head_faculty_id = @id WHERE department_id = @dept", conn, tx, f);
	}

	// ---- Buttons ---------------------------------------------------------------------------
	private: System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e) {
		Faculty^ f = ReadFaculty(true);
		if (f == nullptr) return;
		if (txtUsername->Text->Trim() == "" || txtPassword->Text->Length < 6) {
			MessageBox::Show("Enter a username and a temporary password of at least 6 characters.",
				"Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		try {
			if (!NoDuplicates(f, txtUsername->Text->Trim()) || !ConfirmNewHead(f)) return;

			// persons -> faculty -> user_accounts (-> departments head): all saved, or none
			MySqlConnection^ conn = gcnew MySqlConnection(Db::ConnectionString);
			conn->Open();
			MySqlTransaction^ tx = conn->BeginTransaction();
			try {
				MySqlCommand^ cmd = Run("INSERT INTO persons (first_name, last_name, gender, email, phone, person_type) "
					"VALUES (@first, @last, @gender, @email, @phone, 'Faculty')", conn, tx, f);
				f->PersonId = Convert::ToInt32(cmd->LastInsertedId);   // the new person's id
				Run("INSERT INTO faculty (person_id, staff_number, department_id, academic_rank, hire_date) "
					"VALUES (@id, @number, @dept, @rank, @hired)", conn, tx, f);
				Run(InsertAccount(), conn, tx, f);
				SaveHead(conn, tx, f);
				tx->Commit();
			}
			catch (Exception^) {
				tx->Rollback();
				throw;
			}
			finally {
				conn->Close();
			}
			Db::Audit(user->UserId, "CREATE", "faculty", f->PersonId.ToString(), f->Describe());
			MessageBox::Show("Lecturer is saved successfully.\n\nThey can now sign in as \"" + txtUsername->Text->Trim()
				+ "\" with the temporary password.");
			LoadData();
			ClearForm();
		}
		catch (Exception^ ex) {
			MessageBox::Show(Db::FriendlyError(ex), "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	private: System::Void dataGridView1_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
		if (e->RowIndex < 0) return;
		DataGridViewRow^ row = dataGridView1->Rows[e->RowIndex];
		globalPersonID = Convert::ToInt32(row->Cells["ID"]->Value);
		txtStaffNo->Text = row->Cells["Staff No."]->Value->ToString();
		txtFirstName->Text = row->Cells["first_name"]->Value->ToString();
		txtLastName->Text = row->Cells["last_name"]->Value->ToString();
		cboGender->SelectedItem = row->Cells["gender"]->Value == DBNull::Value ? nullptr : row->Cells["gender"]->Value->ToString();
		txtEmail->Text = row->Cells["E-mail"]->Value->ToString();
		txtPhone->Text = row->Cells["phone"]->Value->ToString();
		cboDepartment->SelectedValue = row->Cells["department_id"]->Value;
		cboRank->SelectedItem = row->Cells["Rank"]->Value->ToString();
		txtUsername->Text = row->Cells["Username"]->Value->ToString();
		txtPassword->Text = "";
		chkHead->Checked = row->Cells["Head of"]->Value->ToString()->Length > 0;
		specialization = row->Cells["specialization"]->Value->ToString();

		// Polymorphism: Describe() is virtual - this calls Faculty's version, which builds on Person's
		Faculty^ f = ReadFaculty(false);
		lblDescribe->Text = f == nullptr ? "" : f->Describe();
	}

	private: System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalPersonID == 0) {
			MessageBox::Show("Select a lecturer in the list first", "Select Lecturer");
			return;
		}
		Faculty^ f = ReadFaculty(true);
		if (f == nullptr) return;
		String^ username = txtUsername->Text->Trim();
		if (txtPassword->Text->Length > 0 && txtPassword->Text->Length < 6) {
			MessageBox::Show("A new password must have at least 6 characters (leave it empty to keep the old one).",
				"Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		try {
			if (!NoDuplicates(f, username) || !ConfirmNewHead(f)) return;
			MySqlCommand^ check = gcnew MySqlCommand("SELECT COUNT(*) FROM user_accounts WHERE person_id = @id");
			check->Parameters->AddWithValue("@id", f->PersonId);
			bool hasAccount = Convert::ToInt32(Db::Scalar(check)) > 0;

			MySqlConnection^ conn = gcnew MySqlConnection(Db::ConnectionString);
			conn->Open();
			MySqlTransaction^ tx = conn->BeginTransaction();
			try {
				Run("UPDATE persons SET first_name = @first, last_name = @last, gender = @gender, email = @email, "
					"phone = @phone WHERE person_id = @id", conn, tx, f);
				Run("UPDATE faculty SET staff_number = @number, department_id = @dept, academic_rank = @rank "
					"WHERE person_id = @id", conn, tx, f);
				// Login account: rename it, reset the password if one was typed, or create it if missing
				if (hasAccount && username->Length > 0)
					Run("UPDATE user_accounts SET username = @user WHERE person_id = @id", conn, tx, f);
				if (hasAccount && txtPassword->Text->Length > 0)
					Run("UPDATE user_accounts SET password_salt = @salt, password_hash = SHA2(CONCAT(@salt, @pwd), 256) "
						"WHERE person_id = @id", conn, tx, f);
				if (!hasAccount && username->Length > 0 && txtPassword->Text->Length > 0)
					Run(InsertAccount(), conn, tx, f);
				SaveHead(conn, tx, f);
				tx->Commit();
			}
			catch (Exception^) {
				tx->Rollback();
				throw;
			}
			finally {
				conn->Close();
			}
			Db::Audit(user->UserId, "UPDATE", "faculty", f->PersonId.ToString(), f->Describe());
			MessageBox::Show("Update is successful");
			LoadData();
			ClearForm();
		}
		catch (Exception^ ex) {
			MessageBox::Show(Db::FriendlyError(ex), "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	// A lecturer who teaches classes or heads a department is never deleted
	private: System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalPersonID == 0) {
			MessageBox::Show("Select a lecturer in the list first", "Select Lecturer");
			return;
		}
		try {
			MySqlCommand^ teaches = gcnew MySqlCommand("SELECT COUNT(*) FROM course_offerings WHERE faculty_id = @id");
			teaches->Parameters->AddWithValue("@id", globalPersonID);
			if (Convert::ToInt32(Db::Scalar(teaches)) > 0) {
				MessageBox::Show("This lecturer teaches course offerings and cannot be deleted.\n\n"
					"Give those classes to another lecturer first (System Setup > Semesters & Course Offerings).",
					"Delete Lecturer", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			MySqlCommand^ heads = gcnew MySqlCommand("SELECT GROUP_CONCAT(code) FROM departments WHERE head_faculty_id = @id");
			heads->Parameters->AddWithValue("@id", globalPersonID);
			Object^ dept = Db::Scalar(heads);
			if (dept != nullptr) {
				MessageBox::Show("This lecturer is head of the " + dept->ToString() + " department and cannot be deleted.\n\n"
					"Make another lecturer the head first.", "Delete Lecturer", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			if (MessageBox::Show("Delete the lecturer \"" + txtFirstName->Text + " " + txtLastName->Text
				+ "\" and their login account?", "Confirm Delete",
				MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes)
				return;

			MySqlConnection^ conn = gcnew MySqlConnection(Db::ConnectionString);
			conn->Open();
			MySqlTransaction^ tx = conn->BeginTransaction();
			try {
				for each (String^ sql in gcnew cli::array<String^>{
					"DELETE FROM user_accounts WHERE person_id = @id",
					"DELETE FROM faculty WHERE person_id = @id",
					"DELETE FROM persons WHERE person_id = @id" }) {
					MySqlCommand^ cmd = gcnew MySqlCommand(sql, conn, tx);
					cmd->Parameters->AddWithValue("@id", globalPersonID);
					cmd->ExecuteNonQuery();
				}
				tx->Commit();
			}
			catch (Exception^) {
				tx->Rollback();
				throw;
			}
			finally {
				conn->Close();
			}
			Db::Audit(user->UserId, "DELETE", "faculty", globalPersonID.ToString(), txtStaffNo->Text);
			MessageBox::Show("The lecturer is deleted successfully");
			LoadData();
			ClearForm();
		}
		catch (Exception^ ex) {
			MessageBox::Show(Db::FriendlyError(ex), "Delete Lecturer", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	// Filter the grid as the user types (staff number, name or department)
	private: System::Void txtSearch_TextChanged(System::Object^ sender, System::EventArgs^ e) {
		DataTable^ dt = dynamic_cast<DataTable^>(dataGridView1->DataSource);
		if (dt == nullptr) return;
		String^ text = txtSearch->Text->Trim()->Replace("'", "''")->Replace("[", "")->Replace("%", "")->Replace("*", "");
		dt->DefaultView->RowFilter = text == "" ? "" :
			String::Format("[Staff No.] LIKE '%{0}%' OR Name LIKE '%{0}%' OR Department LIKE '%{0}%'", text);
	}

	private: System::Void btnClear_Click(System::Object^ sender, System::EventArgs^ e) {
		ClearForm();
	}

	private: System::Void btnClose_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	};
}
