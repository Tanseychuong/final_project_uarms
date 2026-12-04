#pragma once
/*
 * User.h
 * The person who is logged in. frmLogin fills it in; frmMain uses Role to decide
 * which menus to show, and student/faculty forms use PersonId so people only see
 * their own records.
 */

namespace UARMS {

	using namespace System;

	public enum class UserRole { Student = 1, Faculty = 2, Admin = 3 };

	public ref class User
	{
	public:
		int UserId;        // user_accounts.user_id (0 = not logged in)
		int PersonId;      // persons.person_id - the student / faculty / admin record
		String^ Username;
		String^ FullName;
		UserRole Role;

		User() {
			UserId = 0;
			PersonId = 0;
			Role = UserRole::Student;
		}

		property bool IsAuthenticated { bool get() { return UserId != 0; } }
		property bool IsAdmin { bool get() { return Role == UserRole::Admin; } }
		property bool IsFaculty { bool get() { return Role == UserRole::Faculty; } }
		property bool IsStudent { bool get() { return Role == UserRole::Student; } }

		/// Converts the ENUM text stored in user_accounts.role.
		static UserRole ParseRole(String^ text) {
			if (text == "Admin") return UserRole::Admin;
			if (text == "Faculty") return UserRole::Faculty;
			return UserRole::Student;
		}
	};
}
