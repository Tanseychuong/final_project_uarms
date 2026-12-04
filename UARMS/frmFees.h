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
	/// Student: fees billed / paid / balance per semester, and the payment history.
	/// Always filtered to the logged-in student.
	/// </summary>
	public ref class frmFees : public System::Windows::Forms::Form
	{
		User^ user;

	public:
		frmFees(User^ user)
		{
			InitializeComponent();
			this->user = user;
			LoadData();
		}

	protected:
		~frmFees()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::DataGridView^ dgvBalance;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::DataGridView^ dgvPayments;
	private: System::Windows::Forms::Label^ lblTotal;
	private: System::Windows::Forms::Button^ btnClose;

	private:
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->dgvBalance = (gcnew System::Windows::Forms::DataGridView());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->dgvPayments = (gcnew System::Windows::Forms::DataGridView());
			this->lblTotal = (gcnew System::Windows::Forms::Label());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvBalance))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvPayments))->BeginInit();
			this->SuspendLayout();
			//
			// label1
			//
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->label1->Location = System::Drawing::Point(30, 20);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(170, 23);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Fees by semester (GHS)";
			//
			// dgvBalance
			//
			this->dgvBalance->AllowUserToAddRows = false;
			this->dgvBalance->AllowUserToDeleteRows = false;
			this->dgvBalance->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvBalance->BackgroundColor = System::Drawing::Color::White;
			this->dgvBalance->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvBalance->Location = System::Drawing::Point(30, 50);
			this->dgvBalance->Name = L"dgvBalance";
			this->dgvBalance->ReadOnly = true;
			this->dgvBalance->RowHeadersVisible = false;
			this->dgvBalance->Size = System::Drawing::Size(740, 150);
			this->dgvBalance->TabIndex = 1;
			//
			// label2
			//
			this->label2->AutoSize = true;
			this->label2->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->label2->Location = System::Drawing::Point(30, 218);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(131, 23);
			this->label2->TabIndex = 2;
			this->label2->Text = L"Payment history";
			//
			// dgvPayments
			//
			this->dgvPayments->AllowUserToAddRows = false;
			this->dgvPayments->AllowUserToDeleteRows = false;
			this->dgvPayments->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvPayments->BackgroundColor = System::Drawing::Color::White;
			this->dgvPayments->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvPayments->Location = System::Drawing::Point(30, 248);
			this->dgvPayments->Name = L"dgvPayments";
			this->dgvPayments->ReadOnly = true;
			this->dgvPayments->RowHeadersVisible = false;
			this->dgvPayments->Size = System::Drawing::Size(740, 170);
			this->dgvPayments->TabIndex = 3;
			//
			// lblTotal
			//
			this->lblTotal->AutoSize = true;
			this->lblTotal->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Bold));
			this->lblTotal->ForeColor = System::Drawing::Color::Maroon;
			this->lblTotal->Location = System::Drawing::Point(30, 436);
			this->lblTotal->Name = L"lblTotal";
			this->lblTotal->Size = System::Drawing::Size(0, 28);
			this->lblTotal->TabIndex = 4;
			//
			// btnClose
			//
			this->btnClose->BackColor = System::Drawing::Color::White;
			this->btnClose->Location = System::Drawing::Point(660, 432);
			this->btnClose->Name = L"btnClose";
			this->btnClose->Size = System::Drawing::Size(110, 34);
			this->btnClose->TabIndex = 5;
			this->btnClose->Text = L"Close";
			this->btnClose->UseVisualStyleBackColor = false;
			this->btnClose->Click += gcnew System::EventHandler(this, &frmFees::btnClose_Click);
			//
			// frmFees
			//
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 23);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::WhiteSmoke;
			this->ClientSize = System::Drawing::Size(800, 485);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->lblTotal);
			this->Controls->Add(this->dgvPayments);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->dgvBalance);
			this->Controls->Add(this->label1);
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmFees";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"My Fees";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvBalance))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvPayments))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

	void LoadData() {
		try {
			MySqlCommand^ balance = gcnew MySqlCommand(
				"SELECT academic_year AS 'Year', term AS 'Semester', billed AS 'Billed', paid AS 'Paid', "
				"       billed - paid AS 'Balance' "
				"FROM v_fee_balance WHERE student_id = @me AND billed > 0 ORDER BY semester_id");
			balance->Parameters->AddWithValue("@me", user->PersonId);
			dgvBalance->DataSource = Db::Fill(balance);

			MySqlCommand^ payments = gcnew MySqlCommand(
				"SELECT DATE_FORMAT(fp.paid_on, '%Y-%m-%d') AS 'Date', CONCAT(s.academic_year, ' ', s.term) AS 'Semester', "
				"       fp.amount AS 'Amount', fp.method AS 'Method', fp.reference AS 'Reference' "
				"FROM fee_payments fp JOIN semesters s ON s.semester_id = fp.semester_id "
				"WHERE fp.student_id = @me ORDER BY fp.paid_on DESC");
			payments->Parameters->AddWithValue("@me", user->PersonId);
			dgvPayments->DataSource = Db::Fill(payments);

			MySqlCommand^ total = gcnew MySqlCommand(
				"SELECT COALESCE(SUM(billed - paid), 0) FROM v_fee_balance WHERE student_id = @me");
			total->Parameters->AddWithValue("@me", user->PersonId);
			Decimal outstanding = Convert::ToDecimal(Db::Scalar(total));
			lblTotal->Text = outstanding > 0
				? "Outstanding balance: GHS " + outstanding.ToString("N2")
				: "All fees paid. Thank you!";
		}
		catch (Exception^ ex) {
			MessageBox::Show(Db::FriendlyError(ex), "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	private: System::Void btnClose_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	};
}
