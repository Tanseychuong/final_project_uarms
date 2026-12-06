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
	/// Programme registration (e.g. BSc Computer Science). Each programme belongs to a department.
	/// </summary>
	public ref class frmProgrammes : public System::Windows::Forms::Form
	{
		User^ user;
		int globalProgID = 0;   // id of the selected programme

	public:
		frmProgrammes(User^ user)
		{
			InitializeComponent();
			Placeholder::Set(txtCode, L"e.g. BSCS");
			Placeholder::Set(txtProgramme, L"Type the programme name");
			this->user = user;
			LoadDepartments();
			LoadData();
		}

	protected:
		~frmProgrammes()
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
	private: System::Windows::Forms::ComboBox^ cboDegree;
	private: System::Windows::Forms::Label^ label4;
	private: System::Windows::Forms::TextBox^ txtProgramme;
	private: System::Windows::Forms::Label^ label5;
	private: System::Windows::Forms::NumericUpDown^ numDuration;
	private: System::Windows::Forms::Label^ label6;
	private: System::Windows::Forms::NumericUpDown^ numCredits;
	private: System::Windows::Forms::CheckBox^ chkActive;
	private: System::Windows::Forms::Button^ btnSave;
	private: System::Windows::Forms::Button^ btnUpdate;
	private: System::Windows::Forms::Button^ btnDelete;
	private: System::Windows::Forms::Button^ btnCancel;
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
			this->cboDegree = (gcnew System::Windows::Forms::ComboBox());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->txtProgramme = (gcnew System::Windows::Forms::TextBox());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->numDuration = (gcnew System::Windows::Forms::NumericUpDown());
			this->label6 = (gcnew System::Windows::Forms::Label());
			this->numCredits = (gcnew System::Windows::Forms::NumericUpDown());
			this->chkActive = (gcnew System::Windows::Forms::CheckBox());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnDelete = (gcnew System::Windows::Forms::Button());
			this->btnCancel = (gcnew System::Windows::Forms::Button());
			this->panel1 = (gcnew System::Windows::Forms::Panel());
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numDuration))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numCredits))->BeginInit();
			this->panel1->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			this->SuspendLayout();
			//
			// label1
			//
			this->label1->AutoSize = true;
			this->label1->Location = System::Drawing::Point(30, 28);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(105, 23);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Department:";
			//
			// cboDepartment
			//
			this->cboDepartment->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboDepartment->Location = System::Drawing::Point(170, 25);
			this->cboDepartment->Name = L"cboDepartment";
			this->cboDepartment->Size = System::Drawing::Size(390, 31);
			this->cboDepartment->TabIndex = 1;
			//
			// label2
			//
			this->label2->AutoSize = true;
			this->label2->Location = System::Drawing::Point(30, 68);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(50, 23);
			this->label2->TabIndex = 2;
			this->label2->Text = L"Code:";
			//
			// txtCode
			//
			this->txtCode->CharacterCasing = System::Windows::Forms::CharacterCasing::Upper;
			this->txtCode->Location = System::Drawing::Point(170, 65);
			this->txtCode->MaxLength = 10;
			this->txtCode->Name = L"txtCode";
			this->txtCode->Size = System::Drawing::Size(130, 30);
			this->txtCode->TabIndex = 3;
			//
			// label3
			//
			this->label3->AutoSize = true;
			this->label3->Location = System::Drawing::Point(330, 68);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(107, 23);
			this->label3->TabIndex = 4;
			this->label3->Text = L"Degree Type:";
			//
			// cboDegree
			//
			this->cboDegree->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboDegree->Items->AddRange(gcnew cli::array< System::Object^  >(6) { L"BSc", L"BA", L"MSc", L"MA", L"PhD", L"Diploma" });
			this->cboDegree->Location = System::Drawing::Point(450, 65);
			this->cboDegree->Name = L"cboDegree";
			this->cboDegree->Size = System::Drawing::Size(110, 31);
			this->cboDegree->TabIndex = 5;
			//
			// label4
			//
			this->label4->AutoSize = true;
			this->label4->Location = System::Drawing::Point(30, 108);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(98, 23);
			this->label4->TabIndex = 6;
			this->label4->Text = L"Programme:";
			//
			// txtProgramme
			//
			this->txtProgramme->Location = System::Drawing::Point(170, 105);
			this->txtProgramme->MaxLength = 120;
			this->txtProgramme->Name = L"txtProgramme";
			this->txtProgramme->Size = System::Drawing::Size(590, 30);
			this->txtProgramme->TabIndex = 7;
			//
			// label5
			//
			this->label5->AutoSize = true;
			this->label5->Location = System::Drawing::Point(30, 148);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(124, 23);
			this->label5->TabIndex = 8;
			this->label5->Text = L"Duration (yrs):";
			//
			// numDuration
			//
			this->numDuration->Location = System::Drawing::Point(170, 146);
			this->numDuration->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 8, 0, 0, 0 });
			this->numDuration->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 0 });
			this->numDuration->Name = L"numDuration";
			this->numDuration->Size = System::Drawing::Size(70, 30);
			this->numDuration->TabIndex = 9;
			this->numDuration->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 4, 0, 0, 0 });
			//
			// label6
			//
			this->label6->AutoSize = true;
			this->label6->Location = System::Drawing::Point(330, 148);
			this->label6->Name = L"label6";
			this->label6->Size = System::Drawing::Size(144, 23);
			this->label6->TabIndex = 10;
			this->label6->Text = L"Required Credits:";
			//
			// numCredits
			//
			this->numCredits->DecimalPlaces = 1;
			this->numCredits->Location = System::Drawing::Point(480, 146);
			this->numCredits->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 200, 0, 0, 0 });
			this->numCredits->Name = L"numCredits";
			this->numCredits->Size = System::Drawing::Size(80, 30);
			this->numCredits->TabIndex = 11;
			this->numCredits->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 40, 0, 0, 0 });
			//
			// chkActive
			//
			this->chkActive->AutoSize = true;
			this->chkActive->Checked = true;
			this->chkActive->CheckState = System::Windows::Forms::CheckState::Checked;
			this->chkActive->Location = System::Drawing::Point(600, 147);
			this->chkActive->Name = L"chkActive";
			this->chkActive->Size = System::Drawing::Size(76, 27);
			this->chkActive->TabIndex = 12;
			this->chkActive->Text = L"Active";
			this->chkActive->UseVisualStyleBackColor = true;
			//
			// btnSave
			//
			this->btnSave->BackColor = System::Drawing::Color::White;
			this->btnSave->Location = System::Drawing::Point(170, 192);
			this->btnSave->Name = L"btnSave";
			this->btnSave->Size = System::Drawing::Size(110, 34);
			this->btnSave->TabIndex = 13;
			this->btnSave->Text = L"Save";
			this->btnSave->UseVisualStyleBackColor = false;
			this->btnSave->Click += gcnew System::EventHandler(this, &frmProgrammes::btnSave_Click);
			//
			// btnUpdate
			//
			this->btnUpdate->BackColor = System::Drawing::Color::White;
			this->btnUpdate->Location = System::Drawing::Point(300, 192);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(110, 34);
			this->btnUpdate->TabIndex = 14;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = false;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmProgrammes::btnUpdate_Click);
			//
			// btnDelete
			//
			this->btnDelete->BackColor = System::Drawing::Color::White;
			this->btnDelete->Location = System::Drawing::Point(430, 192);
			this->btnDelete->Name = L"btnDelete";
			this->btnDelete->Size = System::Drawing::Size(110, 34);
			this->btnDelete->TabIndex = 15;
			this->btnDelete->Text = L"Delete";
			this->btnDelete->UseVisualStyleBackColor = false;
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmProgrammes::btnDelete_Click);
			//
			// btnCancel
			//
			this->btnCancel->BackColor = System::Drawing::Color::White;
			this->btnCancel->Location = System::Drawing::Point(560, 192);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(110, 34);
			this->btnCancel->TabIndex = 16;
			this->btnCancel->Text = L"Close";
			this->btnCancel->UseVisualStyleBackColor = false;
			this->btnCancel->Click += gcnew System::EventHandler(this, &frmProgrammes::btnCancel_Click);
			//
			// panel1
			//
			this->panel1->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->panel1->Controls->Add(this->dataGridView1);
			this->panel1->Location = System::Drawing::Point(30, 245);
			this->panel1->Name = L"panel1";
			this->panel1->Padding = System::Windows::Forms::Padding(4);
			this->panel1->Size = System::Drawing::Size(830, 270);
			this->panel1->TabIndex = 17;
			//
			// dataGridView1
			//
			this->dataGridView1->AllowUserToAddRows = false;
			this->dataGridView1->AllowUserToDeleteRows = false;
			this->dataGridView1->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dataGridView1->BackgroundColor = System::Drawing::Color::White;
			this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dataGridView1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->dataGridView1->Location = System::Drawing::Point(4, 4);
			this->dataGridView1->MultiSelect = false;
			this->dataGridView1->Name = L"dataGridView1";
			this->dataGridView1->ReadOnly = true;
			this->dataGridView1->RowHeadersVisible = false;
			this->dataGridView1->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dataGridView1->Size = System::Drawing::Size(820, 260);
			this->dataGridView1->TabIndex = 0;
			this->dataGridView1->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmProgrammes::dataGridView1_CellClick);
			//
			// frmProgrammes
			//
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 23);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::WhiteSmoke;
			this->ClientSize = System::Drawing::Size(890, 540);
			this->Controls->Add(this->panel1);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->chkActive);
			this->Controls->Add(this->numCredits);
			this->Controls->Add(this->label6);
			this->Controls->Add(this->numDuration);
			this->Controls->Add(this->label5);
			this->Controls->Add(this->txtProgramme);
			this->Controls->Add(this->label4);
			this->Controls->Add(this->cboDegree);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->txtCode);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->cboDepartment);
			this->Controls->Add(this->label1);
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmProgrammes";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Programmes";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numDuration))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numCredits))->EndInit();
			this->panel1->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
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
				"SELECT p.programme_id AS 'ID', p.code AS 'Code', p.name AS 'Programme', p.degree_type AS 'Degree', "
				"       d.name AS 'Department', p.duration_years AS 'Years', p.required_credits AS 'Credits', "
				"       IF(p.is_active, 'Yes', 'No') AS 'Active', p.department_id "
				"FROM programmes p JOIN departments d ON d.department_id = p.department_id ORDER BY p.code");
			dataGridView1->Columns["department_id"]->Visible = false;
			dataGridView1->Columns["ID"]->FillWeight = 8;
			dataGridView1->Columns["Code"]->FillWeight = 12;
			dataGridView1->Columns["Programme"]->FillWeight = 35;
			dataGridView1->Columns["Department"]->FillWeight = 35;
		}
		catch (Exception^ ex) {
			MessageBox::Show(Db::FriendlyError(ex), "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	void ClearForm() {
		globalProgID = 0;
		cboDepartment->SelectedIndex = -1;
		txtCode->Text = "";
		txtProgramme->Text = "";
		cboDegree->SelectedIndex = -1;
		numDuration->Value = 4;
		numCredits->Value = 40;
		chkActive->Checked = true;
		dataGridView1->ClearSelection();
		cboDepartment->Focus();
	}

	bool ValidInput() {
		if (cboDepartment->SelectedIndex < 0 || txtCode->Text->Trim() == "" ||
			txtProgramme->Text->Trim() == "" || cboDegree->SelectedIndex < 0) {
			MessageBox::Show("Please select the department and degree type, and enter the code and programme name",
				"Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return false;
		}
		return true;
	}

	// Adds the form's values as @parameters (shared by Save and Update)
	void AddParameters(MySqlCommand^ cmd) {
		cmd->Parameters->AddWithValue("@dept", cboDepartment->SelectedValue);
		cmd->Parameters->AddWithValue("@code", txtCode->Text->Trim());
		cmd->Parameters->AddWithValue("@name", txtProgramme->Text->Trim());
		cmd->Parameters->AddWithValue("@degree", cboDegree->Text);
		cmd->Parameters->AddWithValue("@years", Decimal::ToInt32(numDuration->Value));
		cmd->Parameters->AddWithValue("@credits", numCredits->Value);
		cmd->Parameters->AddWithValue("@active", chkActive->Checked);
	}

	private: System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e) {
		if (!ValidInput()) return;
		try {
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"INSERT INTO programmes (department_id, code, name, degree_type, duration_years, required_credits, is_active) "
				"VALUES (@dept, @code, @name, @degree, @years, @credits, @active)");
			AddParameters(cmd);
			Db::Execute(cmd);
			Db::Audit(user->UserId, "CREATE", "programmes", txtCode->Text->Trim(), txtProgramme->Text->Trim());
			MessageBox::Show("Programme is saved successfully");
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
		globalProgID = Convert::ToInt32(row->Cells["ID"]->Value);
		cboDepartment->SelectedValue = row->Cells["department_id"]->Value;
		txtCode->Text = row->Cells["Code"]->Value->ToString();
		txtProgramme->Text = row->Cells["Programme"]->Value->ToString();
		cboDegree->Text = row->Cells["Degree"]->Value->ToString();
		numDuration->Value = Convert::ToDecimal(row->Cells["Years"]->Value);
		numCredits->Value = Convert::ToDecimal(row->Cells["Credits"]->Value);
		chkActive->Checked = row->Cells["Active"]->Value->ToString() == "Yes";
	}

	private: System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalProgID == 0) {
			MessageBox::Show("Select a programme in the list first", "Select Programme");
			return;
		}
		if (!ValidInput()) return;
		try {
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"UPDATE programmes SET department_id = @dept, code = @code, name = @name, degree_type = @degree, "
				"duration_years = @years, required_credits = @credits, is_active = @active WHERE programme_id = @id");
			AddParameters(cmd);
			cmd->Parameters->AddWithValue("@id", globalProgID);
			Db::Execute(cmd);
			Db::Audit(user->UserId, "UPDATE", "programmes", globalProgID.ToString(), txtProgramme->Text->Trim());
			MessageBox::Show("Update is successful");
			LoadData();
			ClearForm();
		}
		catch (Exception^ ex) {
			MessageBox::Show(Db::FriendlyError(ex), "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	private: System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalProgID == 0) {
			MessageBox::Show("Select a programme in the list first", "Select Programme");
			return;
		}
		if (MessageBox::Show("Delete the programme \"" + txtProgramme->Text + "\"?", "Confirm Delete",
			MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes)
			return;
		try {
			MySqlCommand^ cmd = gcnew MySqlCommand("DELETE FROM programmes WHERE programme_id = @id");
			cmd->Parameters->AddWithValue("@id", globalProgID);
			Db::Execute(cmd);
			Db::Audit(user->UserId, "DELETE", "programmes", globalProgID.ToString(), txtProgramme->Text);
			MessageBox::Show("The programme is deleted successfully");
			LoadData();
			ClearForm();
		}
		catch (Exception^ ex) {
			MessageBox::Show(Db::FriendlyError(ex), "Delete Programme", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	private: System::Void btnCancel_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	};
}
