#pragma once
/*
 * Student.h
 * A student, using the fields of the Admission Application form.
 * Matches the `students` table (plus the inherited `persons` columns).
 */
#include "Person.h"

namespace UARMS {

	using namespace System;

	public ref class Student : public Person
	{
	public:
		property String^ StudentNumber;    // e.g. 2026-0001
		property int ProgrammeId;
		property int AdmissionYear;
		property int ExpectedGraduationYear;
		property String^ PreviousSchool;
		property String^ GuardianName;
		property String^ GuardianPhone;
		property String^ Status;           // Active / Suspended / Withdrawn / Graduated

		Student() {
			Status = "Active";
			AdmissionYear = DateTime::Today.Year;
			ExpectedGraduationYear = AdmissionYear + 4;
		}

		property String^ PersonType { virtual String^ get() override { return "Student"; } }

		virtual String^ Describe() override {
			return Person::Describe() + " - " + StudentNumber + ", admitted " + AdmissionYear + ", " + Status;
		}

		virtual String^ Validate() override {
			String^ error = Person::Validate();   // reuse the base-class checks first
			if (error != nullptr) return error;
			if (String::IsNullOrWhiteSpace(StudentNumber)) return "Student number is required.";
			if (ProgrammeId <= 0) return "Select a programme.";
			if (ExpectedGraduationYear < AdmissionYear) return "Graduation year cannot be before admission year.";
			return nullptr;
		}
	};
}
