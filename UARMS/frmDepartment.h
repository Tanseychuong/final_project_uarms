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
	/// Department registration: Save (Create), grid (Read), Update, Delete, Find by ID.
	/// Reference example for the other CRUD forms.
	/// </summary>
	public ref class frmDepartment : public System::Windows::Forms::Form
	{
		User^ user;
		int globalDeptID = 0;   // id of the department found / selected

	public:
		frmDepartment(User^ user)
		{
			InitializeComponent();
			this->user = user;
			LoadData();   // populate the DataGridView when the form opens
		}

	protected:
		~frmDepartment()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::TextBox^ txtCode;
	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::TextBox^ txtDepartment;
	private: System::Windows::Forms::Button^ btnSave;
	private: System::Windows::Forms::Button^ btnUpdate;
	private: System::Windows::Forms::Button^ btnDelete;
	private: System::Windows::Forms::Button^ btnCancel;
	private: System::Windows::Forms::Panel^ panel1;
	private: System::Windows::Forms::DataGridView^ dataGridView1;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::TextBox^ txtFind;
	private: System::Windows::Forms::Button^ btnFind;

	private:
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
            this->label1 = (gcnew System::Windows::Forms::Label());
            this->txtCode = (gcnew System::Windows::Forms::TextBox());
            this->label3 = (gcnew System::Windows::Forms::Label());
            this->txtDepartment = (gcnew System::Windows::Forms::TextBox());
            this->btnSave = (gcnew System::Windows::Forms::Button());
            this->btnUpdate = (gcnew System::Windows::Forms::Button());
            this->btnDelete = (gcnew System::Windows::Forms::Button());
            this->btnCancel = (gcnew System::Windows::Forms::Button());
            this->panel1 = (gcnew System::Windows::Forms::Panel());
            this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
            this->label2 = (gcnew System::Windows::Forms::Label());
            this->txtFind = (gcnew System::Windows::Forms::TextBox());
            this->btnFind = (gcnew System::Windows::Forms::Button());
            this->panel1->SuspendLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize ^>(this->dataGridView1))->BeginInit();
            this->SuspendLayout();
            //
            // label1
            //
            this->label1->AutoSize = true;
            this->label1->Location = System::Drawing::Point(30, 28);
            this->label1->Name = L"label1";
            this->label1->Size = System::Drawing::Size(54, 23);
            this->label1->TabIndex = 0;
            this->label1->Text = L"Code:";
            //
            // txtCode
            //
            this->txtCode->CharacterCasing = System::Windows::Forms::CharacterCasing::Upper;
            this->txtCode->ForeColor = System::Drawing::SystemColors::ScrollBar;
            this->txtCode->Location = System::Drawing::Point(150, 25);
            this->txtCode->MaxLength = 10;
            this->txtCode->Name = L"txtCode";
            this->txtCode->Size = System::Drawing::Size(120, 30);
            this->txtCode->TabIndex = 1;
            this->txtCode->Text = L"TYPE CODE";
            //
            // label3
            //
            this->label3->AutoSize = true;
            this->label3->Location = System::Drawing::Point(30, 68);
            this->label3->Name = L"label3";
            this->label3->Size = System::Drawing::Size(106, 23);
            this->label3->TabIndex = 2;
            this->label3->Text = L"Department:";
            //
            // txtDepartment
            //
            this->txtDepartment->ForeColor = System::Drawing::SystemColors::ScrollBar;
            this->txtDepartment->Location = System::Drawing::Point(150, 65);
            this->txtDepartment->MaxLength = 100;
            this->txtDepartment->Name = L"txtDepartment";
            this->txtDepartment->Size = System::Drawing::Size(520, 30);
            this->txtDepartment->TabIndex = 3;
            this->txtDepartment->Text = L"Type department here";
            //
            // btnSave
            //
            this->btnSave->BackColor = System::Drawing::Color::White;
            this->btnSave->Location = System::Drawing::Point(150, 110);
            this->btnSave->Name = L"btnSave";
            this->btnSave->Size = System::Drawing::Size(110, 34);
            this->btnSave->TabIndex = 4;
            this->btnSave->Text = L"Save";
            this->btnSave->UseVisualStyleBackColor = false;
            this->btnSave->Click += gcnew System::EventHandler(this, &frmDepartment::btnSave_Click);
            //
            // btnUpdate
            //
            this->btnUpdate->BackColor = System::Drawing::Color::White;
            this->btnUpdate->Location = System::Drawing::Point(287, 110);
            this->btnUpdate->Name = L"btnUpdate";
            this->btnUpdate->Size = System::Drawing::Size(110, 34);
            this->btnUpdate->TabIndex = 5;
            this->btnUpdate->Text = L"Update";
            this->btnUpdate->UseVisualStyleBackColor = false;
            this->btnUpdate->Click += gcnew System::EventHandler(this, &frmDepartment::btnUpdate_Click);
            //
            // btnDelete
            //
            this->btnDelete->BackColor = System::Drawing::Color::White;
            this->btnDelete->Location = System::Drawing::Point(424, 110);
            this->btnDelete->Name = L"btnDelete";
            this->btnDelete->Size = System::Drawing::Size(110, 34);
            this->btnDelete->TabIndex = 6;
            this->btnDelete->Text = L"Delete";
            this->btnDelete->UseVisualStyleBackColor = false;
            this->btnDelete->Click += gcnew System::EventHandler(this, &frmDepartment::btnDelete_Click);
            //
            // btnCancel
            //
            this->btnCancel->BackColor = System::Drawing::Color::White;
            this->btnCancel->Location = System::Drawing::Point(560, 110);
            this->btnCancel->Name = L"btnCancel";
            this->btnCancel->Size = System::Drawing::Size(110, 34);
            this->btnCancel->TabIndex = 7;
            this->btnCancel->Text = L"Close";
            this->btnCancel->UseVisualStyleBackColor = false;
            this->btnCancel->Click += gcnew System::EventHandler(this, &frmDepartment::btnCancel_Click);
            //
            // panel1
            //
            this->panel1->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->panel1->Controls->Add(this->dataGridView1);
            this->panel1->Location = System::Drawing::Point(30, 160);
            this->panel1->Name = L"panel1";
            this->panel1->Padding = System::Windows::Forms::Padding(4);
            this->panel1->Size = System::Drawing::Size(740, 270);
            this->panel1->TabIndex = 8;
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
            this->dataGridView1->Size = System::Drawing::Size(730, 260);
            this->dataGridView1->TabIndex = 0;
            this->dataGridView1->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(
                this, &frmDepartment::dataGridView1_CellClick);
            //
            // label2
            //
            this->label2->AutoSize = true;
            this->label2->Location = System::Drawing::Point(380, 450);
            this->label2->Name = L"label2";
            this->label2->Size = System::Drawing::Size(128, 23);
            this->label2->TabIndex = 9;
            this->label2->Text = L"Department ID:";
            //
            // txtFind
            //
            this->txtFind->ForeColor = System::Drawing::SystemColors::ScrollBar;
            this->txtFind->Location = System::Drawing::Point(515, 447);
            this->txtFind->Name = L"txtFind";
            this->txtFind->Size = System::Drawing::Size(120, 30);
            this->txtFind->TabIndex = 10;
            this->txtFind->Text = L"Search";
            //
            // btnFind
            //
            this->btnFind->BackColor = System::Drawing::Color::White;
            this->btnFind->Location = System::Drawing::Point(650, 444);
            this->btnFind->Name = L"btnFind";
            this->btnFind->Size = System::Drawing::Size(120, 34);
            this->btnFind->TabIndex = 11;
            this->btnFind->Text = L"Find";
            this->btnFind->UseVisualStyleBackColor = false;
            this->btnFind->Click += gcnew System::EventHandler(this, &frmDepartment::btnFind_Click);
            //
            // frmDepartment
            //
            this->AutoScaleDimensions = System::Drawing::SizeF(9, 23);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->BackColor = System::Drawing::Color::WhiteSmoke;
            this->ClientSize = System::Drawing::Size(800, 500);
            this->Controls->Add(this->btnFind);
            this->Controls->Add(this->txtFind);
            this->Controls->Add(this->label2);
            this->Controls->Add(this->panel1);
            this->Controls->Add(this->btnCancel);
            this->Controls->Add(this->btnDelete);
            this->Controls->Add(this->btnUpdate);
            this->Controls->Add(this->btnSave);
            this->Controls->Add(this->txtDepartment);
            this->Controls->Add(this->label3);
            this->Controls->Add(this->txtCode);
            this->Controls->Add(this->label1);
            this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            this->MaximizeBox = false;
            this->MinimizeBox = false;
            this->Name = L"frmDepartment";
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
            this->Text = L"Departments";
            this->panel1->ResumeLayout(false);
            (cli::safe_cast<System::ComponentModel::ISupportInitialize ^>(this->dataGridView1))->EndInit();
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion

	// Load the departments table into the DataGridView
	void LoadData() {
		try {
			dataGridView1->DataSource = Db::Fill(
				"SELECT department_id AS 'ID', code AS 'Code', name AS 'Department' FROM departments ORDER BY code");
			dataGridView1->Columns[0]->FillWeight = 15;
			dataGridView1->Columns[1]->FillWeight = 20;
			dataGridView1->Columns[2]->FillWeight = 65;
		}
		catch (Exception^ ex) {
			MessageBox::Show(Db::FriendlyError(ex), "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	// Reset the form after a save / update / delete
	void ClearForm() {
		txtCode->Text = "";
		txtDepartment->Text = "";
		txtFind->Text = "";
		globalDeptID = 0;
		dataGridView1->ClearSelection();
		txtCode->Focus();
	}

	bool ValidInput() {
		if (txtCode->Text->Trim() == "" || txtDepartment->Text->Trim() == "") {
			MessageBox::Show("Please enter the department code and name", "Data Entry Error",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return false;
		}
		return true;
	}

	// Add a new department
	private: System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e) {
		if (!ValidInput()) return;
		try {
			MySqlCommand^ check = gcnew MySqlCommand("SELECT COUNT(*) FROM departments WHERE code = @code OR name = @name");
			check->Parameters->AddWithValue("@code", txtCode->Text->Trim());
			check->Parameters->AddWithValue("@name", txtDepartment->Text->Trim());
			if (Convert::ToInt32(Db::Scalar(check)) > 0) {
				MessageBox::Show("Department already exists", "Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}

			MySqlCommand^ cmd = gcnew MySqlCommand("INSERT INTO departments (code, name) VALUES (@code, @name)");
			cmd->Parameters->AddWithValue("@code", txtCode->Text->Trim());
			cmd->Parameters->AddWithValue("@name", txtDepartment->Text->Trim());
			Db::Execute(cmd);
			Db::Audit(user->UserId, "CREATE", "departments", txtCode->Text->Trim(), txtDepartment->Text->Trim());
			MessageBox::Show("Department is saved successfully");
			LoadData();
			ClearForm();
		}
		catch (Exception^ ex) {
			MessageBox::Show(Db::FriendlyError(ex), "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	// Look up one department by id and show it on the form
	bool FindDepartment(int departmentID) {
		MySqlCommand^ cmd = gcnew MySqlCommand("SELECT * FROM departments WHERE department_id = @id");
		cmd->Parameters->AddWithValue("@id", departmentID);
		DataTable^ dt = Db::Fill(cmd);
		if (dt->Rows->Count == 0) return false;
		globalDeptID = departmentID;
		txtCode->Text = dt->Rows[0]["code"]->ToString();
		txtDepartment->Text = dt->Rows[0]["name"]->ToString();
		return true;
	}

	// Find a department by its ID
	private: System::Void btnFind_Click(System::Object^ sender, System::EventArgs^ e) {
		int departmentID = 0;
		if (!Int32::TryParse(txtFind->Text->Trim(), departmentID) || departmentID <= 0) {
			MessageBox::Show("Please enter a valid Department ID", "Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		try {
			if (!FindDepartment(departmentID)) {
				MessageBox::Show("The Department ID does not exist", "Find", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				ClearForm();
			}
		}
		catch (Exception^ ex) {
			MessageBox::Show(Db::FriendlyError(ex), "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	// Clicking a row in the grid selects that department
	private: System::Void dataGridView1_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
		if (e->RowIndex < 0) return;
		DataGridViewRow^ row = dataGridView1->Rows[e->RowIndex];
		globalDeptID = Convert::ToInt32(row->Cells[0]->Value);
		txtCode->Text = row->Cells[1]->Value->ToString();
		txtDepartment->Text = row->Cells[2]->Value->ToString();
		txtFind->Text = globalDeptID.ToString();
	}

	// Update the selected department
	private: System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalDeptID == 0) {
			MessageBox::Show("No Department selected for update", "Select Department");
			return;
		}
		if (!ValidInput()) return;
		try {
			MySqlCommand^ cmd = gcnew MySqlCommand("UPDATE departments SET code = @code, name = @name WHERE department_id = @id");
			cmd->Parameters->AddWithValue("@code", txtCode->Text->Trim());
			cmd->Parameters->AddWithValue("@name", txtDepartment->Text->Trim());
			cmd->Parameters->AddWithValue("@id", globalDeptID);
			Db::Execute(cmd);
			Db::Audit(user->UserId, "UPDATE", "departments", globalDeptID.ToString(), txtDepartment->Text->Trim());
			MessageBox::Show("Update is successful");
			LoadData();
			ClearForm();
		}
		catch (Exception^ ex) {
			MessageBox::Show(Db::FriendlyError(ex), "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	// Delete the selected department (refused by MySQL if programmes/courses/faculty still use it)
	private: System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalDeptID == 0) {
			MessageBox::Show("No Department selected for delete", "Select or Find Department");
			return;
		}
		if (MessageBox::Show("Delete the department \"" + txtDepartment->Text + "\"?", "Confirm Delete",
			MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes)
			return;
		try {
			MySqlCommand^ cmd = gcnew MySqlCommand("DELETE FROM departments WHERE department_id = @id");
			cmd->Parameters->AddWithValue("@id", globalDeptID);
			Db::Execute(cmd);
			Db::Audit(user->UserId, "DELETE", "departments", globalDeptID.ToString(), txtDepartment->Text);
			MessageBox::Show("The department is deleted successfully");
			LoadData();
			ClearForm();
		}
		catch (Exception^ ex) {
			MessageBox::Show(Db::FriendlyError(ex), "Delete Department", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	private: System::Void btnCancel_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	};
}
