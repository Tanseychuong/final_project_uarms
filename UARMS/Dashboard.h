#pragma once
/*
 * Dashboard.h
 * The home screen inside the main window, different for each type of user:
 *
 *   Student: programme, CGPA, credits, this semester's registered / approved /
 *            pending courses and outstanding fees; list of this semester's courses.
 *   Faculty: classes this semester, students taught, grades still to enter, own
 *            requests waiting, and (heads of department) requests to decide; class list.
 *   Admin:   students, lecturers, courses, offerings, registrations, pending
 *            approvals and outstanding fees; list of requests waiting for a decision.
 *
 * Each figure is a "tile" (a caption + a SQL query). The layout is built once;
 * Refresh() re-runs the queries, so the main window calls it whenever it becomes
 * active again (e.g. after a form is closed) and the numbers stay current.
 * Quick-action buttons just click the matching menu item, so the same rules apply.
 */
#include "User.h"
#include "Db.h"
#include "CourseRules.h"

namespace UARMS {

	using namespace System;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::Windows::Forms;
	using namespace System::Collections::Generic;
	using namespace MySql::Data::MySqlClient;

	public ref class Dashboard sealed
	{
	public:
		/// Builds the dashboard for user inside host (a Panel docked in the main window).
		Dashboard(Panel^ host, User^ user) : host_(host), user_(user)
		{
			tiles_ = gcnew List<Tile^>();
			isHead_ = CourseRules::HeadedDepartments(user)->Length > 0;
			BuildLayout();
		}

		/// Adds a quick-action button that clicks a menu item.
		void AddAction(String^ text, ToolStripItem^ menuItem)
		{
			Button^ b = gcnew Button();
			b->Text = text;
			b->Tag = menuItem;
			b->AutoSize = true;
			b->MinimumSize = System::Drawing::Size(190, 40);
			b->Padding = System::Windows::Forms::Padding(8, 0, 8, 0);
			b->BackColor = Color::White;
			b->FlatStyle = FlatStyle::Flat;
			b->FlatAppearance->BorderColor = Color::Maroon;
			b->ForeColor = Color::Maroon;
			b->Cursor = Cursors::Hand;
			b->Margin = System::Windows::Forms::Padding(0, 0, 12, 0);
			b->Click += gcnew EventHandler(this, &Dashboard::OnAction);
			actions_->Controls->Add(b);
		}

		/// Re-reads every figure and the list from the database.
		void Refresh()
		{
			try {
				LoadSemester();
				for each (Tile ^ t in tiles_) {
					Object^ v = Db::Scalar(Command(t->Sql));
					t->Value->Text = Format(v, t->Kind);
				}
				LoadList();
				lblError_->Visible = false;
			}
			catch (Exception^ ex) {
				lblError_->Text = "Could not load the dashboard: " + Db::FriendlyError(ex);
				lblError_->Visible = true;
			}
		}

	private:
		ref class Tile {
		public:
			String^ Sql;
			String^ Kind;   // count, money, gpa, text
			Label^ Value;
		};

		Panel^ host_;
		User^ user_;
		bool isHead_;
		List<Tile^>^ tiles_;
		Object^ semesterId_;
		Label^ lblSemester_;
		Label^ lblError_;
		FlowLayoutPanel^ tilePanel_;
		FlowLayoutPanel^ actions_;
		Label^ lblList_;
		DataGridView^ grid_;

		// ---- Layout ----------------------------------------------------------------------
		void BuildLayout()
		{
			host_->SuspendLayout();
			host_->BackColor = Color::WhiteSmoke;
			host_->AutoScroll = true;
			host_->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
			int width = Math::Max(host_->ClientSize.Width - 60, 700);
			AnchorStyles stretch = AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right;

			Label^ welcome = gcnew Label();
			welcome->AutoSize = true;
			welcome->Font = gcnew System::Drawing::Font(L"Segoe UI", 20, FontStyle::Bold);
			welcome->ForeColor = Color::Maroon;
			welcome->Location = Point(28, 18);
			welcome->Text = "Welcome, " + user_->FullName;
			host_->Controls->Add(welcome);

			lblSemester_ = gcnew Label();
			lblSemester_->AutoSize = true;
			lblSemester_->ForeColor = Color::DimGray;
			lblSemester_->Location = Point(32, 66);
			host_->Controls->Add(lblSemester_);

			lblError_ = gcnew Label();
			lblError_->AutoSize = true;
			lblError_->ForeColor = Color::Firebrick;
			lblError_->Location = Point(32, 92);
			lblError_->Visible = false;
			host_->Controls->Add(lblError_);

			tilePanel_ = gcnew FlowLayoutPanel();
			tilePanel_->Location = Point(30, 120);
			tilePanel_->Size = System::Drawing::Size(width, 240);
			tilePanel_->Anchor = stretch;
			tilePanel_->WrapContents = true;
			host_->Controls->Add(tilePanel_);

			Label^ quick = SectionLabel("Quick actions", 370);
			host_->Controls->Add(quick);
			actions_ = gcnew FlowLayoutPanel();
			actions_->Location = Point(30, 400);
			actions_->Size = System::Drawing::Size(width, 48);
			actions_->Anchor = stretch;
			actions_->WrapContents = false;
			host_->Controls->Add(actions_);

			lblList_ = SectionLabel("", 466);
			host_->Controls->Add(lblList_);
			grid_ = gcnew DataGridView();
			grid_->Location = Point(30, 496);
			grid_->Size = System::Drawing::Size(width, 220);
			grid_->Anchor = stretch | AnchorStyles::Bottom;
			grid_->MinimumSize = System::Drawing::Size(400, 120);
			grid_->ReadOnly = true;
			grid_->AllowUserToAddRows = false;
			grid_->AllowUserToDeleteRows = false;
			grid_->RowHeadersVisible = false;
			grid_->BackgroundColor = Color::White;
			grid_->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
			grid_->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
			grid_->ColumnHeadersHeightSizeMode = DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			host_->Controls->Add(grid_);

			if (user_->IsAdmin) AdminTiles();
			else if (user_->IsFaculty) FacultyTiles();
			else StudentTiles();
			host_->ResumeLayout(true);
		}

		Label^ SectionLabel(String^ text, int top)
		{
			Label^ l = gcnew Label();
			l->AutoSize = true;
			l->Font = gcnew System::Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
			l->Location = Point(28, top);
			l->Text = text;
			return l;
		}

		void AddTile(String^ caption, String^ sql, String^ kind, Color accent)
		{
			Panel^ card = gcnew Panel();
			card->Size = System::Drawing::Size(215, 105);
			card->BackColor = Color::White;
			card->Margin = System::Windows::Forms::Padding(0, 0, 14, 14);

			Panel^ bar = gcnew Panel();   // coloured strip on the left of the card
			bar->Dock = DockStyle::Left;
			bar->Width = 6;
			bar->BackColor = accent;
			card->Controls->Add(bar);

			Label^ value = gcnew Label();
			value->AutoSize = false;
			value->Location = Point(18, 12);
			value->Size = System::Drawing::Size(190, 45);
			value->Font = gcnew System::Drawing::Font(L"Segoe UI", 20, FontStyle::Bold);
			value->ForeColor = accent;
			value->Text = "...";
			card->Controls->Add(value);

			Label^ cap = gcnew Label();
			cap->AutoSize = false;
			cap->Location = Point(20, 60);
			cap->Size = System::Drawing::Size(190, 40);
			cap->ForeColor = Color::DimGray;
			cap->Text = caption;
			card->Controls->Add(cap);

			tilePanel_->Controls->Add(card);
			Tile^ t = gcnew Tile();
			t->Sql = sql;
			t->Kind = kind;
			t->Value = value;
			tiles_->Add(t);
		}

		// ---- Tiles per role (@me = logged-in person, @sem = current semester) ------------
		void AdminTiles()
		{
			AddTile("Active students", "SELECT COUNT(*) FROM students WHERE status = 'Active'", "count", Color::Maroon);
			AddTile("Lecturers", "SELECT COUNT(*) FROM faculty", "count", Color::SteelBlue);
			AddTile("Active courses", "SELECT COUNT(*) FROM courses WHERE is_active = 1", "count", Color::SeaGreen);
			AddTile("Course offerings this semester",
				"SELECT COUNT(*) FROM course_offerings WHERE semester_id = @sem", "count", Color::SeaGreen);
			AddTile("Registrations this semester",
				"SELECT COUNT(*) FROM enrollments e JOIN course_offerings o ON o.offering_id = e.offering_id "
				"WHERE o.semester_id = @sem AND e.status <> 'Dropped'", "count", Color::SteelBlue);
			AddTile("Approvals waiting for a decision",
				"SELECT COUNT(*) FROM course_approvals WHERE status = 'Pending'", "count", Color::DarkOrange);
			AddTile("Outstanding fees (GHS)",
				"SELECT COALESCE(SUM(GREATEST(billed - paid, 0)), 0) FROM v_fee_balance", "money", Color::Firebrick);
		}

		void FacultyTiles()
		{
			AddTile("My classes this semester",
				"SELECT COUNT(*) FROM course_offerings WHERE faculty_id = @me AND semester_id = @sem", "count", Color::Maroon);
			AddTile("Students in my classes",
				"SELECT COUNT(*) FROM enrollments e JOIN course_offerings o ON o.offering_id = e.offering_id "
				"WHERE o.faculty_id = @me AND o.semester_id = @sem AND e.status <> 'Dropped'", "count", Color::SteelBlue);
			AddTile("Grades still to enter",
				"SELECT COUNT(*) FROM enrollments e JOIN course_offerings o ON o.offering_id = e.offering_id "
				"LEFT JOIN grades g ON g.enrollment_id = e.enrollment_id "
				"WHERE o.faculty_id = @me AND o.semester_id = @sem AND e.status = 'Registered' AND g.grade_id IS NULL",
				"count", Color::Firebrick);
			AddTile("My course requests still pending",
				"SELECT COUNT(*) FROM course_approvals WHERE assigned_by = @me AND status = 'Pending'", "count", Color::DarkOrange);
			if (isHead_)
				AddTile("Requests waiting for my approval",
					"SELECT COUNT(*) FROM course_approvals a JOIN courses c ON c.course_id = a.course_id "
					"JOIN departments d ON d.department_id = c.department_id "
					"WHERE d.head_faculty_id = @me AND a.status = 'Pending'", "count", Color::DarkOrange);
		}

		void StudentTiles()
		{
			AddTile("Programme",
				"SELECT pr.code FROM students s JOIN programmes pr ON pr.programme_id = s.programme_id "
				"WHERE s.person_id = @me", "text", Color::Maroon);
			AddTile("CGPA", "SELECT cgpa FROM v_student_cgpa WHERE student_id = @me", "gpa", Color::SeaGreen);
			AddTile("Credits completed",
				"SELECT credits_attempted FROM v_student_cgpa WHERE student_id = @me", "gpa", Color::SeaGreen);
			AddTile("Courses registered this semester",
				"SELECT COUNT(*) FROM enrollments e JOIN course_offerings o ON o.offering_id = e.offering_id "
				"WHERE e.student_id = @me AND o.semester_id = @sem AND e.status <> 'Dropped'", "count", Color::SteelBlue);
			AddTile("Approved, not registered yet",
				"SELECT COUNT(*) FROM course_approvals a WHERE a.student_id = @me AND a.semester_id = @sem "
				"AND a.status = 'Approved' AND NOT EXISTS (SELECT 1 FROM enrollments e "
				"JOIN course_offerings o ON o.offering_id = e.offering_id WHERE e.student_id = a.student_id "
				"AND o.course_id = a.course_id AND o.semester_id = a.semester_id AND e.status <> 'Dropped')",
				"count", Color::DarkOrange);
			AddTile("Waiting for head-of-department approval",
				"SELECT COUNT(*) FROM course_approvals WHERE student_id = @me AND semester_id = @sem AND status = 'Pending'",
				"count", Color::DarkOrange);
			AddTile("Fees outstanding (GHS)",
				"SELECT COALESCE(SUM(GREATEST(billed - paid, 0)), 0) FROM v_fee_balance WHERE student_id = @me",
				"money", Color::Firebrick);
		}

		// ---- The list at the bottom --------------------------------------------------------
		void LoadList()
		{
			String^ sql;
			if (user_->IsAdmin) {
				lblList_->Text = "Course approvals waiting for a decision";
				sql = "SELECT st.student_number AS 'Student No.', CONCAT(ps.first_name, ' ', ps.last_name) AS 'Student', "
					"c.code AS 'Course', c.title AS 'Title', d.code AS 'Dept', CONCAT(s.academic_year, ' ', s.term) AS 'Semester', "
					"IFNULL(CONCAT(pa.first_name, ' ', pa.last_name), '') AS 'Assigned by' "
					"FROM course_approvals a JOIN students st ON st.person_id = a.student_id "
					"JOIN persons ps ON ps.person_id = a.student_id JOIN courses c ON c.course_id = a.course_id "
					"JOIN departments d ON d.department_id = c.department_id JOIN semesters s ON s.semester_id = a.semester_id "
					"LEFT JOIN persons pa ON pa.person_id = a.assigned_by "
					"WHERE a.status = 'Pending' ORDER BY a.assigned_at";
			}
			else if (user_->IsFaculty) {
				lblList_->Text = "My classes this semester";
				sql = "SELECT c.code AS 'Code', c.title AS 'Course', o.section AS 'Section', "
					"(SELECT COUNT(*) FROM enrollments e WHERE e.offering_id = o.offering_id AND e.status <> 'Dropped') AS 'Students', "
					"(SELECT COUNT(*) FROM enrollments e JOIN grades g ON g.enrollment_id = e.enrollment_id "
					" WHERE e.offering_id = o.offering_id) AS 'Graded', o.capacity AS 'Capacity' "
					"FROM course_offerings o JOIN courses c ON c.course_id = o.course_id "
					"WHERE o.faculty_id = @me AND o.semester_id = @sem ORDER BY c.code, o.section";
			}
			else {
				lblList_->Text = "My courses this semester";
				sql = "SELECT c.code AS 'Code', c.title AS 'Course', c.credits AS 'Credits', a.status AS 'Approval', "
					"IF(EXISTS (SELECT 1 FROM enrollments e JOIN course_offerings o ON o.offering_id = e.offering_id "
					"  WHERE e.student_id = a.student_id AND o.course_id = a.course_id AND o.semester_id = a.semester_id "
					"  AND e.status <> 'Dropped'), 'Registered', 'Not registered') AS 'Registration', "
					"IFNULL(a.remarks, '') AS 'Remarks' "
					"FROM course_approvals a JOIN courses c ON c.course_id = a.course_id "
					"WHERE a.student_id = @me AND a.semester_id = @sem "
					"ORDER BY FIELD(a.status, 'Approved', 'Pending', 'Rejected'), c.code";
			}
			DataTable^ dt = Db::Fill(Command(sql));
			grid_->DataSource = dt;
			lblList_->Text += String::Format(" ({0})", dt->Rows->Count);
			if (grid_->Columns->Contains("Title")) grid_->Columns["Title"]->FillWeight = 180;
			if (grid_->Columns->Contains("Course")) grid_->Columns["Course"]->FillWeight = 200;
		}

		/// The current semester: the one open for registration, else the one running today, else the latest.
		void LoadSemester()
		{
			DataTable^ dt = Db::Fill(
				"SELECT semester_id, CONCAT(academic_year, ' ', term) AS name, registration_open FROM semesters "
				"ORDER BY registration_open DESC, (CURDATE() BETWEEN start_date AND end_date) DESC, start_date DESC LIMIT 1");
			String^ role = L"Student";
			if (user_->IsAdmin) role = L"Administrator (Registry)";
			else if (isHead_) role = L"Lecturer, Head of " + CourseRules::HeadedDepartments(user_);
			else if (user_->IsFaculty) role = L"Lecturer";
			if (dt->Rows->Count == 0) {
				semesterId_ = (Object^)0;
				lblSemester_->Text = role + "   |   No semesters have been set up yet.";
				return;
			}
			DataRow^ r = dt->Rows[0];
			semesterId_ = r["semester_id"];
			String^ reg = Convert::ToInt32(r["registration_open"]) == 1 ? L"open" : L"closed";
			lblSemester_->Text = String::Format("{0}   |   Current semester: {1} (registration {2})   |   {3}",
				role, r["name"], reg, DateTime::Today.ToString("dddd, d MMMM yyyy"));
		}

		MySqlCommand^ Command(String^ sql)
		{
			MySqlCommand^ cmd = gcnew MySqlCommand(sql);
			cmd->Parameters->AddWithValue("@me", user_->PersonId);
			cmd->Parameters->AddWithValue("@sem", semesterId_);
			return cmd;
		}

		static String^ Format(Object^ v, String^ kind)
		{
			if (v == nullptr) return kind == "count" ? (String^)"0" : (String^)"-";
			if (kind == "money") return Convert::ToDecimal(v).ToString("N2");
			if (kind == "gpa") return Convert::ToDecimal(v).ToString("0.##");
			return v->ToString();
		}

		void OnAction(Object^ sender, EventArgs^)
		{
			ToolStripItem^ item = safe_cast<ToolStripItem^>(safe_cast<Button^>(sender)->Tag);
			item->PerformClick();   // opens the form (modal), with the same role checks as the menu
			Refresh();
		}
	};
}
