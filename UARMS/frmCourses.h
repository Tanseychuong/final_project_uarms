#pragma once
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
	/// Course catalogue (e.g. CS313 Intermediate Computer Programming).
	/// A course with enrolled students cannot be deleted - untick "Active" to retire it instead.
	/// </summary>
	public ref class frmCourses : public System::Windows::Forms::Form
	{
		User^ user;
		int globalCourseID = 0;

	public:
		frmCourses(User^ user)
		{
			InitializeComponent();
			this->user = user;
			LoadDepartments();
			LoadData();
		}

	protected:
		~frmCourses()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::ComboBox^ cboDepartment;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::TextBox^ txtCode;
	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::NumericUpDown^ numCredits;
	private: System::Windows::Forms::CheckBox^ chkActive;
	private: System::Windows::Forms::Label^ label4;
	private: System::Windows::Forms::TextBox^ txtTitle;
	private: System::Windows::Forms::Label^ label5;
	private: System::Windows::Forms::TextBox^ txtDescription;
	private: System::Windows::Forms::Button^ btnSave;
	private: System::Windows::Forms::Button^ btnUpdate;
	private: System::Windows::Forms::Button^ btnDelete;
	private: System::Windows::Forms::Button^ btnCancel;
	private: System::Windows::Forms::Label^ label6;
	private: System::Windows::Forms::TextBox^ txtSearch;
	private: System::Windows::Forms::Panel^ panel1;
	private: System::Windows::Forms::DataGridView^ dataGridView1;

	private:
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
            this->label1 = (gcnew System::Windows::Forms::Label());
            this->cboDepartment = (gcnew System::Windows::Forms::ComboBox());
            this->label2 = (gcnew System::Windows::Forms::Label());
            this->txtCode = (gcnew System::Windows::Forms::TextBox());
            this->label3 = (gcnew System::Windows::Forms::Label());
            this->numCredits = (gcnew System::Windows::Forms::NumericUpDown());
            this->chkActive = (gcnew System::Windows::Forms::CheckBox());
            this->label4 = (gcnew System::Windows::Forms::Label());
            this->txtTitle = (gcnew System::Windows::Forms::TextBox());
            this->label5 = (gcnew System::Windows::Forms::Label());
            this->txtDescription = (gcnew System::Windows::Forms::TextBox());
            this->btnSave = (gcnew System::Windows::Forms::Button());
            this->btnUpdate = (gcnew System::Windows::Forms::Button());
            this->btnDelete = (gcnew System::Windows::Forms::Button());
            this->btnCancel = (gcnew System::Windows::Forms::Button());
            this->label6 = (gcnew System::Windows::Forms::Label());
            this->txtSearch = (gcnew System::Windows::Forms::TextBox());
            this->panel1 = (gcnew System::Windows::Forms::Panel());
            this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
            (cli::safe_cast<System::ComponentModel::ISupportInitialize ^>(this->numCredits))->BeginInit();
            this->panel1->SuspendLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize ^>(this->dataGridView1))->BeginInit();
            this->SuspendLayout();
            //
            // label1
            //
            this->label1->AutoSize = true;
            this->label1->Location = System::Drawing::Point(30, 28);
            this->label1->Name = L"label1";
            this->label1->Size = System::Drawing::Size(106, 23);
            this->label1->TabIndex = 0;
            this->label1->Text = L"Department:";
            //
            // cboDepartment
            //
            this->cboDepartment->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
            this->cboDepartment->Location = System::Drawing::Point(150, 25);
            this->cboDepartment->Name = L"cboDepartment";
            this->cboDepartment->Size = System::Drawing::Size(410, 31);
            this->cboDepartment->TabIndex = 1;
            this->cboDepartment->SelectedIndexChanged +=
                gcnew System::EventHandler(this, &frmCourses::cboDepartment_SelectedIndexChanged);
            //
            // label2
            //
            this->label2->AutoSize = true;
            this->label2->Location = System::Drawing::Point(30, 68);
            this->label2->Name = L"label2";
            this->label2->Size = System::Drawing::Size(112, 23);
            this->label2->TabIndex = 2;
            this->label2->Text = L"Course Code:";
            //
            // txtCode
            //
            this->txtCode->CharacterCasing = System::Windows::Forms::CharacterCasing::Upper;
            this->txtCode->ForeColor = System::Drawing::SystemColors::ScrollBar;
            this->txtCode->Location = System::Drawing::Point(150, 65);
            this->txtCode->MaxLength = 15;
            this->txtCode->Name = L"txtCode";
            this->txtCode->Size = System::Drawing::Size(130, 30);
            this->txtCode->TabIndex = 3;
            this->txtCode->Text = L"ENTER CODE";
            //
            // label3
            //
            this->label3->AutoSize = true;
            this->label3->Location = System::Drawing::Point(310, 68);
            this->label3->Name = L"label3";
            this->label3->Size = System::Drawing::Size(67, 23);
            this->label3->TabIndex = 4;
            this->label3->Text = L"Credits:";
            //
            // numCredits
            //
            this->numCredits->DecimalPlaces = 1;
            this->numCredits->Increment = System::Decimal(gcnew cli::array<System::Int32>(4){5, 0, 0, 65536});
            this->numCredits->Location = System::Drawing::Point(390, 66);
            this->numCredits->Maximum = System::Decimal(gcnew cli::array<System::Int32>(4){4, 0, 0, 0});
            this->numCredits->Minimum = System::Decimal(gcnew cli::array<System::Int32>(4){5, 0, 0, 65536});
            this->numCredits->Name = L"numCredits";
            this->numCredits->Size = System::Drawing::Size(70, 30);
            this->numCredits->TabIndex = 5;
            this->numCredits->Value = System::Decimal(gcnew cli::array<System::Int32>(4){1, 0, 0, 0});
            //
            // chkActive
            //
            this->chkActive->AutoSize = true;
            this->chkActive->Checked = true;
            this->chkActive->CheckState = System::Windows::Forms::CheckState::Checked;
            this->chkActive->Location = System::Drawing::Point(484, 67);
            this->chkActive->Name = L"chkActive";
            this->chkActive->Size = System::Drawing::Size(78, 27);
            this->chkActive->TabIndex = 6;
            this->chkActive->Text = L"Active";
            this->chkActive->UseVisualStyleBackColor = true;
            //
            // label4
            //
            this->label4->AutoSize = true;
            this->label4->Location = System::Drawing::Point(30, 108);
            this->label4->Name = L"label4";
            this->label4->Size = System::Drawing::Size(104, 23);
            this->label4->TabIndex = 7;
            this->label4->Text = L"Course Title:";
            //
            // txtTitle
            //
            this->txtTitle->ForeColor = System::Drawing::SystemColors::ScrollBar;
            this->txtTitle->Location = System::Drawing::Point(150, 105);
            this->txtTitle->MaxLength = 150;
            this->txtTitle->Name = L"txtTitle";
            this->txtTitle->Size = System::Drawing::Size(610, 30);
            this->txtTitle->TabIndex = 8;
            this->txtTitle->Text = L"Type the course title here";
            //
            // label5
            //
            this->label5->AutoSize = true;
            this->label5->Location = System::Drawing::Point(30, 148);
            this->label5->Name = L"label5";
            this->label5->Size = System::Drawing::Size(100, 23);
            this->label5->TabIndex = 9;
            this->label5->Text = L"Description:";
            //
            // txtDescription
            //
            this->txtDescription->ForeColor = System::Drawing::SystemColors::ScrollBar;
            this->txtDescription->Location = System::Drawing::Point(150, 145);
            this->txtDescription->Multiline = true;
            this->txtDescription->Name = L"txtDescription";
            this->txtDescription->ScrollBars = System::Windows::Forms::ScrollBars::Vertical;
            this->txtDescription->Size = System::Drawing::Size(610, 56);
            this->txtDescription->TabIndex = 10;
            this->txtDescription->Text = L"Type here";
            this->txtDescription->TextChanged +=
                gcnew System::EventHandler(this, &frmCourses::txtDescription_TextChanged);
            //
            // btnSave
            //
            this->btnSave->BackColor = System::Drawing::Color::White;
            this->btnSave->Location = System::Drawing::Point(150, 215);
            this->btnSave->Name = L"btnSave";
            this->btnSave->Size = System::Drawing::Size(110, 34);
            this->btnSave->TabIndex = 11;
            this->btnSave->Text = L"Save";
            this->btnSave->UseVisualStyleBackColor = false;
            this->btnSave->Click += gcnew System::EventHandler(this, &frmCourses::btnSave_Click);
            //
            // btnUpdate
            //
            this->btnUpdate->BackColor = System::Drawing::Color::White;
            this->btnUpdate->Location = System::Drawing::Point(280, 215);
            this->btnUpdate->Name = L"btnUpdate";
            this->btnUpdate->Size = System::Drawing::Size(110, 34);
            this->btnUpdate->TabIndex = 12;
            this->btnUpdate->Text = L"Update";
            this->btnUpdate->UseVisualStyleBackColor = false;
            this->btnUpdate->Click += gcnew System::EventHandler(this, &frmCourses::btnUpdate_Click);
            //
            // btnDelete
            //
            this->btnDelete->BackColor = System::Drawing::Color::White;
            this->btnDelete->Location = System::Drawing::Point(410, 215);
            this->btnDelete->Name = L"btnDelete";
            this->btnDelete->Size = System::Drawing::Size(110, 34);
            this->btnDelete->TabIndex = 13;
            this->btnDelete->Text = L"Delete";
            this->btnDelete->UseVisualStyleBackColor = false;
            this->btnDelete->Click += gcnew System::EventHandler(this, &frmCourses::btnDelete_Click);
            //
            // btnCancel
            //
            this->btnCancel->BackColor = System::Drawing::Color::White;
            this->btnCancel->Location = System::Drawing::Point(540, 215);
            this->btnCancel->Name = L"btnCancel";
            this->btnCancel->Size = System::Drawing::Size(110, 34);
            this->btnCancel->TabIndex = 14;
            this->btnCancel->Text = L"Close";
            this->btnCancel->UseVisualStyleBackColor = false;
            this->btnCancel->Click += gcnew System::EventHandler(this, &frmCourses::btnCancel_Click);
            //
            // label6
            //
            this->label6->AutoSize = true;
            this->label6->Location = System::Drawing::Point(30, 270);
            this->label6->Name = L"label6";
            this->label6->Size = System::Drawing::Size(65, 23);
            this->label6->TabIndex = 15;
            this->label6->Text = L"Search:";
            //
            // txtSearch
            //
            this->txtSearch->ForeColor = System::Drawing::SystemColors::ScrollBar;
            this->txtSearch->Location = System::Drawing::Point(150, 267);
            this->txtSearch->Name = L"txtSearch";
            this->txtSearch->Size = System::Drawing::Size(300, 30);
            this->txtSearch->TabIndex = 16;
            this->txtSearch->Text = L"Type text here";
            this->txtSearch->TextChanged +=
                gcnew System::EventHandler(this, &frmCourses::txtSearch_TextChanged);
            //
            // panel1
            //
            this->panel1->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->panel1->Controls->Add(this->dataGridView1);
            this->panel1->Location = System::Drawing::Point(30, 310);
            this->panel1->Name = L"panel1";
            this->panel1->Padding = System::Windows::Forms::Padding(4);
            this->panel1->Size = System::Drawing::Size(830, 260);
            this->panel1->TabIndex = 17;
            //
            // dataGridView1
            //
            this->dataGridView1->AllowUserToAddRows = false;
            this->dataGridView1->AllowUserToDeleteRows = false;
            this->dataGridView1->AutoSizeColumnsMode =
                System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
            this->dataGridView1->BackgroundColor = System::Drawing::Color::White;
            this->dataGridView1->ColumnHeadersHeightSizeMode =
                System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
            this->dataGridView1->Dock = System::Windows::Forms::DockStyle::Fill;
            this->dataGridView1->Location = System::Drawing::Point(4, 4);
            this->dataGridView1->MultiSelect = false;
            this->dataGridView1->Name = L"dataGridView1";
            this->dataGridView1->ReadOnly = true;
            this->dataGridView1->RowHeadersVisible = false;
            this->dataGridView1->RowHeadersWidth = 51;
            this->dataGridView1->SelectionMode =
                System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
            this->dataGridView1->Size = System::Drawing::Size(820, 250);
            this->dataGridView1->TabIndex = 0;
            this->dataGridView1->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(
                this, &frmCourses::dataGridView1_CellClick);
            //
            // frmCourses
            //
            this->AutoScaleDimensions = System::Drawing::SizeF(9, 23);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->BackColor = System::Drawing::Color::WhiteSmoke;
            this->ClientSize = System::Drawing::Size(890, 595);
            this->Controls->Add(this->panel1);
            this->Controls->Add(this->txtSearch);
            this->Controls->Add(this->label6);
            this->Controls->Add(this->btnCancel);
            this->Controls->Add(this->btnDelete);
            this->Controls->Add(this->btnUpdate);
            this->Controls->Add(this->btnSave);
            this->Controls->Add(this->txtDescription);
            this->Controls->Add(this->label5);
            this->Controls->Add(this->txtTitle);
            this->Controls->Add(this->label4);
            this->Controls->Add(this->chkActive);
            this->Controls->Add(this->numCredits);
            this->Controls->Add(this->label3);
            this->Controls->Add(this->txtCode);
            this->Controls->Add(this->label2);
            this->Controls->Add(this->cboDepartment);
            this->Controls->Add(this->label1);
            this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            this->MaximizeBox = false;
            this->MinimizeBox = false;
            this->Name = L"frmCourses";
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
            this->Text = L"Courses";
            (cli::safe_cast<System::ComponentModel::ISupportInitialize ^>(this->numCredits))->EndInit();
            this->panel1->ResumeLayout(false);
            (cli::safe_cast<System::ComponentModel::ISupportInitialize ^>(this->dataGridView1))->EndInit();
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion

	void LoadDepartments() {
		try {
			cboDepartment->DataSource = Db::Fill("SELECT department_id, name FROM departments ORDER BY name");
			cboDepartment->DisplayMember = "name";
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
				"SELECT c.course_id AS 'ID', c.code AS 'Code', c.title AS 'Title', c.credits AS 'Credits', "
				"       d.name AS 'Department', IF(c.is_active, 'Yes', 'No') AS 'Active', "
				"       c.department_id, c.description "
				"FROM courses c JOIN departments d ON d.department_id = c.department_id ORDER BY c.code");
			dataGridView1->Columns["department_id"]->Visible = false;
			dataGridView1->Columns["description"]->Visible = false;
			dataGridView1->Columns["ID"]->FillWeight = 8;
			dataGridView1->Columns["Code"]->FillWeight = 12;
			dataGridView1->Columns["Title"]->FillWeight = 40;
			dataGridView1->Columns["Credits"]->FillWeight = 10;
			dataGridView1->Columns["Department"]->FillWeight = 30;
			txtSearch_TextChanged(nullptr, nullptr);   // keep the current search applied
		}
		catch (Exception^ ex) {
			MessageBox::Show(Db::FriendlyError(ex), "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	void ClearForm() {
		globalCourseID = 0;
		cboDepartment->SelectedIndex = -1;
		txtCode->Text = "";
		txtTitle->Text = "";
		txtDescription->Text = "";
		numCredits->Value = 1;
		chkActive->Checked = true;
		dataGridView1->ClearSelection();
		cboDepartment->Focus();
	}

	bool ValidInput() {
		if (cboDepartment->SelectedIndex < 0 || txtCode->Text->Trim() == "" || txtTitle->Text->Trim() == "") {
			MessageBox::Show("Please select the department and enter the course code and title",
				"Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return false;
		}
		return true;
	}

	void AddParameters(MySqlCommand^ cmd) {
		cmd->Parameters->AddWithValue("@code", txtCode->Text->Trim());
		cmd->Parameters->AddWithValue("@title", txtTitle->Text->Trim());
		cmd->Parameters->AddWithValue("@credits", numCredits->Value);
		cmd->Parameters->AddWithValue("@dept", cboDepartment->SelectedValue);
		cmd->Parameters->AddWithValue("@desc", txtDescription->Text->Trim());
		cmd->Parameters->AddWithValue("@active", chkActive->Checked);
	}

	private: System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e) {
		if (!ValidInput()) return;
		try {
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"INSERT INTO courses (code, title, credits, department_id, description, is_active) "
				"VALUES (@code, @title, @credits, @dept, @desc, @active)");
			AddParameters(cmd);
			Db::Execute(cmd);
			Db::Audit(user->UserId, "CREATE", "courses", txtCode->Text->Trim(), txtTitle->Text->Trim());
			MessageBox::Show("Course is saved successfully");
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
		globalCourseID = Convert::ToInt32(row->Cells["ID"]->Value);
		cboDepartment->SelectedValue = row->Cells["department_id"]->Value;
		txtCode->Text = row->Cells["Code"]->Value->ToString();
		txtTitle->Text = row->Cells["Title"]->Value->ToString();
		numCredits->Value = Convert::ToDecimal(row->Cells["Credits"]->Value);
		txtDescription->Text = row->Cells["description"]->Value->ToString();
		chkActive->Checked = row->Cells["Active"]->Value->ToString() == "Yes";
	}

	private: System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalCourseID == 0) {
			MessageBox::Show("Select a course in the list first", "Select Course");
			return;
		}
		if (!ValidInput()) return;
		try {
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"UPDATE courses SET code = @code, title = @title, credits = @credits, department_id = @dept, "
				"description = @desc, is_active = @active WHERE course_id = @id");
			AddParameters(cmd);
			cmd->Parameters->AddWithValue("@id", globalCourseID);
			Db::Execute(cmd);
			Db::Audit(user->UserId, "UPDATE", "courses", globalCourseID.ToString(), txtTitle->Text->Trim());
			MessageBox::Show("Update is successful");
			LoadData();
			ClearForm();
		}
		catch (Exception^ ex) {
			MessageBox::Show(Db::FriendlyError(ex), "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	// Data integrity: MySQL refuses (error 1451) if the course has offerings / enrolled students
	private: System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalCourseID == 0) {
			MessageBox::Show("Select a course in the list first", "Select Course");
			return;
		}
		if (MessageBox::Show("Delete the course \"" + txtCode->Text + " - " + txtTitle->Text + "\"?", "Confirm Delete",
			MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes)
			return;
		try {
			MySqlCommand^ cmd = gcnew MySqlCommand("DELETE FROM courses WHERE course_id = @id");
			cmd->Parameters->AddWithValue("@id", globalCourseID);
			Db::Execute(cmd);
			Db::Audit(user->UserId, "DELETE", "courses", globalCourseID.ToString(), txtCode->Text);
			MessageBox::Show("The course is deleted successfully");
			LoadData();
			ClearForm();
		}
		catch (Exception^ ex) {
			MessageBox::Show(Db::FriendlyError(ex), "Delete Course", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	// Filter the grid as the user types (code, title or department)
	private: System::Void txtSearch_TextChanged(System::Object^ sender, System::EventArgs^ e) {
		DataTable^ dt = dynamic_cast<DataTable^>(dataGridView1->DataSource);
		if (dt == nullptr) return;
		String^ text = txtSearch->Text->Trim()->Replace("'", "''");
		dt->DefaultView->RowFilter = text == "" ? "" :
			String::Format("Code LIKE '%{0}%' OR Title LIKE '%{0}%' OR Department LIKE '%{0}%'", text);
	}

	private: System::Void btnCancel_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}

    private:
      System::Void cboDepartment_SelectedIndexChanged(System::Object ^ sender, System::EventArgs ^ e) {}

    private:
      System::Void txtDescription_TextChanged(System::Object ^ sender, System::EventArgs ^ e) {}
    };
    }
