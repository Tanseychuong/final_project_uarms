#pragma once
#include "Placeholder.h"
#include "User.h"
#include "Db.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySql::Data::MySqlClient;

	/// <summary>
	/// Semesters & Course Offerings (admin only).
	/// Top: the semesters (academic year, term, dates, registration open/closed).
	/// Bottom: the course offerings of the selected semester (course, section, lecturer, capacity).
	/// A semester or offering that has registrations cannot be deleted.
	/// </summary>
	public ref class frmSemesters : public System::Windows::Forms::Form
	{
		User^ user;
		int globalSemesterID = 0;   // semester selected in the top grid (0 = none)
		int globalOfferingID = 0;   // offering selected in the bottom grid (0 = none)

	public:
		frmSemesters(User^ user)
		{
			InitializeComponent();
			this->user = user;
			Placeholder::Set(txtYear, L"e.g. 2027/2028");
			Placeholder::Set(txtSection, L"e.g. A");

			// Security: only the admin may open this form (checked here, not only in the menu)
			if (user == nullptr || !user->IsAdmin) {
				MessageBox::Show("Only the administrator can manage semesters.", "Access Denied",
					MessageBoxButtons::OK, MessageBoxIcon::Stop);
				this->Load += gcnew EventHandler(this, &frmSemesters::CloseForm);
				return;
			}
			cboTerm->Items->AddRange(gcnew cli::array<Object^>{ "Fall", "Spring", "Summer" });
			LoadLists();
			LoadSemesters();
			ClearSemester();
		}

	protected:
		~frmSemesters()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ lblSemesters;
	private: System::Windows::Forms::Label^ lblYear;
	private: System::Windows::Forms::TextBox^ txtYear;
	private: System::Windows::Forms::Label^ lblTerm;
	private: System::Windows::Forms::ComboBox^ cboTerm;
	private: System::Windows::Forms::Label^ lblStart;
	private: System::Windows::Forms::DateTimePicker^ dtpStart;
	private: System::Windows::Forms::Label^ lblEnd;
	private: System::Windows::Forms::DateTimePicker^ dtpEnd;
	private: System::Windows::Forms::CheckBox^ chkOpen;
	private: System::Windows::Forms::Button^ btnSaveSemester;
	private: System::Windows::Forms::Button^ btnUpdateSemester;
	private: System::Windows::Forms::Button^ btnDeleteSemester;
	private: System::Windows::Forms::Button^ btnClearSemester;
	private: System::Windows::Forms::DataGridView^ dgvSemesters;
	private: System::Windows::Forms::Label^ lblOfferings;
	private: System::Windows::Forms::Label^ lblCourse;
	private: System::Windows::Forms::ComboBox^ cboCourse;
	private: System::Windows::Forms::Label^ lblSection;
	private: System::Windows::Forms::TextBox^ txtSection;
	private: System::Windows::Forms::Label^ lblLecturer;
	private: System::Windows::Forms::ComboBox^ cboLecturer;
	private: System::Windows::Forms::Label^ lblCapacity;
	private: System::Windows::Forms::NumericUpDown^ numCapacity;
	private: System::Windows::Forms::Button^ btnSaveOffering;
	private: System::Windows::Forms::Button^ btnUpdateOffering;
	private: System::Windows::Forms::Button^ btnDeleteOffering;
	private: System::Windows::Forms::Button^ btnClearOffering;
	private: System::Windows::Forms::DataGridView^ dgvOfferings;
	private: System::Windows::Forms::Button^ btnClose;

	private:
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->lblSemesters = (gcnew System::Windows::Forms::Label());
			this->lblYear = (gcnew System::Windows::Forms::Label());
			this->txtYear = (gcnew System::Windows::Forms::TextBox());
			this->lblTerm = (gcnew System::Windows::Forms::Label());
			this->cboTerm = (gcnew System::Windows::Forms::ComboBox());
			this->lblStart = (gcnew System::Windows::Forms::Label());
			this->dtpStart = (gcnew System::Windows::Forms::DateTimePicker());
			this->lblEnd = (gcnew System::Windows::Forms::Label());
			this->dtpEnd = (gcnew System::Windows::Forms::DateTimePicker());
			this->chkOpen = (gcnew System::Windows::Forms::CheckBox());
			this->btnSaveSemester = (gcnew System::Windows::Forms::Button());
			this->btnUpdateSemester = (gcnew System::Windows::Forms::Button());
			this->btnDeleteSemester = (gcnew System::Windows::Forms::Button());
			this->btnClearSemester = (gcnew System::Windows::Forms::Button());
			this->dgvSemesters = (gcnew System::Windows::Forms::DataGridView());
			this->lblOfferings = (gcnew System::Windows::Forms::Label());
			this->lblCourse = (gcnew System::Windows::Forms::Label());
			this->cboCourse = (gcnew System::Windows::Forms::ComboBox());
			this->lblSection = (gcnew System::Windows::Forms::Label());
			this->txtSection = (gcnew System::Windows::Forms::TextBox());
			this->lblLecturer = (gcnew System::Windows::Forms::Label());
			this->cboLecturer = (gcnew System::Windows::Forms::ComboBox());
			this->lblCapacity = (gcnew System::Windows::Forms::Label());
			this->numCapacity = (gcnew System::Windows::Forms::NumericUpDown());
			this->btnSaveOffering = (gcnew System::Windows::Forms::Button());
			this->btnUpdateOffering = (gcnew System::Windows::Forms::Button());
			this->btnDeleteOffering = (gcnew System::Windows::Forms::Button());
			this->btnClearOffering = (gcnew System::Windows::Forms::Button());
			this->dgvOfferings = (gcnew System::Windows::Forms::DataGridView());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvSemesters))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numCapacity))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvOfferings))->BeginInit();
			this->SuspendLayout();
			//
			// lblSemesters
			//
			this->lblSemesters->AutoSize = true;
			this->lblSemesters->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->lblSemesters->Text = L"Semesters";
			this->lblSemesters->Location = System::Drawing::Point(30, 12);
			this->lblSemesters->Name = L"lblSemesters";
			this->lblSemesters->Size = System::Drawing::Size(72, 23);
			this->lblSemesters->TabIndex = 0;
			//
			// lblYear
			//
			this->lblYear->AutoSize = true;
			this->lblYear->Text = L"Academic Year:";
			this->lblYear->Location = System::Drawing::Point(30, 48);
			this->lblYear->Name = L"lblYear";
			this->lblYear->Size = System::Drawing::Size(112, 23);
			this->lblYear->TabIndex = 1;
			//
			// txtYear
			//
			this->txtYear->MaxLength = 9;
			this->txtYear->Location = System::Drawing::Point(165, 45);
			this->txtYear->Name = L"txtYear";
			this->txtYear->Size = System::Drawing::Size(300, 30);
			this->txtYear->TabIndex = 2;
			//
			// lblTerm
			//
			this->lblTerm->AutoSize = true;
			this->lblTerm->Text = L"Term:";
			this->lblTerm->Location = System::Drawing::Point(490, 48);
			this->lblTerm->Name = L"lblTerm";
			this->lblTerm->Size = System::Drawing::Size(40, 23);
			this->lblTerm->TabIndex = 3;
			//
			// cboTerm
			//
			this->cboTerm->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboTerm->Location = System::Drawing::Point(625, 45);
			this->cboTerm->Name = L"cboTerm";
			this->cboTerm->Size = System::Drawing::Size(300, 31);
			this->cboTerm->TabIndex = 4;
			//
			// lblStart
			//
			this->lblStart->AutoSize = true;
			this->lblStart->Text = L"Start Date:";
			this->lblStart->Location = System::Drawing::Point(30, 88);
			this->lblStart->Name = L"lblStart";
			this->lblStart->Size = System::Drawing::Size(88, 23);
			this->lblStart->TabIndex = 5;
			//
			// dtpStart
			//
			this->dtpStart->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dtpStart->Location = System::Drawing::Point(165, 85);
			this->dtpStart->Name = L"dtpStart";
			this->dtpStart->Size = System::Drawing::Size(300, 30);
			this->dtpStart->TabIndex = 6;
			//
			// lblEnd
			//
			this->lblEnd->AutoSize = true;
			this->lblEnd->Text = L"End Date:";
			this->lblEnd->Location = System::Drawing::Point(490, 88);
			this->lblEnd->Name = L"lblEnd";
			this->lblEnd->Size = System::Drawing::Size(72, 23);
			this->lblEnd->TabIndex = 7;
			//
			// dtpEnd
			//
			this->dtpEnd->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dtpEnd->Location = System::Drawing::Point(625, 85);
			this->dtpEnd->Name = L"dtpEnd";
			this->dtpEnd->Size = System::Drawing::Size(300, 30);
			this->dtpEnd->TabIndex = 8;
			//
			// chkOpen
			//
			this->chkOpen->AutoSize = true;
			this->chkOpen->Text = L"Registration open (students can register)";
			this->chkOpen->UseVisualStyleBackColor = true;
			this->chkOpen->Location = System::Drawing::Point(165, 125);
			this->chkOpen->Name = L"chkOpen";
			this->chkOpen->Size = System::Drawing::Size(399, 27);
			this->chkOpen->TabIndex = 9;
			//
			// btnSaveSemester
			//
			this->btnSaveSemester->BackColor = System::Drawing::Color::Maroon;
			this->btnSaveSemester->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnSaveSemester->ForeColor = System::Drawing::Color::White;
			this->btnSaveSemester->Text = L"Save";
			this->btnSaveSemester->UseVisualStyleBackColor = false;
			this->btnSaveSemester->Click += gcnew System::EventHandler(this, &frmSemesters::btnSaveSemester_Click);
			this->btnSaveSemester->Location = System::Drawing::Point(165, 160);
			this->btnSaveSemester->Name = L"btnSaveSemester";
			this->btnSaveSemester->Size = System::Drawing::Size(110, 34);
			this->btnSaveSemester->TabIndex = 10;
			//
			// btnUpdateSemester
			//
			this->btnUpdateSemester->BackColor = System::Drawing::Color::White;
			this->btnUpdateSemester->Text = L"Update";
			this->btnUpdateSemester->UseVisualStyleBackColor = false;
			this->btnUpdateSemester->Click += gcnew System::EventHandler(this, &frmSemesters::btnUpdateSemester_Click);
			this->btnUpdateSemester->Location = System::Drawing::Point(290, 160);
			this->btnUpdateSemester->Name = L"btnUpdateSemester";
			this->btnUpdateSemester->Size = System::Drawing::Size(110, 34);
			this->btnUpdateSemester->TabIndex = 11;
			//
			// btnDeleteSemester
			//
			this->btnDeleteSemester->BackColor = System::Drawing::Color::White;
			this->btnDeleteSemester->Text = L"Delete";
			this->btnDeleteSemester->UseVisualStyleBackColor = false;
			this->btnDeleteSemester->Click += gcnew System::EventHandler(this, &frmSemesters::btnDeleteSemester_Click);
			this->btnDeleteSemester->Location = System::Drawing::Point(415, 160);
			this->btnDeleteSemester->Name = L"btnDeleteSemester";
			this->btnDeleteSemester->Size = System::Drawing::Size(110, 34);
			this->btnDeleteSemester->TabIndex = 12;
			//
			// btnClearSemester
			//
			this->btnClearSemester->BackColor = System::Drawing::Color::White;
			this->btnClearSemester->Text = L"Clear";
			this->btnClearSemester->UseVisualStyleBackColor = false;
			this->btnClearSemester->Click += gcnew System::EventHandler(this, &frmSemesters::btnClearSemester_Click);
			this->btnClearSemester->Location = System::Drawing::Point(540, 160);
			this->btnClearSemester->Name = L"btnClearSemester";
			this->btnClearSemester->Size = System::Drawing::Size(110, 34);
			this->btnClearSemester->TabIndex = 13;
			//
			// dgvSemesters
			//
			this->dgvSemesters->AllowUserToAddRows = false;
			this->dgvSemesters->AllowUserToDeleteRows = false;
			this->dgvSemesters->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvSemesters->BackgroundColor = System::Drawing::Color::White;
			this->dgvSemesters->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvSemesters->MultiSelect = false;
			this->dgvSemesters->ReadOnly = true;
			this->dgvSemesters->RowHeadersVisible = false;
			this->dgvSemesters->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvSemesters->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmSemesters::dgvSemesters_CellClick);
			this->dgvSemesters->Location = System::Drawing::Point(30, 205);
			this->dgvSemesters->Name = L"dgvSemesters";
			this->dgvSemesters->Size = System::Drawing::Size(900, 150);
			this->dgvSemesters->TabIndex = 14;
			//
			// lblOfferings
			//
			this->lblOfferings->AutoSize = true;
			this->lblOfferings->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->lblOfferings->Text = L"Course offerings - click a semester above first";
			this->lblOfferings->Location = System::Drawing::Point(30, 372);
			this->lblOfferings->Name = L"lblOfferings";
			this->lblOfferings->Size = System::Drawing::Size(600, 23);
			this->lblOfferings->TabIndex = 15;
			//
			// lblCourse
			//
			this->lblCourse->AutoSize = true;
			this->lblCourse->Text = L"Course:";
			this->lblCourse->Location = System::Drawing::Point(30, 408);
			this->lblCourse->Name = L"lblCourse";
			this->lblCourse->Size = System::Drawing::Size(56, 23);
			this->lblCourse->TabIndex = 16;
			//
			// cboCourse
			//
			this->cboCourse->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboCourse->Location = System::Drawing::Point(165, 405);
			this->cboCourse->Name = L"cboCourse";
			this->cboCourse->Size = System::Drawing::Size(300, 31);
			this->cboCourse->TabIndex = 17;
			//
			// lblSection
			//
			this->lblSection->AutoSize = true;
			this->lblSection->Text = L"Section:";
			this->lblSection->Location = System::Drawing::Point(490, 408);
			this->lblSection->Name = L"lblSection";
			this->lblSection->Size = System::Drawing::Size(64, 23);
			this->lblSection->TabIndex = 18;
			//
			// txtSection
			//
			this->txtSection->CharacterCasing = System::Windows::Forms::CharacterCasing::Upper;
			this->txtSection->MaxLength = 5;
			this->txtSection->Location = System::Drawing::Point(625, 405);
			this->txtSection->Name = L"txtSection";
			this->txtSection->Size = System::Drawing::Size(80, 30);
			this->txtSection->TabIndex = 19;
			//
			// lblLecturer
			//
			this->lblLecturer->AutoSize = true;
			this->lblLecturer->Text = L"Lecturer:";
			this->lblLecturer->Location = System::Drawing::Point(30, 448);
			this->lblLecturer->Name = L"lblLecturer";
			this->lblLecturer->Size = System::Drawing::Size(72, 23);
			this->lblLecturer->TabIndex = 20;
			//
			// cboLecturer
			//
			this->cboLecturer->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboLecturer->Location = System::Drawing::Point(165, 445);
			this->cboLecturer->Name = L"cboLecturer";
			this->cboLecturer->Size = System::Drawing::Size(300, 31);
			this->cboLecturer->TabIndex = 21;
			//
			// lblCapacity
			//
			this->lblCapacity->AutoSize = true;
			this->lblCapacity->Text = L"Capacity:";
			this->lblCapacity->Location = System::Drawing::Point(490, 448);
			this->lblCapacity->Name = L"lblCapacity";
			this->lblCapacity->Size = System::Drawing::Size(72, 23);
			this->lblCapacity->TabIndex = 22;
			//
			// numCapacity
			//
			this->numCapacity->Minimum = System::Decimal(gcnew cli::array<System::Int32>(4){1, 0, 0, 0});
			this->numCapacity->Maximum = System::Decimal(gcnew cli::array<System::Int32>(4){500, 0, 0, 0});
			this->numCapacity->Value = System::Decimal(gcnew cli::array<System::Int32>(4){60, 0, 0, 0});
			this->numCapacity->Location = System::Drawing::Point(625, 445);
			this->numCapacity->Name = L"numCapacity";
			this->numCapacity->Size = System::Drawing::Size(100, 30);
			this->numCapacity->TabIndex = 23;
			//
			// btnSaveOffering
			//
			this->btnSaveOffering->BackColor = System::Drawing::Color::Maroon;
			this->btnSaveOffering->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnSaveOffering->ForeColor = System::Drawing::Color::White;
			this->btnSaveOffering->Text = L"Save";
			this->btnSaveOffering->UseVisualStyleBackColor = false;
			this->btnSaveOffering->Click += gcnew System::EventHandler(this, &frmSemesters::btnSaveOffering_Click);
			this->btnSaveOffering->Location = System::Drawing::Point(165, 485);
			this->btnSaveOffering->Name = L"btnSaveOffering";
			this->btnSaveOffering->Size = System::Drawing::Size(110, 34);
			this->btnSaveOffering->TabIndex = 24;
			//
			// btnUpdateOffering
			//
			this->btnUpdateOffering->BackColor = System::Drawing::Color::White;
			this->btnUpdateOffering->Text = L"Update";
			this->btnUpdateOffering->UseVisualStyleBackColor = false;
			this->btnUpdateOffering->Click += gcnew System::EventHandler(this, &frmSemesters::btnUpdateOffering_Click);
			this->btnUpdateOffering->Location = System::Drawing::Point(290, 485);
			this->btnUpdateOffering->Name = L"btnUpdateOffering";
			this->btnUpdateOffering->Size = System::Drawing::Size(110, 34);
			this->btnUpdateOffering->TabIndex = 25;
			//
			// btnDeleteOffering
			//
			this->btnDeleteOffering->BackColor = System::Drawing::Color::White;
			this->btnDeleteOffering->Text = L"Delete";
			this->btnDeleteOffering->UseVisualStyleBackColor = false;
			this->btnDeleteOffering->Click += gcnew System::EventHandler(this, &frmSemesters::btnDeleteOffering_Click);
			this->btnDeleteOffering->Location = System::Drawing::Point(415, 485);
			this->btnDeleteOffering->Name = L"btnDeleteOffering";
			this->btnDeleteOffering->Size = System::Drawing::Size(110, 34);
			this->btnDeleteOffering->TabIndex = 26;
			//
			// btnClearOffering
			//
			this->btnClearOffering->BackColor = System::Drawing::Color::White;
			this->btnClearOffering->Text = L"Clear";
			this->btnClearOffering->UseVisualStyleBackColor = false;
			this->btnClearOffering->Click += gcnew System::EventHandler(this, &frmSemesters::btnClearOffering_Click);
			this->btnClearOffering->Location = System::Drawing::Point(540, 485);
			this->btnClearOffering->Name = L"btnClearOffering";
			this->btnClearOffering->Size = System::Drawing::Size(110, 34);
			this->btnClearOffering->TabIndex = 27;
			//
			// dgvOfferings
			//
			this->dgvOfferings->AllowUserToAddRows = false;
			this->dgvOfferings->AllowUserToDeleteRows = false;
			this->dgvOfferings->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvOfferings->BackgroundColor = System::Drawing::Color::White;
			this->dgvOfferings->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvOfferings->MultiSelect = false;
			this->dgvOfferings->ReadOnly = true;
			this->dgvOfferings->RowHeadersVisible = false;
			this->dgvOfferings->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvOfferings->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmSemesters::dgvOfferings_CellClick);
			this->dgvOfferings->Location = System::Drawing::Point(30, 530);
			this->dgvOfferings->Name = L"dgvOfferings";
			this->dgvOfferings->Size = System::Drawing::Size(900, 185);
			this->dgvOfferings->TabIndex = 28;
			//
			// btnClose
			//
			this->btnClose->BackColor = System::Drawing::Color::White;
			this->btnClose->Text = L"Close";
			this->btnClose->UseVisualStyleBackColor = false;
			this->btnClose->Click += gcnew System::EventHandler(this, &frmSemesters::btnClose_Click);
			this->btnClose->Location = System::Drawing::Point(820, 728);
			this->btnClose->Name = L"btnClose";
			this->btnClose->Size = System::Drawing::Size(110, 34);
			this->btnClose->TabIndex = 29;
			//
			// frmSemesters
			//
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 23);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::WhiteSmoke;
			this->ClientSize = System::Drawing::Size(960, 775);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->dgvOfferings);
			this->Controls->Add(this->btnClearOffering);
			this->Controls->Add(this->btnDeleteOffering);
			this->Controls->Add(this->btnUpdateOffering);
			this->Controls->Add(this->btnSaveOffering);
			this->Controls->Add(this->numCapacity);
			this->Controls->Add(this->lblCapacity);
			this->Controls->Add(this->cboLecturer);
			this->Controls->Add(this->lblLecturer);
			this->Controls->Add(this->txtSection);
			this->Controls->Add(this->lblSection);
			this->Controls->Add(this->cboCourse);
			this->Controls->Add(this->lblCourse);
			this->Controls->Add(this->lblOfferings);
			this->Controls->Add(this->dgvSemesters);
			this->Controls->Add(this->btnClearSemester);
			this->Controls->Add(this->btnDeleteSemester);
			this->Controls->Add(this->btnUpdateSemester);
			this->Controls->Add(this->btnSaveSemester);
			this->Controls->Add(this->chkOpen);
			this->Controls->Add(this->dtpEnd);
			this->Controls->Add(this->lblEnd);
			this->Controls->Add(this->dtpStart);
			this->Controls->Add(this->lblStart);
			this->Controls->Add(this->cboTerm);
			this->Controls->Add(this->lblTerm);
			this->Controls->Add(this->txtYear);
			this->Controls->Add(this->lblYear);
			this->Controls->Add(this->lblSemesters);
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmSemesters";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Semesters & Course Offerings";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvSemesters))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numCapacity))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvOfferings))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	void CloseForm(Object^, EventArgs^) { this->Close(); }

	void ShowError(Exception^ ex) {
		MessageBox::Show(Db::FriendlyError(ex), "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
	}

	/// Runs a COUNT(*) query with one @id parameter.
	int Count(String^ sql, int id) {
		MySqlCommand^ cmd = gcnew MySqlCommand(sql);
		cmd->Parameters->AddWithValue("@id", id);
		return Convert::ToInt32(Db::Scalar(cmd));
	}

	// ==== Semesters ===========================================================================
	void LoadSemesters() {
		try {
			dgvSemesters->DataSource = Db::Fill(
				"SELECT s.semester_id AS 'ID', s.academic_year AS 'Year', s.term AS 'Term', "
				"       s.start_date AS 'Start', s.end_date AS 'End', "
				"       IF(s.registration_open, 'Open', 'Closed') AS 'Registration', "
				"       (SELECT COUNT(*) FROM course_offerings o WHERE o.semester_id = s.semester_id) AS 'Offerings' "
				"FROM semesters s ORDER BY s.start_date DESC");
			dgvSemesters->Columns["ID"]->FillWeight = 40;
			dgvSemesters->Columns["Start"]->DefaultCellStyle->Format = "yyyy-MM-dd";
			dgvSemesters->Columns["End"]->DefaultCellStyle->Format = "yyyy-MM-dd";
		}
		catch (Exception^ ex) { ShowError(ex); }
	}

	void ClearSemester() {
		globalSemesterID = 0;
		txtYear->Text = "";
		cboTerm->SelectedIndex = -1;
		dtpStart->Value = DateTime::Today;
		dtpEnd->Value = DateTime::Today.AddMonths(4);
		chkOpen->Checked = false;
		dgvSemesters->ClearSelection();
		lblOfferings->Text = "Course offerings - click a semester above first";
		dgvOfferings->DataSource = nullptr;
		ClearOffering();
		txtYear->Focus();
	}

	bool ValidSemester() {
		String^ year = txtYear->Text->Trim();
		if (!System::Text::RegularExpressions::Regex::IsMatch(year, "^[0-9]{4}/[0-9]{4}$")
			|| Convert::ToInt32(year->Substring(5)) != Convert::ToInt32(year->Substring(0, 4)) + 1) {
			MessageBox::Show("Enter the academic year like 2027/2028", "Data Entry Error",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return false;
		}
		if (cboTerm->SelectedIndex < 0) {
			MessageBox::Show("Please select the term", "Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return false;
		}
		if (dtpEnd->Value.Date <= dtpStart->Value.Date) {
			MessageBox::Show("The end date must be after the start date", "Data Entry Error",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return false;
		}
		return true;
	}

	void AddSemesterParameters(MySqlCommand^ cmd) {
		cmd->Parameters->AddWithValue("@year", txtYear->Text->Trim());
		cmd->Parameters->AddWithValue("@term", cboTerm->Text);
		cmd->Parameters->AddWithValue("@start", dtpStart->Value.Date);
		cmd->Parameters->AddWithValue("@end", dtpEnd->Value.Date);
		cmd->Parameters->AddWithValue("@open", chkOpen->Checked);
		cmd->Parameters->AddWithValue("@id", globalSemesterID);
	}

	private: System::Void btnSaveSemester_Click(System::Object^ sender, System::EventArgs^ e) {
		if (!ValidSemester()) return;
		try {
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"INSERT INTO semesters (academic_year, term, start_date, end_date, registration_open) "
				"VALUES (@year, @term, @start, @end, @open)");
			AddSemesterParameters(cmd);
			Db::Execute(cmd);
			Db::Audit(user->UserId, "CREATE", "semesters", txtYear->Text->Trim(), cboTerm->Text);
			MessageBox::Show("Semester is saved successfully");
			LoadSemesters();
			ClearSemester();
		}
		catch (Exception^ ex) { ShowError(ex); }   // a duplicate year + term gives a clear message
	}

	private: System::Void dgvSemesters_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
		if (e->RowIndex < 0) return;
		DataGridViewRow^ row = dgvSemesters->Rows[e->RowIndex];
		globalSemesterID = Convert::ToInt32(row->Cells["ID"]->Value);
		txtYear->Text = row->Cells["Year"]->Value->ToString();
		cboTerm->SelectedItem = row->Cells["Term"]->Value->ToString();
		dtpStart->Value = Convert::ToDateTime(row->Cells["Start"]->Value);
		dtpEnd->Value = Convert::ToDateTime(row->Cells["End"]->Value);
		chkOpen->Checked = row->Cells["Registration"]->Value->ToString() == "Open";
		lblOfferings->Text = "Course offerings - " + txtYear->Text + " " + cboTerm->Text;
		ClearOffering();
		LoadOfferings();
	}

	private: System::Void btnUpdateSemester_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalSemesterID == 0) {
			MessageBox::Show("Select a semester in the list first", "Select Semester");
			return;
		}
		if (!ValidSemester()) return;
		try {
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"UPDATE semesters SET academic_year = @year, term = @term, start_date = @start, end_date = @end, "
				"registration_open = @open WHERE semester_id = @id");
			AddSemesterParameters(cmd);
			Db::Execute(cmd);
			Db::Audit(user->UserId, "UPDATE", "semesters", globalSemesterID.ToString(),
				txtYear->Text->Trim() + " " + cboTerm->Text + (chkOpen->Checked ? (String^)" open" : (String^)" closed"));
			MessageBox::Show("Update is successful");
			LoadSemesters();
			ClearSemester();
		}
		catch (Exception^ ex) { ShowError(ex); }
	}

	private: System::Void btnDeleteSemester_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalSemesterID == 0) {
			MessageBox::Show("Select a semester in the list first", "Select Semester");
			return;
		}
		try {
			if (Count("SELECT COUNT(*) FROM enrollments e JOIN course_offerings o ON o.offering_id = e.offering_id "
				"WHERE o.semester_id = @id", globalSemesterID) > 0) {
				MessageBox::Show("This semester has registrations and cannot be deleted.", "Delete Semester",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			if (Count("SELECT COUNT(*) FROM course_offerings WHERE semester_id = @id", globalSemesterID) > 0) {
				MessageBox::Show("Delete this semester's course offerings first (bottom list).", "Delete Semester",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			if (MessageBox::Show("Delete the semester " + txtYear->Text + " " + cboTerm->Text + "?", "Confirm Delete",
				MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes)
				return;
			MySqlCommand^ cmd = gcnew MySqlCommand("DELETE FROM semesters WHERE semester_id = @id");
			cmd->Parameters->AddWithValue("@id", globalSemesterID);
			Db::Execute(cmd);   // fee items, payments or approvals for it make MySQL refuse (shown clearly)
			Db::Audit(user->UserId, "DELETE", "semesters", globalSemesterID.ToString(), txtYear->Text + " " + cboTerm->Text);
			MessageBox::Show("The semester is deleted successfully");
			LoadSemesters();
			ClearSemester();
		}
		catch (Exception^ ex) { ShowError(ex); }
	}

	private: System::Void btnClearSemester_Click(System::Object^ sender, System::EventArgs^ e) {
		ClearSemester();
	}

	// ==== Course offerings of the selected semester ===========================================
	void LoadLists() {
		try {
			cboCourse->DataSource = Db::Fill(
				"SELECT course_id, CONCAT(code, ' - ', title, IF(is_active, '', '  (retired)')) AS display "
				"FROM courses ORDER BY is_active DESC, code");
			cboCourse->DisplayMember = "display";
			cboCourse->ValueMember = "course_id";

			// 0 = no lecturer yet (stored as NULL)
			cboLecturer->DataSource = Db::Fill(
				"SELECT CAST(0 AS SIGNED) AS person_id, '(no lecturer yet)' AS display UNION ALL "
				"SELECT * FROM (SELECT CAST(f.person_id AS SIGNED), CONCAT(p.first_name, ' ', p.last_name, '  (', d.code, ')') "
				"FROM faculty f JOIN persons p ON p.person_id = f.person_id "
				"JOIN departments d ON d.department_id = f.department_id ORDER BY p.last_name) x");
			cboLecturer->DisplayMember = "display";
			cboLecturer->ValueMember = "person_id";
		}
		catch (Exception^ ex) { ShowError(ex); }
	}

	void LoadOfferings() {
		try {
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"SELECT o.offering_id AS 'ID', c.code AS 'Code', c.title AS 'Course', o.section AS 'Section', "
				"       IFNULL(CONCAT(p.first_name, ' ', p.last_name), '(none)') AS 'Lecturer', o.capacity AS 'Capacity', "
				"       (SELECT COUNT(*) FROM enrollments e WHERE e.offering_id = o.offering_id AND e.status <> 'Dropped') AS 'Enrolled', "
				"       o.course_id, CAST(IFNULL(o.faculty_id, 0) AS SIGNED) AS faculty_id "   // same number type as the dropdown
				"FROM course_offerings o JOIN courses c ON c.course_id = o.course_id "
				"LEFT JOIN persons p ON p.person_id = o.faculty_id "
				"WHERE o.semester_id = @sem ORDER BY c.code, o.section");
			cmd->Parameters->AddWithValue("@sem", globalSemesterID);
			dgvOfferings->DataSource = Db::Fill(cmd);
			dgvOfferings->Columns["course_id"]->Visible = false;
			dgvOfferings->Columns["faculty_id"]->Visible = false;
			dgvOfferings->Columns["ID"]->FillWeight = 40;
			dgvOfferings->Columns["Course"]->FillWeight = 220;
		}
		catch (Exception^ ex) { ShowError(ex); }
	}

	void ClearOffering() {
		globalOfferingID = 0;
		cboCourse->SelectedIndex = -1;
		txtSection->Text = "A";
		cboLecturer->SelectedIndex = cboLecturer->Items->Count > 0 ? 0 : -1;
		numCapacity->Value = 60;
		dgvOfferings->ClearSelection();
	}

	bool ValidOffering() {
		if (globalSemesterID == 0) {
			MessageBox::Show("Click a semester in the top list first", "Select Semester");
			return false;
		}
		if (cboCourse->SelectedIndex < 0 || txtSection->Text->Trim() == "") {
			MessageBox::Show("Please select the course and enter the section", "Data Entry Error",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return false;
		}
		return true;
	}

	void AddOfferingParameters(MySqlCommand^ cmd) {
		int lecturer = cboLecturer->SelectedValue == nullptr ? 0 : Convert::ToInt32(cboLecturer->SelectedValue);
		cmd->Parameters->AddWithValue("@course", cboCourse->SelectedValue);
		cmd->Parameters->AddWithValue("@sem", globalSemesterID);
		cmd->Parameters->AddWithValue("@fac", lecturer == 0 ? (Object^)DBNull::Value : (Object^)lecturer);
		cmd->Parameters->AddWithValue("@section", txtSection->Text->Trim());
		cmd->Parameters->AddWithValue("@cap", Convert::ToInt32(numCapacity->Value));
		cmd->Parameters->AddWithValue("@id", globalOfferingID);
	}

	private: System::Void btnSaveOffering_Click(System::Object^ sender, System::EventArgs^ e) {
		if (!ValidOffering()) return;
		try {
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"INSERT INTO course_offerings (course_id, semester_id, faculty_id, section, capacity) "
				"VALUES (@course, @sem, @fac, @section, @cap)");
			AddOfferingParameters(cmd);
			Db::Execute(cmd);   // the same course + section twice in a semester gives a clear message
			Db::Audit(user->UserId, "CREATE", "course_offerings", globalSemesterID.ToString(),
				cboCourse->Text + " " + txtSection->Text);
			MessageBox::Show("Course offering is saved successfully");
			LoadOfferings();
			LoadSemesters();
			ClearOffering();
		}
		catch (Exception^ ex) { ShowError(ex); }
	}

	private: System::Void dgvOfferings_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
		if (e->RowIndex < 0) return;
		DataGridViewRow^ row = dgvOfferings->Rows[e->RowIndex];
		globalOfferingID = Convert::ToInt32(row->Cells["ID"]->Value);
		cboCourse->SelectedValue = row->Cells["course_id"]->Value;
		txtSection->Text = row->Cells["Section"]->Value->ToString();
		cboLecturer->SelectedValue = row->Cells["faculty_id"]->Value;
		numCapacity->Value = Convert::ToDecimal(row->Cells["Capacity"]->Value);
	}

	private: System::Void btnUpdateOffering_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalOfferingID == 0) {
			MessageBox::Show("Select a course offering in the bottom list first", "Select Offering");
			return;
		}
		if (!ValidOffering()) return;
		try {
			int enrolled = Count("SELECT COUNT(*) FROM enrollments WHERE offering_id = @id AND status <> 'Dropped'", globalOfferingID);
			if (Convert::ToInt32(numCapacity->Value) < enrolled) {
				MessageBox::Show(String::Format("{0} students are already registered, so the capacity cannot be lower than {0}.",
					enrolled), "Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"UPDATE course_offerings SET course_id = @course, faculty_id = @fac, section = @section, capacity = @cap "
				"WHERE offering_id = @id AND semester_id = @sem");
			AddOfferingParameters(cmd);
			Db::Execute(cmd);
			Db::Audit(user->UserId, "UPDATE", "course_offerings", globalOfferingID.ToString(),
				cboCourse->Text + " " + txtSection->Text);
			MessageBox::Show("Update is successful");
			LoadOfferings();
			ClearOffering();
		}
		catch (Exception^ ex) { ShowError(ex); }
	}

	private: System::Void btnDeleteOffering_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalOfferingID == 0) {
			MessageBox::Show("Select a course offering in the bottom list first", "Select Offering");
			return;
		}
		try {
			if (Count("SELECT COUNT(*) FROM enrollments WHERE offering_id = @id", globalOfferingID) > 0) {
				MessageBox::Show("This offering has registrations and cannot be deleted.", "Delete Offering",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			if (MessageBox::Show("Delete the offering " + cboCourse->Text + ", section " + txtSection->Text + "?",
				"Confirm Delete", MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes)
				return;
			MySqlCommand^ cmd = gcnew MySqlCommand("DELETE FROM course_offerings WHERE offering_id = @id");
			cmd->Parameters->AddWithValue("@id", globalOfferingID);
			Db::Execute(cmd);
			Db::Audit(user->UserId, "DELETE", "course_offerings", globalOfferingID.ToString(), cboCourse->Text);
			MessageBox::Show("The course offering is deleted successfully");
			LoadOfferings();
			LoadSemesters();
			ClearOffering();
		}
		catch (Exception^ ex) { ShowError(ex); }
	}

	private: System::Void btnClearOffering_Click(System::Object^ sender, System::EventArgs^ e) {
		ClearOffering();
	}

	private: System::Void btnClose_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	};
}
