#include "models/Academic.h"
#include "core/Exceptions.h"
#include "data/Repositories.h"

using namespace System;
using namespace System::Collections::Generic;

namespace UARMS
{
// ----------------------------------------------------------------------------- Department
void Department::setHead(Faculty^ faculty)
{
    if (faculty != nullptr && faculty->HomeDepartment != nullptr &&
        faculty->HomeDepartment->DepartmentId != DepartmentId)
        throw gcnew ValidationException(faculty->getFullName() + " is not a lecturer of the " + Code +
                                        " department, so they cannot head it.");
    Head = faculty;
}

List<Programme^>^ Department::getProgrammes()
{
    return (gcnew ProgrammeRepository())->getByDepartment(DepartmentId);
}

List<Faculty^>^ Department::getFaculty()
{
    return (gcnew FacultyRepository())->getByDepartment(DepartmentId);
}

bool Department::validate(String^% error)
{
    if (String::IsNullOrWhiteSpace(Code) || Code->Trim()->Length > 10)
        error = "Department code is required (up to 10 characters).";
    else if (String::IsNullOrWhiteSpace(Name))
        error = "Department name is required.";
    else
        return true;
    return false;
}

// ----------------------------------------------------------------------------- Programme
List<Course^>^ Programme::getCourses()
{
    return (gcnew CourseRepository())->getByProgramme(ProgrammeId);
}

List<Student^>^ Programme::getStudents()
{
    return (gcnew StudentRepository())->getByProgramme(ProgrammeId);
}

bool Programme::validate(String^% error)
{
    if (String::IsNullOrWhiteSpace(Code) || Code->Trim()->Length > 10)
        error = "Programme code is required (up to 10 characters).";
    else if (String::IsNullOrWhiteSpace(Name))
        error = "Programme name is required.";
    else if (String::IsNullOrWhiteSpace(DegreeAwarded))
        error = "Degree awarded is required (e.g. BSc).";
    else if (DurationYears < 1 || DurationYears > 8)
        error = "Duration must be between 1 and 8 years.";
    else if (RequiredCredits <= 0)
        error = "Required credits must be above zero.";
    else if (OwningDepartment == nullptr || OwningDepartment->DepartmentId == 0)
        error = "Choose the department that runs the programme.";
    else
        return true;
    return false;
}

// ----------------------------------------------------------------------------- Course
Course::Course()
{
    Prerequisites = gcnew List<Course^>();
    IsActive = true;
    Credits = 1.0;
    Level = 100;
}

bool Course::hasPrerequisite(Course^ course)
{
    for each (Course^ p in Prerequisites)
        if (p->CourseId == course->CourseId)
            return true;
    return false;
}

void Course::retire()
{
    IsActive = false;
}

bool Course::validate(String^% error)
{
    if (String::IsNullOrWhiteSpace(Code) || Code->Trim()->Length > 15)
        error = "Course code is required (up to 15 characters).";
    else if (String::IsNullOrWhiteSpace(Title))
        error = "Course title is required.";
    else if (Credits <= 0 || Credits > 10)
        error = "Credits must be above 0 and at most 10.";
    else if (Level < 100 || Level > 900)
        error = "Level must be between 100 and 900.";
    else if (OwningDepartment == nullptr || OwningDepartment->DepartmentId == 0)
        error = "Choose the department that owns the course.";
    else
    {
        for each (Course^ p in Prerequisites)
            if (p->CourseId == CourseId && CourseId != 0)
            {
                error = "A course cannot be its own prerequisite.";
                return false;
            }
        return true;
    }
    return false;
}

// ----------------------------------------------------------------------------- Semester
bool Semester::validate(String^% error)
{
    if (String::IsNullOrWhiteSpace(AcademicYear) ||
        !Text::RegularExpressions::Regex::IsMatch(AcademicYear->Trim(), "^\\d{4}/\\d{4}$"))
        error = "Academic year must look like 2026/2027.";
    else if (EndDate <= StartDate)
        error = "The semester must end after it starts.";
    else
        return true;
    return false;
}

// ----------------------------------------------------------------------------- CourseOffering
List<Student^>^ CourseOffering::getClassList()
{
    auto students = gcnew List<Student^>();
    for each (Enrollment^ e in (gcnew EnrollmentRepository())->getClassList(OfferingId))
        students->Add(e->EnrolledStudent);
    return students;
}

bool CourseOffering::validate(String^% error)
{
    if (OfferedCourse == nullptr || OfferedCourse->CourseId == 0)
        error = "Choose the course to offer.";
    else if (OfferingSemester == nullptr || OfferingSemester->SemesterId == 0)
        error = "Choose the semester.";
    else if (String::IsNullOrWhiteSpace(Section) || Section->Trim()->Length > 5)
        error = "Section is required (e.g. A).";
    else if (Capacity < 1 || Capacity > 1000)
        error = "Capacity must be between 1 and 1000.";
    else
        return true;
    return false;
}

String^ CourseOffering::ToString()
{
    String^ s = OfferedCourse == nullptr ? "?" : OfferedCourse->Code;
    s += "-" + Section;
    if (OfferingSemester != nullptr)
        s += " (" + OfferingSemester->getLabel() + ")";
    return s;
}
} // namespace UARMS
