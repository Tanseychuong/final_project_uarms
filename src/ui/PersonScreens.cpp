#include "ui/PersonScreens.h"

#include "reports/TranscriptPdf.h"
#include "repositories/EnrollmentRepository.h"

#include <ctime>

namespace uarms
{

namespace
{
int currentYear()
{
    const std::time_t now = std::time(nullptr);
    return std::localtime(&now)->tm_year + 1900;
}
} // namespace

// =============================================================================
// Students
// =============================================================================
void StudentScreen::fillDetails(Student& s, bool isNew)
{
    std::cout << "-- Admission details --\n";
    s.setAdmissionYear(io::readIntWithDefault("Admission year: ", 1990, 2100,
                                              s.getAdmissionYear() ? s.getAdmissionYear() : currentYear()));
    if (isNew)
        s.setStudentNumber(repo_.nextStudentNumber(s.getAdmissionYear())); // suggested, can be changed below
    s.setStudentNumber(io::readWithDefault("Student number: ", s.getStudentNumber()));

    std::cout << "Programme:\n";
    while (true)
    {
        if (const unsigned int id = ui::pickProgramme(db_, isNew ? "Programme id: " : "Programme id (Enter = keep): "))
            s.setProgrammeId(id);
        if (s.getProgrammeId())
            break;
        io::printError("Pick the programme the student was admitted to.");
    }

    const int defaultGrad = s.getExpectedGradYear() ? s.getExpectedGradYear() : s.getAdmissionYear() + 4;
    s.setExpectedGradYear(io::readIntWithDefault("Expected graduation year: ", s.getAdmissionYear(),
                                                 s.getAdmissionYear() + 10, defaultGrad));
    s.setPreviousSchool(io::readWithDefault("Previous school: ", s.getPreviousSchool(), "e.g. Achimota School"));
    s.setGuardianName(io::readWithDefault("Guardian / parent name: ", s.getGuardianName(), "e.g. Mrs. Adjei"));
    s.setGuardianPhone(io::readWithDefault("Guardian phone: ", s.getGuardianPhone(), "e.g. +233 24 000 0000"));
    if (!isNew)
        s.setStatus(io::readChoice("Status: ", Student::statuses(), s.getStatus()));
}

std::vector<std::string> StudentScreen::columns() const
{
    return {"Student No.", "Name", "Programme", "Admitted", "Status", "Email"};
}

std::vector<std::string> StudentScreen::cells(const Student& s) const
{
    return {s.getStudentNumber(), s.getFullName(), s.getProgrammeCode(), std::to_string(s.getAdmissionYear()),
            s.getStatus(), s.getEmail()};
}

void StudentScreen::addExtraItems(std::vector<MenuItem>& items)
{
    items.push_back({"Change status (suspend / withdraw / graduate)", [this] { changeStatus(); }});
    items.push_back({"View a student's course registrations", [this] { viewEnrollments(); }});
    items.push_back({"Generate transcript PDF", [this] { transcriptPdf(); }});
}

void StudentScreen::transcriptPdf()
{
    auto s = choose();
    if (!s)
        return;
    const std::string path = TranscriptPdf(db_, session_).exportFor(s->getId()); // admin-only check inside
    io::printSuccess("PDF transcript saved to " + path);
    if (io::confirm("Open it now?") && !io::openWithDefaultApp(path))
        io::printError("Could not open a PDF viewer. Open the file from the exports folder.");
}

void StudentScreen::changeStatus()
{
    auto s = choose();
    if (!s)
        return;
    const std::string status = io::readChoice("New status: ", Student::statuses(), s->getStatus());
    repo_.setStatus(s->getId(), status);
    audit("UPDATE", s->getId(), "status " + s->getStatus() + " -> " + status);
    io::printSuccess(s->getFullName() + " is now " + status + ".");
}

void StudentScreen::viewEnrollments()
{
    auto s = choose();
    if (!s)
        return;
    TextTable t({"Enrol. ID", "Semester", "Course", "Title", "Status", "Grade"});
    for (const auto& e : EnrollmentRepository(db_).findByStudent(s->getId()))
        t.addRow({std::to_string(e.id), e.semesterLabel, e.courseCode, e.courseTitle, e.status, e.letter});
    std::cout << '\n' << s->getStudentNumber() << "  " << s->getFullName() << '\n';
    t.print(std::cout);
}

// =============================================================================
// Faculty
// =============================================================================
void FacultyScreen::fillDetails(Faculty& f, bool isNew)
{
    std::cout << "-- Staff details --\n";
    f.setStaffNumber(requiredWithDefault("Staff number (e.g. FAC-003): ", f.getStaffNumber()));
    std::cout << "Department:\n";
    while (true)
    {
        if (const unsigned int id = ui::pickDepartment(db_, isNew ? "Department id: " : "Department id (Enter = keep): "))
            f.setDepartmentId(id);
        if (f.getDepartmentId())
            break;
        io::printError("Pick the lecturer's department.");
    }
    f.setAcademicRank(io::readChoice("Academic rank: ", Faculty::ranks(), f.getAcademicRank()));
    f.setHighestQualification(
        io::readWithDefault("Highest qualification: ", f.getHighestQualification(), "e.g. PhD Computer Science"));
    f.setSpecialization(io::readWithDefault("Specialization: ", f.getSpecialization(), "e.g. Software Engineering"));
    f.setHireDate(io::readDate("Hire date (YYYY-MM-DD, Enter = skip): ", true, f.getHireDate()));
}

std::vector<std::string> FacultyScreen::columns() const
{
    return {"Staff No.", "Name", "Dept", "Rank", "Email"};
}

std::vector<std::string> FacultyScreen::cells(const Faculty& f) const
{
    return {f.getStaffNumber(), f.getFullName(), f.getDepartmentCode(), f.getAcademicRank(), f.getEmail()};
}

// =============================================================================
// Admin staff
// =============================================================================
void AdminStaffScreen::fillDetails(AdminStaff& a, bool /*isNew*/)
{
    std::cout << "-- Staff details --\n";
    a.setStaffNumber(requiredWithDefault("Staff number (e.g. ADM-002): ", a.getStaffNumber()));
    a.setOffice(requiredWithDefault("Office: ", a.getOffice(), "e.g. Registry"));
    a.setPosition(io::readWithDefault("Position: ", a.getPosition(), "e.g. Assistant Registrar"));
    a.setHireDate(io::readDate("Hire date (YYYY-MM-DD, Enter = skip): ", true, a.getHireDate()));
}

std::vector<std::string> AdminStaffScreen::columns() const
{
    return {"Staff No.", "Name", "Office", "Position", "Email"};
}

std::vector<std::string> AdminStaffScreen::cells(const AdminStaff& a) const
{
    return {a.getStaffNumber(), a.getFullName(), a.getOffice(), a.getPosition(), a.getEmail()};
}

} // namespace uarms
