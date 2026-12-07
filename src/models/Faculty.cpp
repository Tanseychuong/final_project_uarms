#include "models/Faculty.h"
#include "data/Repositories.h"
#include "services/AuthService.h"

using namespace System;
using namespace System::Text;
using namespace System::Collections::Generic;

namespace UARMS
{
// =============================================================================
// Faculty
// =============================================================================
Faculty::Faculty()
{
    Qualifications = gcnew List<Qualification^>();
    Rank = AcademicRank::Lecturer;
    Employment = EmploymentType::FullTime;
    IsActive = true;
}

bool Faculty::validate()
{
    if (!Person::validate())
        return false;
    if (String::IsNullOrWhiteSpace(StaffId))
        return fail("Staff ID is required (e.g. FAC-007).");
    if (HomeDepartment == nullptr || HomeDepartment->DepartmentId == 0)
        return fail("Choose the lecturer's department.");
    if (DateEmployed.HasValue && DateEmployed.Value > DateTime::Today)
        return fail("Date employed cannot be in the future.");
    for each (Qualification^ q in Qualifications)
        if (String::IsNullOrWhiteSpace(q->Degree) || String::IsNullOrWhiteSpace(q->Institution))
            return fail("Every qualification needs a degree and an institution.");
    return true;
}

void Faculty::displayProfile(StringBuilder^ out)
{
    Person::displayProfile(out);
    out->AppendLine();
    line(out, "Staff ID", StaffId);
    line(out, "Department", HomeDepartment == nullptr ? "" : HomeDepartment->ToString());
    line(out, "Academic rank", EnumText::toText(Rank));
    line(out, "Employment", EnumText::toText(Employment));
    line(out, "Date employed", DateEmployed.HasValue ? DateEmployed.Value.ToString("dd MMM yyyy") : "");
    line(out, "Office", Office);
    line(out, "Specialization", Specialization);
    line(out, "Highest qualification", HighestQualification);
    for (int i = 0; i < Qualifications->Count; ++i)
        line(out, i == 0 ? "Qualifications" : "", Qualifications[i]->toString());
}

List<CourseOffering^>^ Faculty::getOfferingsTaught(Semester^ semester)
{
    return (gcnew CourseOfferingRepository())->getByLecturer(PersonId, semester == nullptr ? 0 : semester->SemesterId);
}

void Faculty::enterGrade(Enrollment^ enrollment, double score)
{
    Grade::record(enrollment, score);
}

Enrollment^ Faculty::assignCourse(Student^ student, CourseOffering^ offering)
{
    return Enrollment::request(student, offering, AuthService::getInstance()->currentUser());
}

void Faculty::withdrawRequest(Enrollment^ enrollment)
{
    enrollment->withdraw();
}

bool Faculty::isHeadOfDepartment()
{
    return (gcnew FacultyRepository())->getHeadedDepartment(PersonId) != nullptr;
}

// =============================================================================
// HeadOfDepartment
// =============================================================================
void HeadOfDepartment::displayProfile(StringBuilder^ out)
{
    Faculty::displayProfile(out);
    line(out, "Head of department", HeadedDepartment == nullptr ? "" : HeadedDepartment->ToString());
}

List<Enrollment^>^ HeadOfDepartment::getPendingRequests()
{
    if (HeadedDepartment == nullptr)
        return gcnew List<Enrollment^>();
    return (gcnew EnrollmentRepository())->getPendingForDepartment(HeadedDepartment->DepartmentId);
}

void HeadOfDepartment::approveRequest(Enrollment^ enrollment)
{
    enrollment->approve(AuthService::getInstance()->currentUser());
}

void HeadOfDepartment::rejectRequest(Enrollment^ enrollment, String^ reason)
{
    enrollment->reject(AuthService::getInstance()->currentUser(), reason);
}
} // namespace UARMS
