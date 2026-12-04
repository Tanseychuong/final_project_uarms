#pragma once
/*
 * Person.h
 * Abstract base class for everyone in the system (required by the brief).
 *
 *            Person  (abstract)
 *          /    |     \
 *    Student  Faculty  AdminStaff
 *
 * Holds the details common to the Admission Application form and the Academic
 * Staff Application form. Subclasses add their own fields and override the
 * virtual members (polymorphism). Matches the `persons` table; each subclass
 * matches `students`, `faculty` or `admin_staff`.
 */

namespace UARMS {

	using namespace System;

	public ref class Person abstract
	{
	public:
		property int PersonId;
		property String^ FirstName;
		property String^ MiddleName;
		property String^ LastName;
		property DateTime DateOfBirth;
		property String^ Gender;       // Male / Female / Other
		property String^ Nationality;
		property String^ Phone;
		property String^ Address;

		/// E-mail is checked when it is set (encapsulation: the object protects its own data).
		property String^ Email {
			String^ get() { return email; }
			void set(String^ value) {
				if (!String::IsNullOrEmpty(value) && !value->Contains("@"))
					throw gcnew ArgumentException("Invalid e-mail address: " + value);
				email = value;
			}
		}

		property String^ FullName {
			String^ get() {
				return String::IsNullOrWhiteSpace(MiddleName)
					? FirstName + " " + LastName
					: FirstName + " " + MiddleName + " " + LastName;
			}
		}

		/// "Student", "Faculty" or "Admin" - the value stored in persons.person_type.
		property String^ PersonType { virtual String^ get() abstract; }

		/// One-line summary; each subclass adds its own details.
		virtual String^ Describe() {
			return FullName + " (" + PersonType + ")";
		}

		/// Checks the object before saving. Returns an error message, or nullptr if valid.
		virtual String^ Validate() {
			if (String::IsNullOrWhiteSpace(FirstName)) return "First name is required.";
			if (String::IsNullOrWhiteSpace(LastName)) return "Last name is required.";
			if (String::IsNullOrWhiteSpace(Email)) return "E-mail is required.";
			if (DateOfBirth > DateTime::Today) return "Date of birth cannot be in the future.";
			return nullptr;
		}

		virtual String^ ToString() override { return Describe(); }

	protected:
		Person() {
			DateOfBirth = DateTime(2000, 1, 1);
		}

	private:
		String^ email;
	};
}
