#pragma once
// =============================================================================
// Academic domain (Figure 5): Department, Programme, Course, Semester and
// CourseOffering. References to other objects are handles (Department^ ...),
// the C++/CLI equivalent of the pointers drawn in the class diagram.
// =============================================================================
#include "core/Enums.h"

namespace UARMS
{
ref class Faculty;
ref class Student;
ref class Programme;
ref class Course;

public ref class Department
{
  public:
    property int DepartmentId;
    property System::String^ Code;
    property System::String^ Name;
    property Faculty^ Head; ///< [0..1] head of department

    /// Appoints a lecturer of this department as head (nullptr removes the head).
    void setHead(Faculty^ faculty);
    System::Collections::Generic::List<UARMS::Programme^>^ getProgrammes();
    System::Collections::Generic::List<Faculty^>^ getFaculty();
    bool validate(System::String^% error);
    virtual System::String^ ToString() override { return Code + " - " + Name; }
};

public ref class Programme
{
  public:
    property int ProgrammeId;
    property System::String^ Code;
    property System::String^ Name;
    property System::String^ DegreeAwarded;
    property int DurationYears;
    property double RequiredCredits;
    property Department^ OwningDepartment;

    Programme() { DegreeAwarded = "BSc"; DurationYears = 4; RequiredCredits = 40.0; }
    System::Collections::Generic::List<UARMS::Course^>^ getCourses();
    System::Collections::Generic::List<Student^>^ getStudents();
    bool validate(System::String^% error);
    /// e.g. "BSc Computer Science"
    System::String^ getDisplayName() { return DegreeAwarded + " " + Name; }
    virtual System::String^ ToString() override { return Code + " - " + Name; }
};

public ref class Course
{
  public:
    property int CourseId;
    property System::String^ Code;
    property System::String^ Title;
    property double Credits;
    property int Level;
    property System::String^ Description;
    property Department^ OwningDepartment;
    property System::Collections::Generic::List<Course^>^ Prerequisites;
    property bool IsActive;

    Course();
    /// True if the given course must be passed before this one.
    bool hasPrerequisite(Course^ course);
    /// Retires the course: kept for old transcripts, never offered again.
    void retire();
    bool validate(System::String^% error);
    virtual System::String^ ToString() override { return Code + " - " + Title; }
};

public ref class Semester
{
  public:
    property int SemesterId;
    property System::String^ AcademicYear; ///< e.g. 2026/2027
    property UARMS::Term SemesterTerm;
    property System::DateTime StartDate;
    property System::DateTime EndDate;
    property bool RegistrationOpen;

    void openRegistration() { RegistrationOpen = true; }
    void closeRegistration() { RegistrationOpen = false; }
    bool isRegistrationOpen() { return RegistrationOpen; }
    bool validate(System::String^% error);
    /// e.g. "2026/2027 Spring"
    System::String^ getLabel() { return AcademicYear + " " + EnumText::toText(SemesterTerm); }
    virtual System::String^ ToString() override { return getLabel(); }
};

public ref class CourseOffering
{
  public:
    property int OfferingId;
    property Course^ OfferedCourse;
    property Semester^ OfferingSemester;
    property Faculty^ Lecturer; ///< nullptr = not assigned yet
    property System::String^ Section;
    property int Capacity;
    property int RegisteredCount; ///< loaded with the offering

    CourseOffering() { Section = "A"; Capacity = 60; }
    /// Students currently registered (status Registered).
    System::Collections::Generic::List<Student^>^ getClassList();
    int seatsLeft() { return Capacity - RegisteredCount; }
    bool validate(System::String^% error);
    virtual System::String^ ToString() override;
};
} // namespace UARMS
