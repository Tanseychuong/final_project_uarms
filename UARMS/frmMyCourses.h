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
	/// Faculty: the course offerings I teach (top) and the class list of the selected offering (bottom).
	/// Only offerings where faculty_id = the logged-in lecturer are shown.
	/// </summary>
	public ref class frmMyCourses : public System::Windows::Forms::Form
	{
		User^ user;

	public:
		frmMyCourses(User^ user)
		{
			InitializeComponent();
			this->user = user;
			LoadOfferings();
		}

	protected:
		~frmMyCourses()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::DataGridView^ dgvOfferings;
	private: System::Windows::Forms::Label^ lblClassList;
	private: System::Windows::Forms::DataGridView^ dgvStudents;
	private: System::Windows::Forms::Button^ btnExport;
	private: System::Windows::Forms::Button^ btnClose;

	private:
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->dgvOfferings = (gcnew System::Windows::Forms::DataGridView());
			this->lblClassList = (gcnew System::Windows::Forms::Label());
			this->dgvStudents = (gcnew System::Windows::Forms::DataGridView());
			this->btnExport = (gcnew System::Windows::Forms::Button());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvOfferings))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvStudents))->BeginInit();
			this->SuspendLayout();
			//
			// label1
			//
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->label1->Location = System::Drawing::Point(30, 20);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(271, 23);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Courses I teach (click one to see the class list)";
			//
			// dgvOfferings
			//
			this->dgvOfferings->AllowUserToAddRows = false;
			this->dgvOfferings->AllowUserToDeleteRows = false;
			this->dgvOfferings->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvOfferings->BackgroundColor = System::Drawing::Color::White;
			this->dgvOfferings->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvOfferings->Location = System::Drawing::Point(30, 50);
			this->dgvOfferings->MultiSelect = false;
			this->dgvOfferings->Name = L"dgvOfferings";
			this->dgvOfferings->ReadOnly = true;
			this->dgvOfferings->RowHeadersVisible = false;
			this->dgvOfferings->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvOfferings->Size = System::Drawing::Size(840, 190);
			this->dgvOfferings->TabIndex = 1;
			this->dgvOfferings->SelectionChanged += gcnew System::EventHandler(this, &frmMyCourses::dgvOfferings_SelectionChanged);
			//
			// lblClassList
			//
			this->lblClassList->AutoSize = true;
			this->lblClassList->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->lblClassList->Location = System::Drawing::Point(30, 258);
			this->lblClassList->Name = L"lblClassList";
			this->lblClassList->Size = System::Drawing::Size(80, 23);
			this->lblClassList->TabIndex = 2;
			this->lblClassList->Text = L"Class list";
			//
			// dgvStudents
			//
			this->dgvStudents->AllowUserToAddRows = false;
			this->dgvStudents->AllowUserToDeleteRows = false;
			this->dgvStudents->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvStudents->BackgroundColor = System::Drawing::Color::White;
			this->dgvStudents->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvStudents->Location = System::Drawing::Point(30, 288);
			this->dgvStudents->Name = L"dgvStudents";
			this->dgvStudents->ReadOnly = true;
			this->dgvStudents->RowHeadersVisible = false;
			this->dgvStudents->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvStudents->Size = System::Drawing::Size(840, 210);
			this->dgvStudents->TabIndex = 3;
			//
			// btnExport
			//
			this->btnExport->BackColor = System::Drawing::Color::White;
			this->btnExport->Location = System::Drawing::Point(620, 512);
			this->btnExport->Name = L"btnExport";
			this->btnExport->Size = System::Drawing::Size(130, 34);
			this->btnExport->TabIndex = 4;
			this->btnExport->Text = L"Export List";
			this->btnExport->UseVisualStyleBackColor = false;
			this->btnExport->Click += gcnew System::EventHandler(this, &frmMyCourses::btnExport_Click);
			//
			// btnClose
			//
			this->btnClose->BackColor = System::Drawing::Color::White;
			this->btnClose->Location = System::Drawing::Point(760, 512);
			this->btnClose->Name = L"btnClose";
			this->btnClose->Size = System::Drawing::Size(110, 34);
			this->btnClose->TabIndex = 5;
			this->btnClose->Text = L"Close";
			this->btnClose->UseVisualStyleBackColor = false;
			this->btnClose->Click += gcnew System::EventHandler(this, &frmMyCourses::btnClose_Click);
			//
			// frmMyCourses
			//
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 23);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::WhiteSmoke;
			this->ClientSize = System::Drawing::Size(900, 565);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->btnExport);
			this->Controls->Add(this->dgvStudents);
			this->Controls->Add(this->lblClassList);
			this->Controls->Add(this->dgvOfferings);
			this->Controls->Add(this->label1);
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmMyCourses";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"My Courses && Class Lists";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvOfferings))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvStudents))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

	void LoadOfferings() {
		try {
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"SELECT o.offering_id, c.code AS 'Code', c.title AS 'Course', s.academic_year AS 'Year', s.term AS 'Semester', "
				"       o.section AS 'Section', "
				"       (SELECT COUNT(*) FROM enrollments e WHERE e.offering_id = o.offering_id AND e.status <> 'Dropped') AS 'Enrolled', "
				"       o.capacity AS 'Capacity' "
				"FROM course_offerings o "
				"JOIN courses c ON c.course_id = o.course_id "
				"JOIN semesters s ON s.semester_id = o.semester_id "
				"WHERE o.faculty_id = @me ORDER BY s.start_date DESC, c.code");
			cmd->Parameters->AddWithValue("@me", user->PersonId);
			dgvOfferings->DataSource = Db::Fill(cmd);
			dgvOfferings->Columns["offering_id"]->Visible = false;
			dgvOfferings->Columns["Course"]->FillWeight = 250;
		}
		catch (Exception^ ex) {
			MessageBox::Show(Db::FriendlyError(ex), "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	void LoadClassList(int offeringId, String^ courseName) {
		MySqlCommand^ cmd = gcnew MySqlCommand(
			"SELECT s.student_number AS 'Student No.', CONCAT(p.first_name, ' ', p.last_name) AS 'Name', "
			"       p.email AS 'E-mail', e.status AS 'Status', g.score AS 'Score', g.letter AS 'Grade' "
			"FROM enrollments e "
			"JOIN students s ON s.person_id = e.student_id "
			"JOIN persons p ON p.person_id = s.person_id "
			"JOIN course_offerings o ON o.offering_id = e.offering_id "
			"LEFT JOIN grades g ON g.enrollment_id = e.enrollment_id "
			"WHERE e.offering_id = @offering AND o.faculty_id = @me AND e.status <> 'Dropped' "
			"ORDER BY p.last_name, p.first_name");
		cmd->Parameters->AddWithValue("@offering", offeringId);
		cmd->Parameters->AddWithValue("@me", user->PersonId);   // never show another lecturer's class
		DataTable^ dt = Db::Fill(cmd);
		dgvStudents->DataSource = dt;
		lblClassList->Text = "Class list - " + courseName + " (" + dt->Rows->Count + " students)";
	}

	private: System::Void dgvOfferings_SelectionChanged(System::Object^ sender, System::EventArgs^ e) {
		if (dgvOfferings->CurrentRow == nullptr) return;
		try {
			DataGridViewRow^ row = dgvOfferings->CurrentRow;
			LoadClassList(Convert::ToInt32(row->Cells["offering_id"]->Value),
				row->Cells["Code"]->Value + " " + row->Cells["Year"]->Value + " " + row->Cells["Semester"]->Value);
		}
		catch (Exception^ ex) {
			MessageBox::Show(Db::FriendlyError(ex), "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	private: System::Void btnExport_Click(System::Object^ sender, System::EventArgs^ e) {
		GridExport::ToCsv(dgvStudents, "class_list.csv");
	}

	private: System::Void btnClose_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	};
}
