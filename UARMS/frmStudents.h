#pragma once
#include "Placeholder.h"
#include "User.h"
#include "Db.h"
#include "Student.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySql::Data::MySqlClient;

	/// <summary>
	/// Register Students (admin only).
	/// Save creates the person, the student record and a login account (role Student) in one
	/// transaction. The boxes are first turned into a Student object, and its Validate() method
	/// (inherited from Person and extended in Student) decides whether the data can be saved.
	/// Clicking a row shows student->Describe() - polymorphism in action.
	/// A student with registrations or fee payments cannot be deleted: set the status to Withdrawn.
	/// </summary>
	public ref class frmStudents : public System::Windows::Forms::Form
	{
		User^ user;
		int globalPersonID = 0;   // person_id of the student selected in the grid (0 = none)

	public:
		frmStudents(User^ user)
		{
			InitializeComponent();
			this->user = user;
			Placeholder::Set(txtStudentNo, L"e.g. 2026-0010");
			Placeholder::Set(txtFirstName, L"Type the first name");
			Placeholder::Set(txtLastName, L"Type the last name");
			Placeholder::Set(txtEmail, L"e.g. name@ashesi.edu.gh");
			Placeholder::Set(txtPhone, L"e.g. 024 123 4567");
			Placeholder::Set(txtAddress, L"Home or postal address (optional)");
			Placeholder::Set(txtUsername, L"Login name, e.g. jdoe");
			Placeholder::Set(txtPassword, L"At least 6 characters (only when adding)");
			Placeholder::Set(txtSearch, L"Search by student number or name");

			// Security: only the admin may open this form (checked here, not only in the menu)
			if (user == nullptr || !user->IsAdmin) {
				MessageBox::Show("Only the administrator can register students.", "Access Denied",
					MessageBoxButtons::OK, MessageBoxIcon::Stop);
				this->Load += gcnew EventHandler(this, &frmStudents::CloseForm);
				return;
			}
			cboGender->Items->AddRange(gcnew cli::array<Object^>{ "Male", "Female", "Other" });
			cboStatus->Items->AddRange(gcnew cli::array<Object^>{ "Active", "Suspended", "Graduated", "Withdrawn" });
			LoadProgrammes();
			LoadData();
			ClearForm();
		}

	protected:
		~frmStudents()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ lblStudentNo;
	private: System::Windows::Forms::TextBox^ txtStudentNo;
	private: System::Windows::Forms::Label^ lblProgramme;
	private: System::Windows::Forms::ComboBox^ cboProgramme;
	private: System::Windows::Forms::Label^ lblFirstName;
	private: System::Windows::Forms::TextBox^ txtFirstName;
	private: System::Windows::Forms::Label^ lblLastName;
	private: System::Windows::Forms::TextBox^ txtLastName;
	private: System::Windows::Forms::Label^ lblGender;
	private: System::Windows::Forms::ComboBox^ cboGender;
	private: System::Windows::Forms::Label^ lblDob;
	private: System::Windows::Forms::DateTimePicker^ dtpDob;
	private: System::Windows::Forms::Label^ lblEmail;
	private: System::Windows::Forms::TextBox^ txtEmail;
	private: System::Windows::Forms::Label^ lblPhone;
	private: System::Windows::Forms::TextBox^ txtPhone;
	private: System::Windows::Forms::Label^ lblAddress;
	private: System::Windows::Forms::TextBox^ txtAddress;
	private: System::Windows::Forms::Label^ lblYear;
	private: System::Windows::Forms::NumericUpDown^ numYear;
	private: System::Windows::Forms::Label^ lblStatus;
	private: System::Windows::Forms::ComboBox^ cboStatus;
	private: System::Windows::Forms::Label^ lblUsername;
	private: System::Windows::Forms::TextBox^ txtUsername;
	private: System::Windows::Forms::Label^ lblPassword;
	private: System::Windows::Forms::TextBox^ txtPassword;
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
			this->lblStudentNo = (gcnew System::Windows::Forms::Label());
			this->txtStudentNo = (gcnew System::Windows::Forms::TextBox());
			this->lblProgramme = (gcnew System::Windows::Forms::Label());
			this->cboProgramme = (gcnew System::Windows::Forms::ComboBox());
			this->lblFirstName = (gcnew System::Windows::Forms::Label());
			this->txtFirstName = (gcnew System::Windows::Forms::TextBox());
			this->lblLastName = (gcnew System::Windows::Forms::Label());
			this->txtLastName = (gcnew System::Windows::Forms::TextBox());
			this->lblGender = (gcnew System::Windows::Forms::Label());
			this->cboGender = (gcnew System::Windows::Forms::ComboBox());
			this->lblDob = (gcnew System::Windows::Forms::Label());
			this->dtpDob = (gcnew System::Windows::Forms::DateTimePicker());
			this->lblEmail = (gcnew System::Windows::Forms::Label());
			this->txtEmail = (gcnew System::Windows::Forms::TextBox());
			this->lblPhone = (gcnew System::Windows::Forms::Label());
			this->txtPhone = (gcnew System::Windows::Forms::TextBox());
			this->lblAddress = (gcnew System::Windows::Forms::Label());
			this->txtAddress = (gcnew System::Windows::Forms::TextBox());
			this->lblYear = (gcnew System::Windows::Forms::Label());
			this->numYear = (gcnew System::Windows::Forms::NumericUpDown());
			this->lblStatus = (gcnew System::Windows::Forms::Label());
			this->cboStatus = (gcnew System::Windows::Forms::ComboBox());
			this->lblUsername = (gcnew System::Windows::Forms::Label());
			this->txtUsername = (gcnew System::Windows::Forms::TextBox());
			this->lblPassword = (gcnew System::Windows::Forms::Label());
			this->txtPassword = (gcnew System::Windows::Forms::TextBox());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnDelete = (gcnew System::Windows::Forms::Button());
			this->btnClear = (gcnew System::Windows::Forms::Button());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			this->lblDescribe = (gcnew System::Windows::Forms::Label());
			this->lblSearch = (gcnew System::Windows::Forms::Label());
			this->txtSearch = (gcnew System::Windows::Forms::TextBox());
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numYear))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			this->SuspendLayout();
			//
			// lblStudentNo
			//
			this->lblStudentNo->AutoSize = true;
			this->lblStudentNo->Text = L"Student No.:";
			this->lblStudentNo->Location = System::Drawing::Point(30, 23);
			this->lblStudentNo->Name = L"lblStudentNo";
			this->lblStudentNo->Size = System::Drawing::Size(96, 23);
			this->lblStudentNo->TabIndex = 0;
			//
			// txtStudentNo
			//
			this->txtStudentNo->MaxLength = 20;
			this->txtStudentNo->Location = System::Drawing::Point(165, 20);
			this->txtStudentNo->Name = L"txtStudentNo";
			this->txtStudentNo->Size = System::Drawing::Size(300, 30);
			this->txtStudentNo->TabIndex = 1;
			//
			// lblProgramme
			//
			this->lblProgramme->AutoSize = true;
			this->lblProgramme->Text = L"Programme:";
			this->lblProgramme->Location = System::Drawing::Point(490, 23);
			this->lblProgramme->Name = L"lblProgramme";
			this->lblProgramme->Size = System::Drawing::Size(80, 23);
			this->lblProgramme->TabIndex = 2;
			//
			// cboProgramme
			//
			this->cboProgramme->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboProgramme->Location = System::Drawing::Point(625, 20);
			this->cboProgramme->Name = L"cboProgramme";
			this->cboProgramme->Size = System::Drawing::Size(300, 31);
			this->cboProgramme->TabIndex = 3;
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
			// lblDob
			//
			this->lblDob->AutoSize = true;
			this->lblDob->Text = L"Date of Birth:";
			this->lblDob->Location = System::Drawing::Point(490, 103);
			this->lblDob->Name = L"lblDob";
			this->lblDob->Size = System::Drawing::Size(112, 23);
			this->lblDob->TabIndex = 10;
			//
			// dtpDob
			//
			this->dtpDob->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dtpDob->ShowCheckBox = true;
			this->dtpDob->Checked = false;
			this->dtpDob->Location = System::Drawing::Point(625, 100);
			this->dtpDob->Name = L"dtpDob";
			this->dtpDob->Size = System::Drawing::Size(300, 30);
			this->dtpDob->TabIndex = 11;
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
			// lblAddress
			//
			this->lblAddress->AutoSize = true;
			this->lblAddress->Text = L"Address:";
			this->lblAddress->Location = System::Drawing::Point(30, 183);
			this->lblAddress->Name = L"lblAddress";
			this->lblAddress->Size = System::Drawing::Size(64, 23);
			this->lblAddress->TabIndex = 16;
			//
			// txtAddress
			//
			this->txtAddress->MaxLength = 255;
			this->txtAddress->Location = System::Drawing::Point(165, 180);
			this->txtAddress->Name = L"txtAddress";
			this->txtAddress->Size = System::Drawing::Size(760, 30);
			this->txtAddress->TabIndex = 17;
			//
			// lblYear
			//
			this->lblYear->AutoSize = true;
			this->lblYear->Text = L"Admission Year:";
			this->lblYear->Location = System::Drawing::Point(30, 223);
			this->lblYear->Name = L"lblYear";
			this->lblYear->Size = System::Drawing::Size(120, 23);
			this->lblYear->TabIndex = 18;
			//
			// numYear
			//
			this->numYear->Minimum = System::Decimal(gcnew cli::array<System::Int32>(4){2000, 0, 0, 0});
			this->numYear->Maximum = System::Decimal(gcnew cli::array<System::Int32>(4){2100, 0, 0, 0});
			this->numYear->Value = System::Decimal(gcnew cli::array<System::Int32>(4){2026, 0, 0, 0});
			this->numYear->Location = System::Drawing::Point(165, 220);
			this->numYear->Name = L"numYear";
			this->numYear->Size = System::Drawing::Size(120, 30);
			this->numYear->TabIndex = 19;
			//
			// lblStatus
			//
			this->lblStatus->AutoSize = true;
			this->lblStatus->Text = L"Status:";
			this->lblStatus->Location = System::Drawing::Point(490, 223);
			this->lblStatus->Name = L"lblStatus";
			this->lblStatus->Size = System::Drawing::Size(56, 23);
			this->lblStatus->TabIndex = 20;
			//
			// cboStatus
			//
			this->cboStatus->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboStatus->Location = System::Drawing::Point(625, 220);
			this->cboStatus->Name = L"cboStatus";
			this->cboStatus->Size = System::Drawing::Size(300, 31);
			this->cboStatus->TabIndex = 21;
			//
			// lblUsername
			//
			this->lblUsername->AutoSize = true;
			this->lblUsername->Text = L"Username:";
			this->lblUsername->Location = System::Drawing::Point(30, 263);
			this->lblUsername->Name = L"lblUsername";
			this->lblUsername->Size = System::Drawing::Size(72, 23);
			this->lblUsername->TabIndex = 22;
			//
			// txtUsername
			//
			this->txtUsername->CharacterCasing = System::Windows::Forms::CharacterCasing::Lower;
			this->txtUsername->MaxLength = 50;
			this->txtUsername->Location = System::Drawing::Point(165, 260);
			this->txtUsername->Name = L"txtUsername";
			this->txtUsername->Size = System::Drawing::Size(300, 30);
			this->txtUsername->TabIndex = 23;
			//
			// lblPassword
			//
			this->lblPassword->AutoSize = true;
			this->lblPassword->Text = L"Temp. Password:";
			this->lblPassword->Location = System::Drawing::Point(490, 263);
			this->lblPassword->Name = L"lblPassword";
			this->lblPassword->Size = System::Drawing::Size(120, 23);
			this->lblPassword->TabIndex = 24;
			//
			// txtPassword
			//
			this->txtPassword->MaxLength = 50;
			this->txtPassword->Location = System::Drawing::Point(625, 260);
			this->txtPassword->Name = L"txtPassword";
			this->txtPassword->Size = System::Drawing::Size(300, 30);
			this->txtPassword->TabIndex = 25;
			//
			// btnSave
			//
			this->btnSave->BackColor = System::Drawing::Color::Maroon;
			this->btnSave->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnSave->ForeColor = System::Drawing::Color::White;
			this->btnSave->Text = L"Save";
			this->btnSave->UseVisualStyleBackColor = false;
			this->btnSave->Click += gcnew System::EventHandler(this, &frmStudents::btnSave_Click);
			this->btnSave->Location = System::Drawing::Point(165, 305);
			this->btnSave->Name = L"btnSave";
			this->btnSave->Size = System::Drawing::Size(110, 34);
			this->btnSave->TabIndex = 26;
			//
			// btnUpdate
			//
			this->btnUpdate->BackColor = System::Drawing::Color::White;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = false;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmStudents::btnUpdate_Click);
			this->btnUpdate->Location = System::Drawing::Point(290, 305);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(110, 34);
			this->btnUpdate->TabIndex = 27;
			//
			// btnDelete
			//
			this->btnDelete->BackColor = System::Drawing::Color::White;
			this->btnDelete->Text = L"Delete";
			this->btnDelete->UseVisualStyleBackColor = false;
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmStudents::btnDelete_Click);
			this->btnDelete->Location = System::Drawing::Point(415, 305);
			this->btnDelete->Name = L"btnDelete";
			this->btnDelete->Size = System::Drawing::Size(110, 34);
			this->btnDelete->TabIndex = 28;
			//
			// btnClear
			//
			this->btnClear->BackColor = System::Drawing::Color::White;
			this->btnClear->Text = L"Clear";
			this->btnClear->UseVisualStyleBackColor = false;
			this->btnClear->Click += gcnew System::EventHandler(this, &frmStudents::btnClear_Click);
			this->btnClear->Location = System::Drawing::Point(540, 305);
			this->btnClear->Name = L"btnClear";
			this->btnClear->Size = System::Drawing::Size(110, 34);
			this->btnClear->TabIndex = 29;
			//
			// btnClose
			//
			this->btnClose->BackColor = System::Drawing::Color::White;
			this->btnClose->Text = L"Close";
			this->btnClose->UseVisualStyleBackColor = false;
			this->btnClose->Click += gcnew System::EventHandler(this, &frmStudents::btnClose_Click);
			this->btnClose->Location = System::Drawing::Point(665, 305);
			this->btnClose->Name = L"btnClose";
			this->btnClose->Size = System::Drawing::Size(110, 34);
			this->btnClose->TabIndex = 30;
			//
			// lblDescribe
			//
			this->lblDescribe->AutoSize = true;
			this->lblDescribe->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->lblDescribe->ForeColor = System::Drawing::Color::Maroon;
			this->lblDescribe->Text = L"Click a student in the list to see their details.";
			this->lblDescribe->Location = System::Drawing::Point(30, 375);
			this->lblDescribe->Name = L"lblDescribe";
			this->lblDescribe->Size = System::Drawing::Size(900, 23);
			this->lblDescribe->TabIndex = 31;
			//
			// lblSearch
			//
			this->lblSearch->AutoSize = true;
			this->lblSearch->Text = L"Search:";
			this->lblSearch->Location = System::Drawing::Point(30, 418);
			this->lblSearch->Name = L"lblSearch";
			this->lblSearch->Size = System::Drawing::Size(56, 23);
			this->lblSearch->TabIndex = 32;
			//
			// txtSearch
			//
			this->txtSearch->Location = System::Drawing::Point(165, 415);
			this->txtSearch->Name = L"txtSearch";
			this->txtSearch->Size = System::Drawing::Size(400, 30);
			this->txtSearch->TextChanged += gcnew System::EventHandler(this, &frmStudents::txtSearch_TextChanged);
			this->txtSearch->TabIndex = 33;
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
			this->dataGridView1->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmStudents::dataGridView1_CellClick);
			this->dataGridView1->Location = System::Drawing::Point(30, 460);
			this->dataGridView1->Name = L"dataGridView1";
			this->dataGridView1->Size = System::Drawing::Size(900, 235);
			this->dataGridView1->TabIndex = 34;
			//
			// frmStudents
			//
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 23);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::WhiteSmoke;
			this->ClientSize = System::Drawing::Size(960, 715);
			this->Controls->Add(this->dataGridView1);
			this->Controls->Add(this->txtSearch);
			this->Controls->Add(this->lblSearch);
			this->Controls->Add(this->lblDescribe);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->txtPassword);
			this->Controls->Add(this->lblPassword);
			this->Controls->Add(this->txtUsername);
			this->Controls->Add(this->lblUsername);
			this->Controls->Add(this->cboStatus);
			this->Controls->Add(this->lblStatus);
			this->Controls->Add(this->numYear);
			this->Controls->Add(this->lblYear);
			this->Controls->Add(this->txtAddress);
			this->Controls->Add(this->lblAddress);
			this->Controls->Add(this->txtPhone);
			this->Controls->Add(this->lblPhone);
			this->Controls->Add(this->txtEmail);
			this->Controls->Add(this->lblEmail);
			this->Controls->Add(this->dtpDob);
			this->Controls->Add(this->lblDob);
			this->Controls->Add(this->cboGender);
			this->Controls->Add(this->lblGender);
			this->Controls->Add(this->txtLastName);
			this->Controls->Add(this->lblLastName);
			this->Controls->Add(this->txtFirstName);
			this->Controls->Add(this->lblFirstName);
			this->Controls->Add(this->cboProgramme);
			this->Controls->Add(this->lblProgramme);
			this->Controls->Add(this->txtStudentNo);
			this->Controls->Add(this->lblStudentNo);
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmStudents";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Register Students";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numYear))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	void CloseForm(Object^, EventArgs^) { this->Close(); }

	// ---- Loading --------------------------------------------------------------------------
	void LoadProgrammes() {
		try {
			cboProgramme->DataSource = Db::Fill(
				"SELECT programme_id, CONCAT(code, ' - ', name) AS display, duration_years "
				"FROM programmes WHERE is_active = 1 ORDER BY code");
			cboProgramme->DisplayMember = "display";
			cboProgramme->ValueMember = "programme_id";
			cboProgramme->SelectedIndex = -1;
		}
		catch (Exception^ ex) {
			MessageBox::Show(Db::FriendlyError(ex), "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	void LoadData() {
		try {
			dataGridView1->DataSource = Db::Fill(
				"SELECT p.person_id AS 'ID', s.student_number AS 'Student No.', "
				"       CONCAT(p.first_name, ' ', p.last_name) AS 'Name', pr.code AS 'Programme', "
				"       s.admission_year AS 'Year', s.status AS 'Status', p.email AS 'E-mail', u.username AS 'Username', "
				"       p.first_name, p.last_name, p.gender, p.date_of_birth, p.phone, p.address, s.programme_id "
				"FROM students s JOIN persons p ON p.person_id = s.person_id "
				"JOIN programmes pr ON pr.programme_id = s.programme_id "
				"LEFT JOIN user_accounts u ON u.person_id = p.person_id "
				"ORDER BY s.student_number");
			// hidden columns: used to fill the boxes when a row is clicked
			for each (String^ col in gcnew cli::array<String^>{ "ID", "first_name", "last_name", "gender",
				"date_of_birth", "phone", "address", "programme_id" })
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
		txtStudentNo->Text = "";
		txtFirstName->Text = "";
		txtLastName->Text = "";
		cboGender->SelectedIndex = -1;
		dtpDob->Value = DateTime(2005, 1, 1);
		dtpDob->Checked = false;
		txtEmail->Text = "";
		txtPhone->Text = "";
		txtAddress->Text = "";
		cboProgramme->SelectedIndex = -1;
		numYear->Value = DateTime::Today.Year;
		cboStatus->SelectedIndex = 0;   // Active
		txtUsername->Text = "";
		txtPassword->Text = "";
		lblDescribe->Text = "Click a student in the list to see their details.";
		dataGridView1->ClearSelection();
		txtStudentNo->Focus();
	}

	// ---- From the boxes to a Student object ------------------------------------------------
	/// Builds a Student from the boxes and validates it. Shows the problem and returns
	/// nullptr if the data is not valid.
	Student^ ReadStudent() {
		Student^ s = gcnew Student();
		try {
			s->PersonId = globalPersonID;
			s->StudentNumber = txtStudentNo->Text->Trim();
			s->FirstName = txtFirstName->Text->Trim();
			s->LastName = txtLastName->Text->Trim();
			s->Gender = cboGender->SelectedIndex < 0 ? nullptr : cboGender->Text;
			if (dtpDob->Checked) s->DateOfBirth = dtpDob->Value.Date;
			s->Email = txtEmail->Text->Trim();          // the Email property checks the format itself
			s->Phone = txtPhone->Text->Trim();
			s->Address = txtAddress->Text->Trim();
			s->ProgrammeId = cboProgramme->SelectedValue == nullptr ? 0 : Convert::ToInt32(cboProgramme->SelectedValue);
			s->AdmissionYear = Convert::ToInt32(numYear->Value);
			int years = 4;
			if (cboProgramme->SelectedItem != nullptr)
				years = Convert::ToInt32(safe_cast<DataRowView^>(cboProgramme->SelectedItem)["duration_years"]);
			s->ExpectedGraduationYear = s->AdmissionYear + years;
			s->Status = cboStatus->Text;
		}
		catch (ArgumentException^ ex) {
			MessageBox::Show(ex->Message, "Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return nullptr;
		}
		String^ error = s->Validate();   // virtual: Student::Validate() runs Person::Validate() first
		if (error != nullptr) {
			MessageBox::Show(error, "Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return nullptr;
		}
		return s;
	}

	/// True if a value is already used by another person (personId is the one being edited).
	bool Taken(String^ sql, String^ value, int personId) {
		MySqlCommand^ cmd = gcnew MySqlCommand(sql);
		cmd->Parameters->AddWithValue("@v", value);
		cmd->Parameters->AddWithValue("@id", personId);
		return Convert::ToInt32(Db::Scalar(cmd)) > 0;
	}

	/// Refuses duplicate student numbers, e-mails and usernames with a clear message.
	bool NoDuplicates(Student^ s, String^ username) {
		String^ problem = nullptr;
		if (Taken("SELECT COUNT(*) FROM students WHERE student_number = @v AND person_id <> @id", s->StudentNumber, s->PersonId))
			problem = "Student number " + s->StudentNumber + " is already used by another student.";
		else if (Taken("SELECT COUNT(*) FROM persons WHERE email = @v AND person_id <> @id", s->Email, s->PersonId))
			problem = "The e-mail " + s->Email + " is already used by someone else.";
		else if (username->Length > 0 &&
			Taken("SELECT COUNT(*) FROM user_accounts WHERE username = @v AND person_id <> @id", username, s->PersonId))
			problem = "The username " + username + " is already taken.";
		if (problem == nullptr) return true;
		MessageBox::Show(problem, "Duplicate", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		return false;
	}

	static Object^ NullIfEmpty(String^ text) {
		return String::IsNullOrWhiteSpace(text) ? (Object^)DBNull::Value : (Object^)text->Trim();
	}

	/// Parameters for the persons and students tables, taken from the Student object.
	void AddParameters(MySqlCommand^ cmd, Student^ s) {
		cmd->Parameters->AddWithValue("@first", s->FirstName);
		cmd->Parameters->AddWithValue("@last", s->LastName);
		cmd->Parameters->AddWithValue("@dob", dtpDob->Checked ? (Object^)s->DateOfBirth : (Object^)DBNull::Value);
		cmd->Parameters->AddWithValue("@gender", NullIfEmpty(s->Gender));
		cmd->Parameters->AddWithValue("@email", s->Email);
		cmd->Parameters->AddWithValue("@phone", NullIfEmpty(s->Phone));
		cmd->Parameters->AddWithValue("@address", NullIfEmpty(s->Address));
		cmd->Parameters->AddWithValue("@number", s->StudentNumber);
		cmd->Parameters->AddWithValue("@prog", s->ProgrammeId);
		cmd->Parameters->AddWithValue("@year", s->AdmissionYear);
		cmd->Parameters->AddWithValue("@grad", s->ExpectedGraduationYear);
		cmd->Parameters->AddWithValue("@status", s->Status);
	}

	/// Runs one statement inside the open transaction.
	MySqlCommand^ Run(String^ sql, MySqlConnection^ conn, MySqlTransaction^ tx, Student^ s) {
		MySqlCommand^ cmd = gcnew MySqlCommand(sql, conn, tx);
		AddParameters(cmd, s);
		cmd->Parameters->AddWithValue("@id", s->PersonId);
		cmd->Parameters->AddWithValue("@user", txtUsername->Text->Trim());
		cmd->Parameters->AddWithValue("@pwd", txtPassword->Text);
		cmd->Parameters->AddWithValue("@salt", Guid::NewGuid().ToString("N"));   // 32 random characters
		cmd->ExecuteNonQuery();
		return cmd;
	}

	// The password is stored exactly the way frmLogin checks it: SHA2(CONCAT(salt, password), 256)
	static String^ InsertAccount() {
		return "INSERT INTO user_accounts (person_id, username, password_salt, password_hash, role) "
			"VALUES (@id, @user, @salt, SHA2(CONCAT(@salt, @pwd), 256), 'Student')";
	}

	// ---- Buttons ---------------------------------------------------------------------------
	private: System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e) {
		Student^ s = ReadStudent();
		if (s == nullptr) return;
		if (txtUsername->Text->Trim() == "" || txtPassword->Text->Length < 6) {
			MessageBox::Show("Enter a username and a temporary password of at least 6 characters.",
				"Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		try {
			if (!NoDuplicates(s, txtUsername->Text->Trim())) return;

			// persons -> students -> user_accounts: all three are saved, or none
			MySqlConnection^ conn = gcnew MySqlConnection(Db::ConnectionString);
			conn->Open();
			MySqlTransaction^ tx = conn->BeginTransaction();
			try {
				MySqlCommand^ cmd = Run("INSERT INTO persons (first_name, last_name, date_of_birth, gender, email, "
					"phone, address, person_type) VALUES (@first, @last, @dob, @gender, @email, @phone, @address, 'Student')",
					conn, tx, s);
				s->PersonId = Convert::ToInt32(cmd->LastInsertedId);   // the new person's id
				Run("INSERT INTO students (person_id, student_number, programme_id, admission_year, expected_grad_year, "
					"status) VALUES (@id, @number, @prog, @year, @grad, @status)", conn, tx, s);
				Run(InsertAccount(), conn, tx, s);
				tx->Commit();
			}
			catch (Exception^) {
				tx->Rollback();
				throw;
			}
			finally {
				conn->Close();
			}
			Db::Audit(user->UserId, "CREATE", "students", s->PersonId.ToString(), s->Describe());
			MessageBox::Show("Student is saved successfully.\n\nThey can now sign in as \"" + txtUsername->Text->Trim()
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
		txtStudentNo->Text = row->Cells["Student No."]->Value->ToString();
		txtFirstName->Text = row->Cells["first_name"]->Value->ToString();
		txtLastName->Text = row->Cells["last_name"]->Value->ToString();
		cboGender->SelectedItem = row->Cells["gender"]->Value == DBNull::Value ? nullptr : row->Cells["gender"]->Value->ToString();
		if (row->Cells["date_of_birth"]->Value == DBNull::Value) {
			dtpDob->Checked = false;
		}
		else {
			dtpDob->Value = Convert::ToDateTime(row->Cells["date_of_birth"]->Value);
			dtpDob->Checked = true;
		}
		txtEmail->Text = row->Cells["E-mail"]->Value->ToString();
		txtPhone->Text = row->Cells["phone"]->Value->ToString();
		txtAddress->Text = row->Cells["address"]->Value->ToString();
		cboProgramme->SelectedValue = row->Cells["programme_id"]->Value;
		numYear->Value = Convert::ToDecimal(row->Cells["Year"]->Value);
		cboStatus->SelectedItem = row->Cells["Status"]->Value->ToString();
		txtUsername->Text = row->Cells["Username"]->Value->ToString();
		txtPassword->Text = "";

		// Polymorphism: Describe() is virtual - this calls Student's version, which builds on Person's
		Student^ s = ReadStudentQuietly();
		lblDescribe->Text = s == nullptr ? "" : s->Describe();
	}

	/// Same as ReadStudent but without messages (used only for the Describe() label).
	Student^ ReadStudentQuietly() {
		try {
			Student^ s = gcnew Student();
			s->FirstName = txtFirstName->Text->Trim();
			s->LastName = txtLastName->Text->Trim();
			s->StudentNumber = txtStudentNo->Text->Trim();
			s->AdmissionYear = Convert::ToInt32(numYear->Value);
			s->Status = cboStatus->Text;
			s->Email = txtEmail->Text->Trim();
			return s;
		}
		catch (Exception^) {
			return nullptr;
		}
	}

	private: System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalPersonID == 0) {
			MessageBox::Show("Select a student in the list first", "Select Student");
			return;
		}
		Student^ s = ReadStudent();
		if (s == nullptr) return;
		String^ username = txtUsername->Text->Trim();
		if (txtPassword->Text->Length > 0 && txtPassword->Text->Length < 6) {
			MessageBox::Show("A new password must have at least 6 characters (leave it empty to keep the old one).",
				"Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		try {
			if (!NoDuplicates(s, username)) return;
			MySqlCommand^ check = gcnew MySqlCommand("SELECT COUNT(*) FROM user_accounts WHERE person_id = @id");
			check->Parameters->AddWithValue("@id", s->PersonId);
			bool hasAccount = Convert::ToInt32(Db::Scalar(check)) > 0;

			MySqlConnection^ conn = gcnew MySqlConnection(Db::ConnectionString);
			conn->Open();
			MySqlTransaction^ tx = conn->BeginTransaction();
			try {
				Run("UPDATE persons SET first_name = @first, last_name = @last, date_of_birth = @dob, gender = @gender, "
					"email = @email, phone = @phone, address = @address WHERE person_id = @id", conn, tx, s);
				Run("UPDATE students SET student_number = @number, programme_id = @prog, admission_year = @year, "
					"expected_grad_year = @grad, status = @status WHERE person_id = @id", conn, tx, s);
				// Login account: rename it, reset the password if one was typed, or create it if missing
				if (hasAccount && username->Length > 0)
					Run("UPDATE user_accounts SET username = @user WHERE person_id = @id", conn, tx, s);
				if (hasAccount && txtPassword->Text->Length > 0)
					Run("UPDATE user_accounts SET password_salt = @salt, password_hash = SHA2(CONCAT(@salt, @pwd), 256) "
						"WHERE person_id = @id", conn, tx, s);
				if (!hasAccount && username->Length > 0 && txtPassword->Text->Length > 0)
					Run(InsertAccount(), conn, tx, s);
				tx->Commit();
			}
			catch (Exception^) {
				tx->Rollback();
				throw;
			}
			finally {
				conn->Close();
			}
			Db::Audit(user->UserId, "UPDATE", "students", s->PersonId.ToString(), s->Describe());
			MessageBox::Show("Update is successful");
			LoadData();
			ClearForm();
		}
		catch (Exception^ ex) {
			MessageBox::Show(Db::FriendlyError(ex), "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	// A student with academic or fee records is never deleted - the history must be kept
	private: System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalPersonID == 0) {
			MessageBox::Show("Select a student in the list first", "Select Student");
			return;
		}
		try {
			MySqlCommand^ check = gcnew MySqlCommand(
				"SELECT (SELECT COUNT(*) FROM enrollments WHERE student_id = @id) "
				"     + (SELECT COUNT(*) FROM grades g JOIN enrollments e ON e.enrollment_id = g.enrollment_id "
				"        WHERE e.student_id = @id) "
				"     + (SELECT COUNT(*) FROM fee_payments WHERE student_id = @id)");
			check->Parameters->AddWithValue("@id", globalPersonID);
			if (Convert::ToInt32(Db::Scalar(check)) > 0) {
				MessageBox::Show("This student has records. Set status to Withdrawn instead.", "Delete Student",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			if (MessageBox::Show("Delete the student \"" + txtStudentNo->Text + " - " + txtFirstName->Text + " "
				+ txtLastName->Text + "\" and their login account?", "Confirm Delete",
				MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes)
				return;

			MySqlConnection^ conn = gcnew MySqlConnection(Db::ConnectionString);
			conn->Open();
			MySqlTransaction^ tx = conn->BeginTransaction();
			try {
				for each (String^ sql in gcnew cli::array<String^>{
					"DELETE FROM user_accounts WHERE person_id = @id",
					"DELETE FROM students WHERE person_id = @id",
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
			Db::Audit(user->UserId, "DELETE", "students", globalPersonID.ToString(), txtStudentNo->Text);
			MessageBox::Show("The student is deleted successfully");
			LoadData();
			ClearForm();
		}
		catch (Exception^ ex) {
			MessageBox::Show(Db::FriendlyError(ex), "Delete Student", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	// Filter the grid as the user types (student number or name)
	private: System::Void txtSearch_TextChanged(System::Object^ sender, System::EventArgs^ e) {
		DataTable^ dt = dynamic_cast<DataTable^>(dataGridView1->DataSource);
		if (dt == nullptr) return;
		String^ text = txtSearch->Text->Trim()->Replace("'", "''")->Replace("[", "")->Replace("%", "")->Replace("*", "");
		dt->DefaultView->RowFilter = text == "" ? "" :
			String::Format("[Student No.] LIKE '%{0}%' OR Name LIKE '%{0}%'", text);
	}

	private: System::Void btnClear_Click(System::Object^ sender, System::EventArgs^ e) {
		ClearForm();
	}

	private: System::Void btnClose_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	};
}
