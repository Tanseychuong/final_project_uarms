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
	/// Sign-in form. Checks the username and password against user_accounts.
	/// Passwords are stored as SHA-256(salt + password); the comparison happens in MySQL.
	/// </summary>
	public ref class frmLogin : public System::Windows::Forms::Form
	{
	public:
		User^ user = gcnew User();   // read by mainProgram.cpp after the form closes

		frmLogin(void)
		{
			InitializeComponent();
			Placeholder::Set(txtUsername, L"Type your username");
			Placeholder::Set(txtPassword, L"Type your password");
		}

	protected:
		~frmLogin()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ lblTitle;
	private: System::Windows::Forms::Label^ lblSubtitle;
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::TextBox^ txtUsername;
	private: System::Windows::Forms::TextBox^ txtPassword;
	private: System::Windows::Forms::Button^ btnLogin;
	private: System::Windows::Forms::Button^ btnCancel;
	private: System::Windows::Forms::Label^ lblHint;

	private:
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
            this->lblTitle = (gcnew System::Windows::Forms::Label());
            this->lblSubtitle = (gcnew System::Windows::Forms::Label());
            this->label1 = (gcnew System::Windows::Forms::Label());
            this->label2 = (gcnew System::Windows::Forms::Label());
            this->txtUsername = (gcnew System::Windows::Forms::TextBox());
            this->txtPassword = (gcnew System::Windows::Forms::TextBox());
            this->btnLogin = (gcnew System::Windows::Forms::Button());
            this->btnCancel = (gcnew System::Windows::Forms::Button());
            this->lblHint = (gcnew System::Windows::Forms::Label());
            this->SuspendLayout();
            //
            // lblTitle
            //
            this->lblTitle->AutoSize = true;
            this->lblTitle->Font =
                (gcnew System::Drawing::Font(L"Segoe UI", 20, System::Drawing::FontStyle::Bold));
            this->lblTitle->ForeColor = System::Drawing::Color::Maroon;
            this->lblTitle->Location = System::Drawing::Point(177, 9);
            this->lblTitle->Name = L"lblTitle";
            this->lblTitle->Size = System::Drawing::Size(142, 46);
            this->lblTitle->TabIndex = 0;
            this->lblTitle->Text = L"UARMS";
            this->lblTitle->Click += gcnew System::EventHandler(this, &frmLogin::lblTitle_Click);
            //
            // lblSubtitle
            //
            this->lblSubtitle->AutoSize = true;
            this->lblSubtitle->ForeColor = System::Drawing::Color::DimGray;
            this->lblSubtitle->Location = System::Drawing::Point(40, 70);
            this->lblSubtitle->Name = L"lblSubtitle";
            this->lblSubtitle->Size = System::Drawing::Size(387, 23);
            this->lblSubtitle->TabIndex = 1;
            this->lblSubtitle->Text = L"University Academic Record Management System";
            //
            // label1
            //
            this->label1->AutoSize = true;
            this->label1->Location = System::Drawing::Point(40, 117);
            this->label1->Name = L"label1";
            this->label1->Size = System::Drawing::Size(91, 23);
            this->label1->TabIndex = 2;
            this->label1->Text = L"Username:";
            //
            // label2
            //
            this->label2->AutoSize = true;
            this->label2->Location = System::Drawing::Point(40, 160);
            this->label2->Name = L"label2";
            this->label2->Size = System::Drawing::Size(84, 23);
            this->label2->TabIndex = 4;
            this->label2->Text = L"Password:";
            //
            // txtUsername
            //
            this->txtUsername->CausesValidation = false;
            this->txtUsername->Location = System::Drawing::Point(150, 114);
            this->txtUsername->Name = L"txtUsername";
            this->txtUsername->Size = System::Drawing::Size(250, 30);
            this->txtUsername->TabIndex = 3;
            //
            // txtPassword
            //
            this->txtPassword->Location = System::Drawing::Point(150, 157);
            this->txtPassword->Name = L"txtPassword";
            this->txtPassword->PasswordChar = '*';
            this->txtPassword->Size = System::Drawing::Size(250, 30);
            this->txtPassword->TabIndex = 5;
            this->txtPassword->UseSystemPasswordChar = true;
            //
            // btnLogin
            //
            this->btnLogin->BackColor = System::Drawing::Color::Maroon;
            this->btnLogin->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnLogin->ForeColor = System::Drawing::Color::White;
            this->btnLogin->Location = System::Drawing::Point(150, 205);
            this->btnLogin->Name = L"btnLogin";
            this->btnLogin->Size = System::Drawing::Size(120, 38);
            this->btnLogin->TabIndex = 6;
            this->btnLogin->Text = L"Login";
            this->btnLogin->UseVisualStyleBackColor = false;
            this->btnLogin->Click += gcnew System::EventHandler(this, &frmLogin::btnLogin_Click);
            //
            // btnCancel
            //
            this->btnCancel->BackColor = System::Drawing::Color::White;
            this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
            this->btnCancel->Location = System::Drawing::Point(280, 205);
            this->btnCancel->Name = L"btnCancel";
            this->btnCancel->Size = System::Drawing::Size(120, 38);
            this->btnCancel->TabIndex = 7;
            this->btnCancel->Text = L"Cancel";
            this->btnCancel->UseVisualStyleBackColor = false;
            this->btnCancel->Click += gcnew System::EventHandler(this, &frmLogin::btnCancel_Click);
            //
            // lblHint
            //
            this->lblHint->AutoSize = true;
            this->lblHint->ForeColor = System::Drawing::Color::Gray;
            this->lblHint->Location = System::Drawing::Point(150, 258);
            this->lblHint->Name = L"lblHint";
            this->lblHint->Size = System::Drawing::Size(248, 23);
            this->lblHint->TabIndex = 8;
            this->lblHint->Text = L"Demo login: admin / admin123";
            //
            // frmLogin
            //
            this->AcceptButton = this->btnLogin;
            this->AutoScaleDimensions = System::Drawing::SizeF(9, 23);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->BackColor = System::Drawing::Color::White;
            this->CancelButton = this->btnCancel;
            this->ClientSize = System::Drawing::Size(511, 300);
            this->Controls->Add(this->lblHint);
            this->Controls->Add(this->btnCancel);
            this->Controls->Add(this->btnLogin);
            this->Controls->Add(this->txtPassword);
            this->Controls->Add(this->label2);
            this->Controls->Add(this->txtUsername);
            this->Controls->Add(this->label1);
            this->Controls->Add(this->lblSubtitle);
            this->Controls->Add(this->lblTitle);
            this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            this->MaximizeBox = false;
            this->MinimizeBox = false;
            this->Name = L"frmLogin";
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
            this->Text = L"UARMS - Sign In";
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion

	private: System::Void btnCancel_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}

	// Authenticate the user
	private: System::Void btnLogin_Click(System::Object^ sender, System::EventArgs^ e) {
		String^ username = txtUsername->Text->Trim();
		String^ password = txtPassword->Text;
		if (username->Length == 0 || password->Length == 0) {
			MessageBox::Show("Please enter your username and password", "Login",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}

		try {
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"SELECT u.user_id, u.person_id, u.username, u.role, "
				"       CONCAT(p.first_name, ' ', p.last_name) AS full_name "
				"FROM user_accounts u JOIN persons p ON p.person_id = u.person_id "
				"WHERE u.username = @user AND u.is_active = 1 "
				"  AND u.password_hash = SHA2(CONCAT(u.password_salt, @pwd), 256)");
			cmd->Parameters->AddWithValue("@user", username);
			cmd->Parameters->AddWithValue("@pwd", password);
			DataTable^ dt = Db::Fill(cmd);

			if (dt->Rows->Count == 1) {
				DataRow^ row = dt->Rows[0];
				user->UserId = Convert::ToInt32(row["user_id"]);
				user->PersonId = Convert::ToInt32(row["person_id"]);
				user->Username = row["username"]->ToString();
				user->FullName = row["full_name"]->ToString();
				user->Role = User::ParseRole(row["role"]->ToString());

				MySqlCommand^ stamp = gcnew MySqlCommand("UPDATE user_accounts SET last_login = NOW() WHERE user_id = @id");
				stamp->Parameters->AddWithValue("@id", user->UserId);
				Db::Execute(stamp);
				Db::Audit(user->UserId, "LOGIN", "user_accounts", user->UserId.ToString(), nullptr);

				this->DialogResult = System::Windows::Forms::DialogResult::OK;
				this->Close();
			}
			else {
				MessageBox::Show("Username or Password is incorrect", "Login",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				txtPassword->Clear();
				txtPassword->Focus();
			}
		}
		catch (Exception^ ex) {
			MessageBox::Show(Db::FriendlyError(ex), "Database Connection Error",
				MessageBoxButtons::OK, MessageBoxIcon::Error);
		}
	}

    private:
      System::Void lblTitle_Click(System::Object ^ sender, System::EventArgs ^ e) {}
    };
    }
