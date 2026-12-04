#pragma once
/*
 * Faculty.h
 * A lecturer, using the fields of the Academic Staff Application form.
 * Matches the `faculty` table (plus the inherited `persons` columns).
 */
#include "Person.h"

namespace UARMS {

	using namespace System;

	public ref class Faculty : public Person
	{
	public:
		property String^ StaffNumber;
		property int DepartmentId;
		property String^ AcademicRank;          // Lecturer, Senior Lecturer, ... Professor
		property String^ HighestQualification;  // e.g. PhD Computer Science
		property String^ Specialization;
		property DateTime HireDate;

		Faculty() {
			AcademicRank = "Lecturer";
			HireDate = DateTime::Today;
		}

		property String^ PersonType { virtual String^ get() override { return "Faculty"; } }

		virtual String^ Describe() override {
			return Person::Describe() + " - " + AcademicRank + ", " + Specialization;
		}

		virtual String^ Validate() override {
			String^ error = Person::Validate();
			if (error != nullptr) return error;
			if (String::IsNullOrWhiteSpace(StaffNumber)) return "Staff number is required.";
			if (DepartmentId <= 0) return "Select a department.";
			return nullptr;
		}
	};
}
