#pragma once
/*
 * CourseRules.h
 * The rules for course approvals, registration and grading, in one place so
 * every form enforces them the same way.
 *
 *   Approval:     a lecturer (or the Registry admin) assigns a student to a course
 *                 for a semester -> Pending. The head of the course's department
 *                 (or the admin) approves or rejects it.
 *   Registration: a student registers for Approved courses only, while the
 *                 semester's registration is open. The admin can register any
 *                 student (also late, and can approve on the spot) but can never
 *                 register themself. Lecturers cannot register anyone.
 *   Grading:      a lecturer grades the courses they teach; the admin can grade any.
 *
 * Every method throws InvalidOperationException with a message for the user when
 * a rule is broken, and writes an audit_log row when it changes something.
 */
#include "User.h"
#include "Db.h"

namespace UARMS {

	using namespace System;
	using namespace System::Data;
	using namespace MySql::Data::MySqlClient;

	public ref class CourseRules abstract sealed
	{
	public:
		// ---- Who may decide --------------------------------------------------------------

		/// True if the user is head of the given department.
		static bool IsHeadOf(User^ user, int departmentId) {
			if (!user->IsFaculty) return false;
			return Count("SELECT COUNT(*) FROM departments WHERE department_id = @d AND head_faculty_id = @me",
				"@d", departmentId, "@me", user->PersonId) > 0;
		}

		/// Codes of the departments the user heads, e.g. "CS" ("" if none).
		static String^ HeadedDepartments(User^ user) {
			if (!user->IsFaculty) return "";
			DataTable^ dt = Query("SELECT code FROM departments WHERE head_faculty_id = @me ORDER BY code",
				"@me", user->PersonId);
			String^ codes = "";
			for each (DataRow ^ r in dt->Rows)
				codes += (codes->Length > 0 ? (String^)", " : (String^)"") + r["code"]->ToString();
			return codes;
		}

		/// Admin, or head of the course's department.
		static bool CanDecide(User^ user, int departmentId) {
			return user->IsAdmin || IsHeadOf(user, departmentId);
		}

		// ---- Approvals -----------------------------------------------------------------

		/// Lecturer or admin assigns a student to the course of an offering.
		/// approveNow (admin only) approves it straight away.
		static void Assign(User^ actor, int studentId, int offeringId, String^ note, bool approveNow) {
			if (!actor->IsFaculty && !actor->IsAdmin)
				Fail("Only lecturers and the Registry can assign courses to students.");
			if (approveNow && !actor->IsAdmin)
				Fail("Only the Registry can approve while assigning.");

			DataRow^ o = One("SELECT o.course_id, o.semester_id, c.code, c.is_active, d.code AS dept, "
				"d.head_faculty_id FROM course_offerings o JOIN courses c ON c.course_id = o.course_id "
				"JOIN departments d ON d.department_id = c.department_id WHERE o.offering_id = @id",
				"Pick a course.", "@id", offeringId);
			String^ code = o["code"]->ToString();
			int courseId = Convert::ToInt32(o["course_id"]);
			int semesterId = Convert::ToInt32(o["semester_id"]);

			CheckActiveStudent(studentId);
			if (Convert::ToInt32(o["is_active"]) == 0)
				Fail(code + " has been retired and cannot be assigned.");
			if (!approveNow && o["head_faculty_id"] == DBNull::Value)
				Fail("The " + o["dept"]->ToString() + " department has no head to approve this yet. "
					"Ask the Registry to appoint one (System Setup > Departments).");
			if (HasPassed(studentId, courseId))
				Fail("This student has already passed " + code + ".");

			String^ status = approveNow ? (String^)"Approved" : (String^)"Pending";
			DataTable^ existing = Query("SELECT approval_id, status FROM course_approvals "
				"WHERE student_id = @s AND course_id = @c AND semester_id = @sem",
				"@s", studentId, "@c", courseId, "@sem", semesterId);
			if (existing->Rows->Count > 0) {
				String^ current = existing->Rows[0]["status"]->ToString();
				if (current != "Rejected" && !(approveNow && current == "Pending"))
					Fail(code + " is already " + current + " for this student in that semester.");
				Exec("UPDATE course_approvals SET status = @st, assigned_by = @me, assigned_at = NOW(), "
					"reviewed_by = IF(@st = 'Approved', @me, NULL), reviewed_at = IF(@st = 'Approved', NOW(), NULL), "
					"remarks = @note WHERE approval_id = @id",
					"@st", status, "@me", actor->PersonId, "@note", EmptyToNull(note),
					"@id", existing->Rows[0]["approval_id"]);
			}
			else {
				Exec("INSERT INTO course_approvals (student_id, course_id, semester_id, assigned_by, status, "
					"reviewed_by, reviewed_at, remarks) VALUES (@s, @c, @sem, @me, @st, "
					"IF(@st = 'Approved', @me, NULL), IF(@st = 'Approved', NOW(), NULL), @note)",
					"@s", studentId, "@c", courseId, "@sem", semesterId, "@me", actor->PersonId,
					"@st", status, "@note", EmptyToNull(note));
			}
			Db::Audit(actor->UserId, approveNow ? (String^)"APPROVE" : (String^)"ASSIGN", "course_approvals", studentId.ToString(),
				"student=" + studentId.ToString() + " course=" + code);
		}

		/// Head of department (pending requests) or admin (any request) approves / rejects.
		static void Decide(User^ actor, int approvalId, bool approve, String^ remarks) {
			DataRow^ a = One("SELECT a.status, c.department_id, c.code, d.code AS dept FROM course_approvals a "
				"JOIN courses c ON c.course_id = a.course_id JOIN departments d ON d.department_id = c.department_id "
				"WHERE a.approval_id = @id", "Select a request first.", "@id", approvalId);
			if (!CanDecide(actor, Convert::ToInt32(a["department_id"])))
				Fail("Only the head of the " + a["dept"]->ToString() + " department or the Registry can decide on "
					+ a["code"]->ToString() + ".");
			String^ status = a["status"]->ToString();
			String^ wanted = approve ? (String^)"Approved" : (String^)"Rejected";
			if (status == wanted)
				Fail("This request is already " + status + ".");
			if (status != "Pending" && !actor->IsAdmin)
				Fail("This request was already " + status + ". Only the Registry can change a decision.");
			Exec("UPDATE course_approvals SET status = @st, reviewed_by = @me, reviewed_at = NOW(), "
				"remarks = COALESCE(@r, remarks) WHERE approval_id = @id",
				"@st", wanted, "@me", actor->PersonId, "@r", EmptyToNull(remarks), "@id", approvalId);
			Db::Audit(actor->UserId, approve ? (String^)"APPROVE" : (String^)"REJECT", "course_approvals", approvalId.ToString(),
				a["code"]->ToString());
		}

		/// The lecturer who assigned a Pending request withdraws it; the admin can delete any request.
		static void Withdraw(User^ actor, int approvalId) {
			DataRow^ a = One("SELECT status, assigned_by FROM course_approvals WHERE approval_id = @id",
				"Select a request first.", "@id", approvalId);
			bool mine = a["assigned_by"] != DBNull::Value && Convert::ToInt32(a["assigned_by"]) == actor->PersonId;
			if (!actor->IsAdmin && !(actor->IsFaculty && mine))
				Fail("You can only withdraw requests you made.");
			if (!actor->IsAdmin && a["status"]->ToString() != "Pending")
				Fail("Only Pending requests can be withdrawn.");
			Exec("DELETE FROM course_approvals WHERE approval_id = @id", "@id", approvalId);
			Db::Audit(actor->UserId, "DELETE", "course_approvals", approvalId.ToString(), "withdrawn");
		}

		// ---- Registration ----------------------------------------------------------------

		/// Registers a student in an offering. allowClosed lets the admin register late.
		/// @return the enrollment id.
		static int Register(User^ actor, int studentId, int offeringId, bool allowClosed) {
			if (actor->IsFaculty)
				Fail("Lecturers cannot register students. Assign the course for approval instead.");
			if (actor->IsStudent && actor->PersonId != studentId)
				Fail("You can only register yourself.");
			if (actor->IsAdmin && actor->PersonId == studentId)
				Fail("Administrators cannot register themselves for courses.");

			CheckActiveStudent(studentId);
			DataRow^ o = One("SELECT o.course_id, o.semester_id, o.capacity, c.code, c.is_active, s.registration_open, "
				"(SELECT COUNT(*) FROM enrollments e WHERE e.offering_id = o.offering_id AND e.status <> 'Dropped') AS taken "
				"FROM course_offerings o JOIN courses c ON c.course_id = o.course_id "
				"JOIN semesters s ON s.semester_id = o.semester_id WHERE o.offering_id = @id",
				"Select a course first.", "@id", offeringId);
			String^ code = o["code"]->ToString();
			int courseId = Convert::ToInt32(o["course_id"]);
			int semesterId = Convert::ToInt32(o["semester_id"]);

			if (Convert::ToInt32(o["registration_open"]) == 0 && !(actor->IsAdmin && allowClosed))
				Fail("Registration for this semester is closed.");
			if (Convert::ToInt32(o["is_active"]) == 0)
				Fail(code + " has been retired and cannot be taken.");
			if (Count("SELECT COUNT(*) FROM enrollments e JOIN course_offerings o2 ON o2.offering_id = e.offering_id "
				"WHERE e.student_id = @s AND o2.course_id = @c AND o2.semester_id = @sem AND e.status <> 'Dropped'",
				"@s", studentId, "@c", courseId, "@sem", semesterId) > 0)
				Fail("Already registered for " + code + " this semester.");
			if (HasPassed(studentId, courseId))
				Fail("Already passed " + code + ".");

			Object^ approval = Db::Scalar(Cmd("SELECT status FROM course_approvals "
				"WHERE student_id = @s AND course_id = @c AND semester_id = @sem",
				"@s", studentId, "@c", courseId, "@sem", semesterId));
			if (approval == nullptr)
				Fail(code + " has not been assigned for this semester. A lecturer must assign it and the head of "
					"department must approve it first.");
			if (approval->ToString() != "Approved")
				Fail(code + " is " + approval->ToString() + ". Only courses approved by the head of department "
					"can be registered.");
			if (Convert::ToInt32(o["taken"]) >= Convert::ToInt32(o["capacity"]))
				Fail(code + " is full.");

			Object^ old = Db::Scalar(Cmd("SELECT enrollment_id FROM enrollments WHERE student_id = @s AND offering_id = @o",
				"@s", studentId, "@o", offeringId));
			int enrollmentId;
			if (old != nullptr) {  // re-activate a dropped registration (one row per student + offering)
				enrollmentId = Convert::ToInt32(old);
				Exec("UPDATE enrollments SET status = 'Registered' WHERE enrollment_id = @e", "@e", enrollmentId);
			}
			else {
				Exec("INSERT INTO enrollments (student_id, offering_id) VALUES (@s, @o)", "@s", studentId, "@o", offeringId);
				enrollmentId = Convert::ToInt32(Db::Scalar(Cmd(
					"SELECT enrollment_id FROM enrollments WHERE student_id = @s AND offering_id = @o",
					"@s", studentId, "@o", offeringId)));
			}
			Db::Audit(actor->UserId, "REGISTER", "enrollments", enrollmentId.ToString(),
				"student=" + studentId.ToString() + " course=" + code);
			return enrollmentId;
		}

		/// Drops a registration. Students only while registration is open; nobody after grading.
		static void Drop(User^ actor, int enrollmentId) {
			DataRow^ e = One("SELECT e.student_id, e.status, c.code, s.registration_open, "
				"(SELECT COUNT(*) FROM grades g WHERE g.enrollment_id = e.enrollment_id) AS graded "
				"FROM enrollments e JOIN course_offerings o ON o.offering_id = e.offering_id "
				"JOIN courses c ON c.course_id = o.course_id JOIN semesters s ON s.semester_id = o.semester_id "
				"WHERE e.enrollment_id = @e", "Select a registered course first.", "@e", enrollmentId);
			int studentId = Convert::ToInt32(e["student_id"]);
			if (actor->IsFaculty || (actor->IsStudent && actor->PersonId != studentId))
				Fail("You can only drop your own courses.");
			if (e["status"]->ToString() != "Registered")
				Fail("Only current registrations can be dropped (this one is " + e["status"]->ToString() + ").");
			if (Convert::ToInt32(e["graded"]) > 0)
				Fail(e["code"]->ToString() + " has already been graded.");
			if (actor->IsStudent && Convert::ToInt32(e["registration_open"]) == 0)
				Fail("The add/drop period is closed. Contact the Registry.");
			Exec("UPDATE enrollments SET status = 'Dropped' WHERE enrollment_id = @e", "@e", enrollmentId);
			Db::Audit(actor->UserId, "DROP", "enrollments", enrollmentId.ToString(), e["code"]->ToString());
		}

		// ---- Grading -------------------------------------------------------------------

		/// Saves a score (0-100); the letter is filled in by the database trigger.
		static void SaveGrade(User^ actor, int enrollmentId, Decimal score) {
			if (!actor->IsFaculty && !actor->IsAdmin)
				Fail("Only lecturers and the Registry can enter grades.");
			if (score < 0 || score > 100)
				Fail("Scores must be between 0 and 100.");
			DataRow^ e = One("SELECT o.faculty_id, e.status, c.code FROM enrollments e "
				"JOIN course_offerings o ON o.offering_id = e.offering_id JOIN courses c ON c.course_id = o.course_id "
				"WHERE e.enrollment_id = @e", "No such registration.", "@e", enrollmentId);
			if (actor->IsFaculty && (e["faculty_id"] == DBNull::Value || Convert::ToInt32(e["faculty_id"]) != actor->PersonId))
				Fail("You can only grade courses you teach.");
			if (e["status"]->ToString() == "Dropped")
				Fail("This student dropped " + e["code"]->ToString() + ".");

			// grades.graded_by refers to a lecturer, so a grade entered by the Registry stores NULL there
			// (the audit log records which admin did it).
			Object^ gradedBy = actor->IsFaculty ? (Object^)actor->PersonId : (Object^)DBNull::Value;
			if (Count("SELECT COUNT(*) FROM grades WHERE enrollment_id = @e", "@e", enrollmentId) > 0)
				Exec("UPDATE grades SET score = @sc, graded_by = @by WHERE enrollment_id = @e",
					"@sc", score, "@by", gradedBy, "@e", enrollmentId);
			else
				Exec("INSERT INTO grades (enrollment_id, score, letter, graded_by) VALUES (@e, @sc, 'F', @by)",
					"@e", enrollmentId, "@sc", score, "@by", gradedBy);
			Exec("UPDATE enrollments SET status = 'Completed' WHERE enrollment_id = @e", "@e", enrollmentId);
			Db::Audit(actor->UserId, "GRADE", "grades", enrollmentId.ToString(), e["code"]->ToString() + ": " + score.ToString());
		}

	private:
		static void Fail(String^ message) { throw gcnew InvalidOperationException(message); }

		static Object^ EmptyToNull(String^ s) {
			return String::IsNullOrWhiteSpace(s) ? (Object^)DBNull::Value : (Object^)s->Trim();
		}

		/// Builds a command from SQL and name/value pairs: Cmd(sql, "@a", 1, "@b", "x").
		static MySqlCommand^ Cmd(String^ sql, ... array<Object^>^ args) {
			MySqlCommand^ cmd = gcnew MySqlCommand(sql);
			for (int i = 0; i + 1 < args->Length; i += 2)
				cmd->Parameters->AddWithValue(args[i]->ToString(), args[i + 1]);
			return cmd;
		}

		static DataTable^ Query(String^ sql, ... array<Object^>^ args) { return Db::Fill(Cmd(sql, args)); }
		static int Exec(String^ sql, ... array<Object^>^ args) { return Db::Execute(Cmd(sql, args)); }
		static int Count(String^ sql, ... array<Object^>^ args) {
			Object^ v = Db::Scalar(Cmd(sql, args));
			return v == nullptr ? 0 : Convert::ToInt32(v);
		}

		/// Exactly one row, or fail with notFound.
		static DataRow^ One(String^ sql, String^ notFound, ... array<Object^>^ args) {
			DataTable^ dt = Db::Fill(Cmd(sql, args));
			if (dt->Rows->Count == 0) Fail(notFound);
			return dt->Rows[0];
		}

		static void CheckActiveStudent(int studentId) {
			Object^ status = Db::Scalar(Cmd("SELECT status FROM students WHERE person_id = @s", "@s", studentId));
			if (status == nullptr) Fail("Pick a student.");
			if (status->ToString() != "Active")
				Fail("Only Active students can take courses (this student is " + status->ToString() + ").");
		}

		static bool HasPassed(int studentId, int courseId) {
			return Count("SELECT COUNT(*) FROM enrollments e JOIN course_offerings o ON o.offering_id = e.offering_id "
				"JOIN grades g ON g.enrollment_id = e.enrollment_id JOIN grade_scale gs ON gs.letter = g.letter "
				"WHERE e.student_id = @s AND o.course_id = @c AND gs.grade_point > 0", "@s", studentId, "@c", courseId) > 0;
		}
	};
}
