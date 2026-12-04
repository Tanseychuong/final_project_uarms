#pragma once
/*
 * Db.h
 * One place for the database connection, so the connection string is not
 * copied into every form (as it was in the AshesiMIS lab).
 *
 * The settings come from config\db.ini (copy config\db.example.ini and put in
 * YOUR MySQL password - db.ini is never committed to GitHub).
 *
 * Usage in a form (same MySqlCommand + @parameters style as the lab):
 *
 *     MySqlCommand^ cmd = gcnew MySqlCommand("SELECT * FROM courses WHERE course_id = @id");
 *     cmd->Parameters->AddWithValue("@id", courseId);
 *     dataGridView1->DataSource = Db::Fill(cmd);
 *
 * ALWAYS use @parameters for values the user typed - never join them into the SQL text.
 */

namespace UARMS {

	using namespace System;
	using namespace System::Data;
	using namespace System::IO;
	using namespace MySql::Data::MySqlClient;

	public ref class Db abstract sealed
	{
	public:
		/// Connection string built from config\db.ini (loaded once).
		static property String^ ConnectionString {
			String^ get() {
				if (connectionString == nullptr)
					connectionString = LoadConnectionString();
				return connectionString;
			}
		}

		/// Run a SELECT and return the rows as a DataTable (ready for a DataGridView or ComboBox).
		static DataTable^ Fill(MySqlCommand^ cmd) {
			MySqlConnection^ conn = gcnew MySqlConnection(ConnectionString);
			try {
				conn->Open();
				cmd->Connection = conn;
				DataTable^ dt = gcnew DataTable();
				MySqlDataAdapter^ da = gcnew MySqlDataAdapter(cmd);
				da->Fill(dt);
				return dt;
			}
			finally {
				conn->Close();
			}
		}

		static DataTable^ Fill(String^ sql) {
			return Fill(gcnew MySqlCommand(sql));
		}

		/// Run INSERT / UPDATE / DELETE. Returns the number of rows changed.
		static int Execute(MySqlCommand^ cmd) {
			MySqlConnection^ conn = gcnew MySqlConnection(ConnectionString);
			try {
				conn->Open();
				cmd->Connection = conn;
				return cmd->ExecuteNonQuery();
			}
			finally {
				conn->Close();
			}
		}

		/// Run a query that returns a single value (e.g. COUNT(*)). Returns nullptr if there is no row.
		static Object^ Scalar(MySqlCommand^ cmd) {
			MySqlConnection^ conn = gcnew MySqlConnection(ConnectionString);
			try {
				conn->Open();
				cmd->Connection = conn;
				Object^ value = cmd->ExecuteScalar();
				return (value == DBNull::Value) ? nullptr : value;
			}
			finally {
				conn->Close();
			}
		}

		/// Writes a row to audit_log (who changed what). Never throws.
		static void Audit(int userId, String^ action, String^ table, String^ recordId, String^ details) {
			try {
				MySqlCommand^ cmd = gcnew MySqlCommand(
					"INSERT INTO audit_log (user_id, action, table_name, record_id, details) "
					"VALUES (@user, @action, @table, @record, @details)");
				cmd->Parameters->AddWithValue("@user", userId);
				cmd->Parameters->AddWithValue("@action", action);
				cmd->Parameters->AddWithValue("@table", table);
				cmd->Parameters->AddWithValue("@record", recordId);
				cmd->Parameters->AddWithValue("@details", details);
				Execute(cmd);
			}
			catch (Exception^) {
				// auditing must never stop the user's actual work
			}
		}

		/// Turns MySQL error numbers into messages a user understands.
		static String^ FriendlyError(Exception^ ex) {
			MySqlException^ mex = dynamic_cast<MySqlException^>(ex);
			if (mex == nullptr && ex->InnerException != nullptr)
				mex = dynamic_cast<MySqlException^>(ex->InnerException);
			if (mex != nullptr) {
				switch (mex->Number) {
				case 1451: // row is still referenced by a foreign key
					return "This record cannot be deleted because other records still use it "
						"(for example, students are enrolled in this course).\n\n"
						"Remove those records first, or mark this one as inactive instead.";
				case 1452:
					return "One of the selected related records does not exist.";
				case 1062:
					return "A record with that value already exists. Codes, numbers, e-mails and usernames must be unique.";
				case 3819:
					return "A value is out of range (for example a score outside 0-100).";
				case 1042:
				case 0:
					return "Cannot connect to the MySQL server. Make sure MySQL is running (Ampps / XAMPP) "
						"and that config\\db.ini has the right password.\n\nDetails: " + mex->Message;
				case 1045:
					return "MySQL rejected the username or password in config\\db.ini.";
				case 1049:
					return "The 'uarms' database does not exist yet. Run database\\schema.sql and database\\seed.sql first.";
				}
			}
			if (dynamic_cast<FileNotFoundException^>(ex) != nullptr)
				return ex->Message;
			return ex->Message;
		}

	private:
		static String^ connectionString;

		/// Finds config\db.ini by looking in the current folder and every folder above it,
		/// then next to the .exe and every folder above that.
		static String^ FindConfigFile() {
			array<String^>^ starts = { Directory::GetCurrentDirectory(), AppDomain::CurrentDomain->BaseDirectory };
			for each (String ^ start in starts) {
				DirectoryInfo^ dir = gcnew DirectoryInfo(start);
				while (dir != nullptr) {
					String^ candidate = Path::Combine(dir->FullName, "config\\db.ini");
					if (File::Exists(candidate))
						return candidate;
					dir = dir->Parent;
				}
			}
			throw gcnew FileNotFoundException(
				"config\\db.ini was not found.\n\nCopy config\\db.example.ini to config\\db.ini "
				"and put in your MySQL username and password.");
		}

		static String^ LoadConnectionString() {
			String^ host = "localhost";
			String^ port = "3306";
			String^ user = "root";
			String^ password = "";
			String^ database = "uarms";

			for each (String ^ rawLine in File::ReadAllLines(FindConfigFile())) {
				String^ line = rawLine->Trim();
				if (line->Length == 0 || line->StartsWith("#") || line->StartsWith(";"))
					continue;
				int eq = line->IndexOf('=');
				if (eq < 0)
					continue;
				String^ key = line->Substring(0, eq)->Trim()->ToLower();
				String^ value = line->Substring(eq + 1)->Trim();
				if (key == "host") host = value;
				else if (key == "port") port = value;
				else if (key == "user") user = value;
				else if (key == "password") password = value;
				else if (key == "database") database = value;
			}

			MySqlConnectionStringBuilder^ b = gcnew MySqlConnectionStringBuilder();
			b->Server = host;
			b->Port = UInt32::Parse(port);
			b->UserID = user;
			b->Password = password;
			b->Database = database;
			b->SslMode = MySqlSslMode::None; // local development server
			return b->ConnectionString;
		}
	};
}
