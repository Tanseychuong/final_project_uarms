#pragma once
#include "User.h"
#include "Db.h"
#include "GridExport.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySql::Data::MySqlClient;

	/// <summary>
	/// Academic transcript with CGPA and degree class.
	/// Admin: choose any student. Student: locked to their own record (security).
	/// </summary>
	public ref class frmTranscript : public System::Windows::Forms::Form
	{
		User^ user;
		bool loading = false;

	public:
		frmTranscript(User^ user)
		{
			InitializeComponent();
			this->user = user;
			LoadStudents();
		}

	protected:
		~frmTranscript()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::ComboBox^ cboStudent;
	private: System::Windows::Forms::Button^ btnExport;
	private: System::Windows::Forms::Button^ btnClose;
	private: System::Windows::Forms::Label^ lblProgramme;
	private: System::Windows::Forms::DataGridView^ dataGridView1;
	private: System::Windows::Forms::Label^ lblSummary;

	private:
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->cboStudent = (gcnew System::Windows::Forms::ComboBox());
			this->btnExport = (gcnew System::Windows::Forms::Button());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			this->lblProgramme = (gcnew System::Windows::Forms::Label());
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			this->lblSummary = (gcnew System::Windows::Forms::Label());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			this->SuspendLayout();
			//
			// label1
			//
			this->label1->AutoSize = true;
			this->label1->Location = System::Drawing::Point(30, 28);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(72, 23);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Student:";
			//
			// cboStudent
			//
			this->cboStudent->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboStudent->Location = System::Drawing::Point(120, 25);
			this->cboStudent->Name = L"cboStudent";
			this->cboStudent->Size = System::Drawing::Size(420, 31);
			this->cboStudent->TabIndex = 1;
			this->cboStudent->SelectedIndexChanged += gcnew System::EventHandler(this, &frmTranscript::cboStudent_SelectedIndexChanged);
			//
			// btnExport
			//
			this->btnExport->BackColor = System::Drawing::Color::White;
			this->btnExport->Location = System::Drawing::Point(620, 23);
			this->btnExport->Name = L"btnExport";
			this->btnExport->Size = System::Drawing::Size(130, 34);
			this->btnExport->TabIndex = 2;
			this->btnExport->Text = L"Export CSV";
			this->btnExport->UseVisualStyleBackColor = false;
			this->btnExport->Click += gcnew System::EventHandler(this, &frmTranscript::btnExport_Click);
			//
			// btnClose
			//
			this->btnClose->BackColor = System::Drawing::Color::White;
			this->btnClose->Location = System::Drawing::Point(760, 23);
			this->btnClose->Name = L"btnClose";
			this->btnClose->Size = System::Drawing::Size(110, 34);
			this->btnClose->TabIndex = 3;
			this->btnClose->Text = L"Close";
			this->btnClose->UseVisualStyleBackColor = false;
			this->btnClose->Click += gcnew System::EventHandler(this, &frmTranscript::btnClose_Click);
			//
			// lblProgramme
			//
			this->lblProgramme->AutoSize = true;
			this->lblProgramme->ForeColor = System::Drawing::Color::DimGray;
			this->lblProgramme->Location = System::Drawing::Point(30, 70);
			this->lblProgramme->Name = L"lblProgramme";
			this->lblProgramme->Size = System::Drawing::Size(0, 23);
			this->lblProgramme->TabIndex = 4;
			//
			// dataGridView1
			//
			this->dataGridView1->AllowUserToAddRows = false;
			this->dataGridView1->AllowUserToDeleteRows = false;
			this->dataGridView1->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dataGridView1->BackgroundColor = System::Drawing::Color::White;
			this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dataGridView1->Location = System::Drawing::Point(30, 105);
			this->dataGridView1->Name = L"dataGridView1";
			this->dataGridView1->ReadOnly = true;
			this->dataGridView1->RowHeadersVisible = false;
			this->dataGridView1->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dataGridView1->Size = System::Drawing::Size(840, 360);
			this->dataGridView1->TabIndex = 5;
			//
			// lblSummary
			//
			this->lblSummary->AutoSize = true;
			this->lblSummary->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Bold));
			this->lblSummary->ForeColor = System::Drawing::Color::Maroon;
			this->lblSummary->Location = System::Drawing::Point(30, 480);
			this->lblSummary->Name = L"lblSummary";
			this->lblSummary->Size = System::Drawing::Size(0, 28);
			this->lblSummary->TabIndex = 6;
			//
			// frmTranscript
			//
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 23);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::WhiteSmoke;
			this->ClientSize = System::Drawing::Size(900, 530);
			this->Controls->Add(this->lblSummary);
			this->Controls->Add(this->dataGridView1);
			this->Controls->Add(this->lblProgramme);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->btnExport);
			this->Controls->Add(this->cboStudent);
			this->Controls->Add(this->label1);
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmTranscript";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Academic Transcript";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

	// Admin sees every student; a student only sees themself.
	void LoadStudents() {
		try {
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"SELECT s.person_id, CONCAT(s.student_number, '  -  ', p.first_name, ' ', p.last_name) AS display "
				"FROM students s JOIN persons p ON p.person_id = s.person_id "
				"WHERE @isAdmin = 1 OR s.person_id = @me ORDER BY s.student_number");
			cmd->Parameters->AddWithValue("@isAdmin", user->IsAdmin ? 1 : 0);
			cmd->Parameters->AddWithValue("@me", user->PersonId);

			loading = true;
			cboStudent->DataSource = Db::Fill(cmd);
			cboStudent->DisplayMember = "display";
			cboStudent->ValueMember = "person_id";
			loading = false;

			cboStudent->Enabled = user->IsAdmin;
			if (!user->IsAdmin) this->Text = L"My Transcript";
			LoadTranscript();
		}
		catch (Exception^ ex) {
			loading = false;
			MessageBox::Show(Db::FriendlyError(ex), "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	void LoadTranscript() {
		if (cboStudent->SelectedValue == nullptr) {
			lblSummary->Text = "No student selected.";
			return;
		}
		int studentId = Convert::ToInt32(cboStudent->SelectedValue);

		MySqlCommand^ info = gcnew MySqlCommand(
			"SELECT CONCAT(pr.degree_type, ' ', pr.name, '   |   Admitted ', s.admission_year, '   |   Status: ', s.status) "
			"FROM students s JOIN programmes pr ON pr.programme_id = s.programme_id WHERE s.person_id = @id");
		info->Parameters->AddWithValue("@id", studentId);
		Object^ programme = Db::Scalar(info);
		lblProgramme->Text = programme == nullptr ? "" : programme->ToString();

		MySqlCommand^ cmd = gcnew MySqlCommand(
			"SELECT academic_year AS 'Year', term AS 'Semester', course_code AS 'Code', course_title AS 'Course', "
			"       credits AS 'Credits', score AS 'Score', letter AS 'Grade', grade_point AS 'Points' "
			"FROM v_transcript WHERE student_id = @id ORDER BY academic_year, FIELD(term, 'Fall', 'Spring', 'Summer'), course_code");
		cmd->Parameters->AddWithValue("@id", studentId);
		dataGridView1->DataSource = Db::Fill(cmd);
		dataGridView1->Columns["Course"]->FillWeight = 260;

		MySqlCommand^ gpa = gcnew MySqlCommand(
			"SELECT CONCAT('Credits: ', c.credits_attempted, '        CGPA: ', c.cgpa, '        Class: ', "
			"       COALESCE(dc.class_name, '-')) "
			"FROM v_student_cgpa c LEFT JOIN degree_classes dc ON c.cgpa BETWEEN dc.min_cgpa AND dc.max_cgpa "
			"WHERE c.student_id = @id");
		gpa->Parameters->AddWithValue("@id", studentId);
		Object^ summary = Db::Scalar(gpa);
		lblSummary->Text = summary == nullptr ? "No graded courses yet." : summary->ToString();
	}

	private: System::Void cboStudent_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
		if (loading) return;
		try {
			LoadTranscript();
		}
		catch (Exception^ ex) {
			MessageBox::Show(Db::FriendlyError(ex), "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	private: System::Void btnExport_Click(System::Object^ sender, System::EventArgs^ e) {
		GridExport::ToCsv(dataGridView1, "transcript.csv");
	}

	private: System::Void btnClose_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	};
}
