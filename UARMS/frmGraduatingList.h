#pragma once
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
	/// Graduating list: students who have earned their programme's required credits,
	/// with CGPA and degree class (First Class, Second Class Upper, ...).
	/// Comes from the v_graduating_list view in schema.sql.
	/// </summary>
	public ref class frmGraduatingList : public System::Windows::Forms::Form
	{
	public:
		frmGraduatingList(void)
		{
			InitializeComponent();
			LoadData();
		}

	protected:
		~frmGraduatingList()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::ComboBox^ cboProgramme;
	private: System::Windows::Forms::Button^ btnExport;
	private: System::Windows::Forms::Button^ btnClose;
	private: System::Windows::Forms::DataGridView^ dataGridView1;
	private: System::Windows::Forms::Label^ lblCount;

	private:
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->cboProgramme = (gcnew System::Windows::Forms::ComboBox());
			this->btnExport = (gcnew System::Windows::Forms::Button());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			this->lblCount = (gcnew System::Windows::Forms::Label());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			this->SuspendLayout();
			//
			// label1
			//
			this->label1->AutoSize = true;
			this->label1->Location = System::Drawing::Point(30, 28);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(98, 23);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Programme:";
			//
			// cboProgramme
			//
			this->cboProgramme->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboProgramme->Location = System::Drawing::Point(140, 25);
			this->cboProgramme->Name = L"cboProgramme";
			this->cboProgramme->Size = System::Drawing::Size(400, 31);
			this->cboProgramme->TabIndex = 1;
			this->cboProgramme->SelectedIndexChanged += gcnew System::EventHandler(this, &frmGraduatingList::cboProgramme_SelectedIndexChanged);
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
			this->btnExport->Click += gcnew System::EventHandler(this, &frmGraduatingList::btnExport_Click);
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
			this->btnClose->Click += gcnew System::EventHandler(this, &frmGraduatingList::btnClose_Click);
			//
			// dataGridView1
			//
			this->dataGridView1->AllowUserToAddRows = false;
			this->dataGridView1->AllowUserToDeleteRows = false;
			this->dataGridView1->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dataGridView1->BackgroundColor = System::Drawing::Color::White;
			this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dataGridView1->Location = System::Drawing::Point(30, 75);
			this->dataGridView1->Name = L"dataGridView1";
			this->dataGridView1->ReadOnly = true;
			this->dataGridView1->RowHeadersVisible = false;
			this->dataGridView1->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dataGridView1->Size = System::Drawing::Size(840, 390);
			this->dataGridView1->TabIndex = 4;
			//
			// lblCount
			//
			this->lblCount->AutoSize = true;
			this->lblCount->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->lblCount->Location = System::Drawing::Point(30, 480);
			this->lblCount->Name = L"lblCount";
			this->lblCount->Size = System::Drawing::Size(0, 23);
			this->lblCount->TabIndex = 5;
			//
			// frmGraduatingList
			//
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 23);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::WhiteSmoke;
			this->ClientSize = System::Drawing::Size(900, 520);
			this->Controls->Add(this->lblCount);
			this->Controls->Add(this->dataGridView1);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->btnExport);
			this->Controls->Add(this->cboProgramme);
			this->Controls->Add(this->label1);
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmGraduatingList";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Graduating List";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

	void LoadData() {
		try {
			dataGridView1->DataSource = Db::Fill(
				"SELECT student_number AS 'Student No.', student_name AS 'Name', programme AS 'Programme', "
				"       credits_attempted AS 'Credits', cgpa AS 'CGPA', degree_class AS 'Class' "
				"FROM v_graduating_list");
			dataGridView1->Columns["Name"]->FillWeight = 150;
			dataGridView1->Columns["Programme"]->FillWeight = 180;
			dataGridView1->Columns["Class"]->FillWeight = 140;

			cboProgramme->Items->Clear();
			cboProgramme->Items->Add("(All programmes)");
			for each (DataRow ^ row in Db::Fill("SELECT name FROM programmes ORDER BY name")->Rows)
				cboProgramme->Items->Add(row["name"]->ToString());
			cboProgramme->SelectedIndex = 0;   // also applies the filter and updates the count
		}
		catch (Exception^ ex) {
			MessageBox::Show(Db::FriendlyError(ex), "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	private: System::Void cboProgramme_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
		DataTable^ dt = dynamic_cast<DataTable^>(dataGridView1->DataSource);
		if (dt == nullptr) return;
		dt->DefaultView->RowFilter = cboProgramme->SelectedIndex <= 0 ? "" :
			"Programme = '" + cboProgramme->Text->Replace("'", "''") + "'";
		lblCount->Text = dt->DefaultView->Count + " student(s) qualified to graduate";
	}

	private: System::Void btnExport_Click(System::Object^ sender, System::EventArgs^ e) {
		GridExport::ToCsv(dataGridView1, "graduating_list.csv");
	}

	private: System::Void btnClose_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	};
}
