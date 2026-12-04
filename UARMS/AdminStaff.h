#pragma once
/*
 * AdminStaff.h
 * Registry / administrative staff who manage records.
 * Matches the `admin_staff` table (plus the inherited `persons` columns).
 */
#include "Person.h"

namespace UARMS {

	using namespace System;

	public ref class AdminStaff : public Person
	{
	public:
		property String^ StaffNumber;
		property String^ Office;
		property String^ Position;
		property DateTime HireDate;

		AdminStaff() {
			Office = "Registry";
			HireDate = DateTime::Today;
		}

		property String^ PersonType { virtual String^ get() override { return "Admin"; } }

		virtual String^ Describe() override {
			return Person::Describe() + " - " + Position + ", " + Office;
		}

		virtual String^ Validate() override {
			String^ error = Person::Validate();
			if (error != nullptr) return error;
			if (String::IsNullOrWhiteSpace(StaffNumber)) return "Staff number is required.";
			return nullptr;
		}
	};
}
