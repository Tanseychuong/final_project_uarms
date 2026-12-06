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
	/// Fee Payments (admin only): record, correct and delete the payments of one student.
	/// The student's outstanding balance (from the v_fee_balance view) is shown and refreshed
	/// after every change.
	/// </summary>
	public ref class frmFeePayments : public System::Windows::Forms::Form
	{
		User^ user;
		int globalPaymentID = 0;   // payment_id of the payment selected in the grid (0 = none)
		bool loading = false;      // true while the dropdowns are being filled

	public:
		frmFeePayments(User^ user)
		{
			InitializeComponent();
			this->user = user;
			Placeholder::Set(txtAmount, L"e.g. 2500.00");
			Placeholder::Set(txtReference, L"Receipt / transaction number (optional)");
			Placeholder::Set(txtSearch, L"Search by semester, method or reference");

			// Security: only the admin may open this form (checked here, not only in the menu)
			if (user == nullptr || !user->IsAdmin) {
				MessageBox::Show("Only the administrator can record fee payments.", "Access Denied",
					MessageBoxButtons::OK, MessageBoxIcon::Stop);
				this->Load += gcnew EventHandler(this, &frmFeePayments::CloseForm);
				return;
			}
			// the methods allowed by fee_payments.method ("Mobile Money" is stored as MobileMoney)
			cboMethod->Items->AddRange(gcnew cli::array<Object^>{ "Cash", "Bank", "Mobile Money", "Card", "Scholarship" });
			LoadLists();
			ClearForm();
		}

	protected:
		~frmFeePayments()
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
	private: System::Windows::Forms::Label^ lblDate;
	private: System::Windows::Forms::DateTimePicker^ dtpDate;
	private: System::Windows::Forms::Label^ lblAmount;
	private: System::Windows::Forms::TextBox^ txtAmount;
	private: System::Windows::Forms::Label^ lblMethod;
	private: System::Windows::Forms::ComboBox^ cboMethod;
	private: System::Windows::Forms::Label^ lblReference;
	private: System::Windows::Forms::TextBox^ txtReference;
	private: System::Windows::Forms::Label^ lblBalance;
	private: System::Windows::Forms::Button^ btnSave;
	private: System::Windows::Forms::Button^ btnUpdate;
	private: System::Windows::Forms::Button^ btnDelete;
	private: System::Windows::Forms::Button^ btnClear;
	private: System::Windows::Forms::Button^ btnClose;
	private: System::Windows::Forms::Label^ lblSearch;
	private: System::Windows::Forms::TextBox^ txtSearch;
	private: System::Windows::Forms::DataGridView^ dataGridView1;

	private:
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->lblStudent = (gcnew System::Windows::Forms::Label());
			this->cboStudent = (gcnew System::Windows::Forms::ComboBox());
			this->lblSemester = (gcnew System::Windows::Forms::Label());
			this->cboSemester = (gcnew System::Windows::Forms::ComboBox());
			this->lblDate = (gcnew System::Windows::Forms::Label());
			this->dtpDate = (gcnew System::Windows::Forms::DateTimePicker());
			this->lblAmount = (gcnew System::Windows::Forms::Label());
			this->txtAmount = (gcnew System::Windows::Forms::TextBox());
			this->lblMethod = (gcnew System::Windows::Forms::Label());
			this->cboMethod = (gcnew System::Windows::Forms::ComboBox());
			this->lblReference = (gcnew System::Windows::Forms::Label());
			this->txtReference = (gcnew System::Windows::Forms::TextBox());
			this->lblBalance = (gcnew System::Windows::Forms::Label());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnDelete = (gcnew System::Windows::Forms::Button());
			this->btnClear = (gcnew System::Windows::Forms::Button());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			this->lblSearch = (gcnew System::Windows::Forms::Label());
			this->txtSearch = (gcnew System::Windows::Forms::TextBox());
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			this->SuspendLayout();
			//
			// lblStudent
			//
			this->lblStudent->AutoSize = true;
			this->lblStudent->Text = L"Student:";
			this->lblStudent->Location = System::Drawing::Point(30, 23);
			this->lblStudent->Name = L"lblStudent";
			this->lblStudent->Size = System::Drawing::Size(64, 23);
			this->lblStudent->TabIndex = 0;
			//
			// cboStudent
			//
			this->cboStudent->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboStudent->SelectedIndexChanged += gcnew System::EventHandler(this, &frmFeePayments::cboStudent_SelectedIndexChanged);
			this->cboStudent->Location = System::Drawing::Point(165, 20);
			this->cboStudent->Name = L"cboStudent";
			this->cboStudent->Size = System::Drawing::Size(760, 31);
			this->cboStudent->TabIndex = 1;
			//
			// lblSemester
			//
			this->lblSemester->AutoSize = true;
			this->lblSemester->Text = L"Semester:";
			this->lblSemester->Location = System::Drawing::Point(30, 63);
			this->lblSemester->Name = L"lblSemester";
			this->lblSemester->Size = System::Drawing::Size(72, 23);
			this->lblSemester->TabIndex = 2;
			//
			// cboSemester
			//
			this->cboSemester->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboSemester->SelectedIndexChanged += gcnew System::EventHandler(this, &frmFeePayments::cboSemester_SelectedIndexChanged);
			this->cboSemester->Location = System::Drawing::Point(165, 60);
			this->cboSemester->Name = L"cboSemester";
			this->cboSemester->Size = System::Drawing::Size(300, 31);
			this->cboSemester->TabIndex = 3;
			//
			// lblDate
			//
			this->lblDate->AutoSize = true;
			this->lblDate->Text = L"Date Paid:";
			this->lblDate->Location = System::Drawing::Point(490, 63);
			this->lblDate->Name = L"lblDate";
			this->lblDate->Size = System::Drawing::Size(80, 23);
			this->lblDate->TabIndex = 4;
			//
			// dtpDate
			//
			this->dtpDate->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dtpDate->Location = System::Drawing::Point(625, 60);
			this->dtpDate->Name = L"dtpDate";
			this->dtpDate->Size = System::Drawing::Size(300, 30);
			this->dtpDate->TabIndex = 5;
			//
			// lblAmount
			//
			this->lblAmount->AutoSize = true;
			this->lblAmount->Text = L"Amount (GHS):";
			this->lblAmount->Location = System::Drawing::Point(30, 103);
			this->lblAmount->Name = L"lblAmount";
			this->lblAmount->Size = System::Drawing::Size(104, 23);
			this->lblAmount->TabIndex = 6;
			//
			// txtAmount
			//
			this->txtAmount->MaxLength = 12;
			this->txtAmount->Location = System::Drawing::Point(165, 100);
			this->txtAmount->Name = L"txtAmount";
			this->txtAmount->Size = System::Drawing::Size(300, 30);
			this->txtAmount->TabIndex = 7;
			//
			// lblMethod
			//
			this->lblMethod->AutoSize = true;
			this->lblMethod->Text = L"Method:";
			this->lblMethod->Location = System::Drawing::Point(490, 103);
			this->lblMethod->Name = L"lblMethod";
			this->lblMethod->Size = System::Drawing::Size(56, 23);
			this->lblMethod->TabIndex = 8;
			//
			// cboMethod
			//
			this->cboMethod->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboMethod->Location = System::Drawing::Point(625, 100);
			this->cboMethod->Name = L"cboMethod";
			this->cboMethod->Size = System::Drawing::Size(300, 31);
			this->cboMethod->TabIndex = 9;
			//
			// lblReference
			//
			this->lblReference->AutoSize = true;
			this->lblReference->Text = L"Reference:";
			this->lblReference->Location = System::Drawing::Point(30, 143);
			this->lblReference->Name = L"lblReference";
			this->lblReference->Size = System::Drawing::Size(80, 23);
			this->lblReference->TabIndex = 10;
			//
			// txtReference
			//
			this->txtReference->MaxLength = 60;
			this->txtReference->Location = System::Drawing::Point(165, 140);
			this->txtReference->Name = L"txtReference";
			this->txtReference->Size = System::Drawing::Size(300, 30);
			this->txtReference->TabIndex = 11;
			//
			// lblBalance
			//
			this->lblBalance->AutoSize = true;
			this->lblBalance->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->lblBalance->ForeColor = System::Drawing::Color::Maroon;
			this->lblBalance->Text = L"Select a student to see their balance.";
			this->lblBalance->Location = System::Drawing::Point(30, 183);
			this->lblBalance->Name = L"lblBalance";
			this->lblBalance->Size = System::Drawing::Size(900, 23);
			this->lblBalance->TabIndex = 12;
			//
			// btnSave
			//
			this->btnSave->BackColor = System::Drawing::Color::Maroon;
			this->btnSave->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnSave->ForeColor = System::Drawing::Color::White;
			this->btnSave->Text = L"Save";
			this->btnSave->UseVisualStyleBackColor = false;
			this->btnSave->Click += gcnew System::EventHandler(this, &frmFeePayments::btnSave_Click);
			this->btnSave->Location = System::Drawing::Point(165, 225);
			this->btnSave->Name = L"btnSave";
			this->btnSave->Size = System::Drawing::Size(110, 34);
			this->btnSave->TabIndex = 13;
			//
			// btnUpdate
			//
			this->btnUpdate->BackColor = System::Drawing::Color::White;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = false;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmFeePayments::btnUpdate_Click);
			this->btnUpdate->Location = System::Drawing::Point(290, 225);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(110, 34);
			this->btnUpdate->TabIndex = 14;
			//
			// btnDelete
			//
			this->btnDelete->BackColor = System::Drawing::Color::White;
			this->btnDelete->Text = L"Delete";
			this->btnDelete->UseVisualStyleBackColor = false;
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmFeePayments::btnDelete_Click);
			this->btnDelete->Location = System::Drawing::Point(415, 225);
			this->btnDelete->Name = L"btnDelete";
			this->btnDelete->Size = System::Drawing::Size(110, 34);
			this->btnDelete->TabIndex = 15;
			//
			// btnClear
			//
			this->btnClear->BackColor = System::Drawing::Color::White;
			this->btnClear->Text = L"Clear";
			this->btnClear->UseVisualStyleBackColor = false;
			this->btnClear->Click += gcnew System::EventHandler(this, &frmFeePayments::btnClear_Click);
			this->btnClear->Location = System::Drawing::Point(540, 225);
			this->btnClear->Name = L"btnClear";
			this->btnClear->Size = System::Drawing::Size(110, 34);
			this->btnClear->TabIndex = 16;
			//
			// btnClose
			//
			this->btnClose->BackColor = System::Drawing::Color::White;
			this->btnClose->Text = L"Close";
			this->btnClose->UseVisualStyleBackColor = false;
			this->btnClose->Click += gcnew System::EventHandler(this, &frmFeePayments::btnClose_Click);
			this->btnClose->Location = System::Drawing::Point(665, 225);
			this->btnClose->Name = L"btnClose";
			this->btnClose->Size = System::Drawing::Size(110, 34);
			this->btnClose->TabIndex = 17;
			//
			// lblSearch
			//
			this->lblSearch->AutoSize = true;
			this->lblSearch->Text = L"Search:";
			this->lblSearch->Location = System::Drawing::Point(30, 318);
			this->lblSearch->Name = L"lblSearch";
			this->lblSearch->Size = System::Drawing::Size(56, 23);
			this->lblSearch->TabIndex = 18;
			//
			// txtSearch
			//
			this->txtSearch->Location = System::Drawing::Point(165, 315);
			this->txtSearch->Name = L"txtSearch";
			this->txtSearch->Size = System::Drawing::Size(400, 30);
			this->txtSearch->TextChanged += gcnew System::EventHandler(this, &frmFeePayments::txtSearch_TextChanged);
			this->txtSearch->TabIndex = 19;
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
			this->dataGridView1->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmFeePayments::dataGridView1_CellClick);
			this->dataGridView1->Location = System::Drawing::Point(30, 360);
			this->dataGridView1->Name = L"dataGridView1";
			this->dataGridView1->Size = System::Drawing::Size(900, 260);
			this->dataGridView1->TabIndex = 20;
			//
			// frmFeePayments
			//
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 23);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::WhiteSmoke;
			this->ClientSize = System::Drawing::Size(960, 640);
			this->Controls->Add(this->dataGridView1);
			this->Controls->Add(this->txtSearch);
			this->Controls->Add(this->lblSearch);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->lblBalance);
			this->Controls->Add(this->txtReference);
			this->Controls->Add(this->lblReference);
			this->Controls->Add(this->cboMethod);
			this->Controls->Add(this->lblMethod);
			this->Controls->Add(this->txtAmount);
			this->Controls->Add(this->lblAmount);
			this->Controls->Add(this->dtpDate);
			this->Controls->Add(this->lblDate);
			this->Controls->Add(this->cboSemester);
			this->Controls->Add(this->lblSemester);
			this->Controls->Add(this->cboStudent);
			this->Controls->Add(this->lblStudent);
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmFeePayments";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Fee Payments";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	void CloseForm(Object^, EventArgs^) { this->Close(); }

	// ---- Loading --------------------------------------------------------------------------
	void LoadLists() {
		try {
			loading = true;
			cboStudent->DataSource = Db::Fill(
				"SELECT s.person_id, CONCAT(s.student_number, '  -  ', p.first_name, ' ', p.last_name, '  (', s.status, ')') AS display "
				"FROM students s JOIN persons p ON p.person_id = s.person_id ORDER BY s.student_number");
			cboStudent->DisplayMember = "display";
			cboStudent->ValueMember = "person_id";
			cboStudent->SelectedIndex = -1;

			cboSemester->DataSource = Db::Fill(
				"SELECT semester_id, CONCAT(academic_year, ' ', term) AS display FROM semesters ORDER BY start_date DESC");
			cboSemester->DisplayMember = "display";
			cboSemester->ValueMember = "semester_id";
			cboSemester->SelectedIndex = -1;
		}
		catch (Exception^ ex) {
			MessageBox::Show(Db::FriendlyError(ex), "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
		loading = false;
	}

	int StudentId() {
		return cboStudent->SelectedValue == nullptr ? 0 : Convert::ToInt32(cboStudent->SelectedValue);
	}

	/// The selected student's payments, and their balance.
	void LoadData() {
		try {
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"SELECT fp.payment_id AS 'ID', DATE_FORMAT(fp.paid_on, '%Y-%m-%d') AS 'Date', "
				"       CONCAT(s.academic_year, ' ', s.term) AS 'Semester', fp.amount AS 'Amount', "
				"       IF(fp.method = 'MobileMoney', 'Mobile Money', fp.method) AS 'Method', "
				"       IFNULL(fp.reference, '') AS 'Reference', fp.semester_id, fp.paid_on "
				"FROM fee_payments fp JOIN semesters s ON s.semester_id = fp.semester_id "
				"WHERE fp.student_id = @s ORDER BY fp.paid_on DESC");
			cmd->Parameters->AddWithValue("@s", StudentId());
			dataGridView1->DataSource = Db::Fill(cmd);
			dataGridView1->Columns["semester_id"]->Visible = false;
			dataGridView1->Columns["paid_on"]->Visible = false;
			dataGridView1->Columns["ID"]->FillWeight = 40;
			dataGridView1->Columns["Amount"]->DefaultCellStyle->Format = "N2";
			txtSearch_TextChanged(nullptr, nullptr);   // keep the current search applied
			ShowBalance();
		}
		catch (Exception^ ex) {
			MessageBox::Show(Db::FriendlyError(ex), "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	/// Outstanding balance from the v_fee_balance view: in total, and for the chosen semester.
	void ShowBalance() {
		if (StudentId() == 0) {
			lblBalance->Text = "Select a student to see their balance.";
			return;
		}
		MySqlCommand^ cmd = gcnew MySqlCommand(
			"SELECT COALESCE(SUM(billed - paid), 0), "
			"       COALESCE(SUM(IF(semester_id = @sem, billed - paid, 0)), 0) "
			"FROM v_fee_balance WHERE student_id = @s");
		cmd->Parameters->AddWithValue("@s", StudentId());
		cmd->Parameters->AddWithValue("@sem", cboSemester->SelectedValue == nullptr ? (Object^)0 : cboSemester->SelectedValue);
		DataRow^ r = Db::Fill(cmd)->Rows[0];
		Decimal total = Convert::ToDecimal(r[0]);
		String^ text = total > 0 ? "Outstanding balance: GHS " + total.ToString("N2") : (String^)"No outstanding balance.";
		if (cboSemester->SelectedValue != nullptr)
			text += "      " + cboSemester->Text + ": GHS " + Convert::ToDecimal(r[1]).ToString("N2");
		lblBalance->Text = text;
		lblBalance->ForeColor = total > 0 ? Color::Maroon : Color::DarkGreen;
	}

	void ClearForm() {
		globalPaymentID = 0;
		txtAmount->Text = "";
		cboMethod->SelectedIndex = 0;   // Cash
		txtReference->Text = "";
		dtpDate->Value = DateTime::Today;
		dataGridView1->ClearSelection();
		txtAmount->Focus();
	}

	/// Checks the boxes: student and semester chosen, amount a number greater than 0.
	bool ValidInput(Decimal% amount) {
		if (StudentId() == 0 || cboSemester->SelectedValue == nullptr) {
			MessageBox::Show("Please select the student and the semester", "Data Entry Error",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return false;
		}
		if (!Decimal::TryParse(txtAmount->Text->Trim(), amount) || amount <= 0) {
			MessageBox::Show("The amount must be a number greater than 0", "Data Entry Error",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			txtAmount->Focus();
			return false;
		}
		if (dtpDate->Value.Date > DateTime::Today) {
			MessageBox::Show("The payment date cannot be in the future", "Data Entry Error",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return false;
		}
		return true;
	}

	void AddParameters(MySqlCommand^ cmd, Decimal amount) {
		cmd->Parameters->AddWithValue("@s", StudentId());
		cmd->Parameters->AddWithValue("@sem", cboSemester->SelectedValue);
		cmd->Parameters->AddWithValue("@amount", Decimal::Round(amount, 2));
		cmd->Parameters->AddWithValue("@method", cboMethod->Text->Replace(" ", ""));   // Mobile Money -> MobileMoney
		cmd->Parameters->AddWithValue("@ref", txtReference->Text->Trim() == ""
			? (Object^)DBNull::Value : (Object^)txtReference->Text->Trim());
		cmd->Parameters->AddWithValue("@date", dtpDate->Value.Date);
		cmd->Parameters->AddWithValue("@me", user->PersonId);
	}

	// ---- Events ----------------------------------------------------------------------------
	private: System::Void cboStudent_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
		if (loading || user == nullptr) return;
		ClearForm();
		LoadData();
	}

	private: System::Void cboSemester_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
		if (loading || user == nullptr) return;
		try { ShowBalance(); }
		catch (Exception^ ex) {
			MessageBox::Show(Db::FriendlyError(ex), "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	private: System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e) {
		Decimal amount;
		if (!ValidInput(amount)) return;
		try {
			// recorded_by is an admin_staff member: the logged-in admin (NULL if they have no staff record)
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"INSERT INTO fee_payments (student_id, semester_id, amount, method, reference, paid_on, recorded_by) "
				"VALUES (@s, @sem, @amount, @method, @ref, @date, (SELECT person_id FROM admin_staff WHERE person_id = @me))");
			AddParameters(cmd, amount);
			Db::Execute(cmd);
			Db::Audit(user->UserId, "CREATE", "fee_payments", StudentId().ToString(),
				"GHS " + amount.ToString("N2") + " " + cboMethod->Text);
			MessageBox::Show("Payment is saved successfully");
			ClearForm();
			LoadData();
		}
		catch (Exception^ ex) {
			MessageBox::Show(Db::FriendlyError(ex), "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	private: System::Void dataGridView1_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
		if (e->RowIndex < 0) return;
		DataGridViewRow^ row = dataGridView1->Rows[e->RowIndex];
		globalPaymentID = Convert::ToInt32(row->Cells["ID"]->Value);
		cboSemester->SelectedValue = row->Cells["semester_id"]->Value;
		dtpDate->Value = Convert::ToDateTime(row->Cells["paid_on"]->Value);
		txtAmount->Text = Convert::ToDecimal(row->Cells["Amount"]->Value).ToString("0.00");
		cboMethod->SelectedItem = row->Cells["Method"]->Value->ToString();
		txtReference->Text = row->Cells["Reference"]->Value->ToString();
	}

	private: System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalPaymentID == 0) {
			MessageBox::Show("Select a payment in the list first", "Select Payment");
			return;
		}
		Decimal amount;
		if (!ValidInput(amount)) return;
		try {
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"UPDATE fee_payments SET semester_id = @sem, amount = @amount, method = @method, reference = @ref, "
				"paid_on = @date WHERE payment_id = @id AND student_id = @s");
			AddParameters(cmd, amount);
			cmd->Parameters->AddWithValue("@id", globalPaymentID);
			Db::Execute(cmd);
			Db::Audit(user->UserId, "UPDATE", "fee_payments", globalPaymentID.ToString(),
				"GHS " + amount.ToString("N2") + " " + cboMethod->Text);
			MessageBox::Show("Update is successful");
			ClearForm();
			LoadData();
		}
		catch (Exception^ ex) {
			MessageBox::Show(Db::FriendlyError(ex), "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	private: System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalPaymentID == 0) {
			MessageBox::Show("Select a payment in the list first", "Select Payment");
			return;
		}
		if (MessageBox::Show("Delete the payment of GHS " + txtAmount->Text + " (" + cboSemester->Text + ")?",
			"Confirm Delete", MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes)
			return;
		try {
			MySqlCommand^ cmd = gcnew MySqlCommand("DELETE FROM fee_payments WHERE payment_id = @id AND student_id = @s");
			cmd->Parameters->AddWithValue("@id", globalPaymentID);
			cmd->Parameters->AddWithValue("@s", StudentId());
			Db::Execute(cmd);
			Db::Audit(user->UserId, "DELETE", "fee_payments", globalPaymentID.ToString(), "GHS " + txtAmount->Text);
			MessageBox::Show("The payment is deleted successfully");
			ClearForm();
			LoadData();
		}
		catch (Exception^ ex) {
			MessageBox::Show(Db::FriendlyError(ex), "Delete Payment", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	// Filter the grid as the user types (semester, method or reference)
	private: System::Void txtSearch_TextChanged(System::Object^ sender, System::EventArgs^ e) {
		DataTable^ dt = dynamic_cast<DataTable^>(dataGridView1->DataSource);
		if (dt == nullptr) return;
		String^ text = txtSearch->Text->Trim()->Replace("'", "''")->Replace("[", "")->Replace("%", "")->Replace("*", "");
		dt->DefaultView->RowFilter = text == "" ? "" :
			String::Format("Semester LIKE '%{0}%' OR Method LIKE '%{0}%' OR Reference LIKE '%{0}%'", text);
	}

	private: System::Void btnClear_Click(System::Object^ sender, System::EventArgs^ e) {
		ClearForm();
	}

	private: System::Void btnClose_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	};
}
