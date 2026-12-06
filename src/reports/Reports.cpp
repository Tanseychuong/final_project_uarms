#include "reports/Reports.h"

#include "core/Errors.h"
#include "models/Transcript.h"
#include "repositories/CourseOfferingRepository.h"
#include "repositories/EnrollmentRepository.h"
#include "repositories/GradeRepository.h"
#include "repositories/SemesterRepository.h"
#include "repositories/StudentRepository.h"

#include <map>
#include <utility>

namespace uarms
{

// =============================================================================
// Transcript
// =============================================================================
TranscriptData loadTranscript(Database& db, unsigned int studentId)
{
    auto student = StudentRepository(db).findById(studentId);
    if (!student)
        throw ValidationError("No such student.");

    auto prog = db.query("SELECT p.name, p.degree_type, p.required_credits, d.name AS department "
                         "FROM programmes p JOIN departments d ON d.department_id = p.department_id "
                         "WHERE p.programme_id = ?",
                         {student->getProgrammeId()});
    const std::string programme =
        prog.empty() ? "" : colText(prog.front(), "degree_type") + " " + colText(prog.front(), "name");

    // Build the Transcript model (composition) from the v_transcript view.
    Transcript transcript(student->getStudentNumber(), student->getFullName(), programme);
    for (const auto& r : db.query("SELECT academic_year, term, course_code, course_title, credits, score, letter, "
                                  "grade_point FROM v_transcript WHERE student_id = ? "
                                  "ORDER BY academic_year, FIELD(term, 'Fall', 'Spring', 'Summer'), course_code",
                                  {studentId}))
    {
        TranscriptEntry e;
        e.academicYear = colText(r, "academic_year");
        e.term = colText(r, "term");
        e.courseCode = colText(r, "course_code");
        e.courseTitle = colText(r, "course_title");
        e.credits = colDouble(r, "credits");
        e.score = colDouble(r, "score");
        e.letter = colText(r, "letter");
        e.gradePoint = colDouble(r, "grade_point");
        transcript.addEntry(e);
    }

    std::vector<std::string> inProgress;
    for (const auto& e : EnrollmentRepository(db).findByStudent(studentId))
        if (e.status == "Registered")
            inProgress.push_back(e.courseCode + " (" + e.semesterLabel + ")");

    const std::string degreeClass = GradeRepository(db).degreeClassFor(transcript.cgpa());
    return TranscriptData{*student,
                          programme,
                          prog.empty() ? "" : colText(prog.front(), "department"),
                          prog.empty() ? 0.0 : colDouble(prog.front(), "required_credits"),
                          std::move(transcript),
                          degreeClass,
                          std::move(inProgress)};
}

void TranscriptReport::build()
{
    const TranscriptData data = loadTranscript(db_, studentId_);
    const Student& student = data.student;
    const Transcript& transcript = data.transcript;
    studentNumber_ = student.getStudentNumber();

    headerLines_ = {"Name        : " + student.getFullName(),
                    "Student No. : " + student.getStudentNumber(),
                    "Programme   : " + data.programme,
                    "Admitted    : " + std::to_string(student.getAdmissionYear()) +
                        "      Status: " + student.getStatus()};

    table_.setHeaders({"Semester", "Code", "Course title", "Credits", "Grade", "Points"});
    for (const auto& sem : transcript.semesters())
    {
        for (const auto& e : transcript.entries())
            if (e.semesterLabel() == sem)
                table_.addRow({sem, e.courseCode, e.courseTitle, TextTable::fixed(e.credits, 1), e.letter,
                               TextTable::fixed(e.gradePoint)});
        table_.addRow({"", "", "Semester GPA", "", "", TextTable::fixed(transcript.semesterGpa(sem))});
        table_.addSeparator();
    }

    footerLines_.push_back("Credits completed : " + TextTable::fixed(transcript.totalCredits(), 1) + " of " +
                           TextTable::fixed(data.requiredCredits, 1) + " required");
    footerLines_.push_back("Cumulative GPA    : " + TextTable::fixed(transcript.cgpa()));
    if (!transcript.empty())
        footerLines_.push_back(std::string(transcript.totalCredits() >= data.requiredCredits ? "Degree class      : "
                                                                                              : "Current standing  : ") +
                               (data.degreeClass.empty() ? "Below pass" : data.degreeClass));

    std::string inProgress;
    for (const auto& c : data.inProgress)
        inProgress += (inProgress.empty() ? "" : ", ") + c;
    if (!inProgress.empty())
        footerLines_.push_back("In progress       : " + inProgress);
}

// =============================================================================
// Graduating list
// =============================================================================
std::string GraduatingListReport::fileStem() const
{
    return programmeId_ ? "graduating_list_programme_" + std::to_string(programmeId_) : "graduating_list";
}

void GraduatingListReport::build()
{
    const std::string sql = "SELECT student_number, student_name, programme_code, credits_attempted, cgpa, "
                            "degree_class FROM v_graduating_list";
    ResultSet rows = programmeId_ ? db_.query(sql + " WHERE programme_id = ?", {programmeId_}) : db_.query(sql);

    if (programmeId_)
    {
        auto p = db_.query("SELECT code, name FROM programmes WHERE programme_id = ?", {programmeId_});
        if (!p.empty())
            headerLines_.push_back("Programme: " + colText(p.front(), "code") + " - " + colText(p.front(), "name"));
    }
    else
    {
        headerLines_.push_back("Programme: all programmes");
    }
    headerLines_.push_back("Students who have completed their programme's required credits,");
    headerLines_.push_back("ordered by degree class and then CGPA.");

    table_.setHeaders({"#", "Student No.", "Name", "Programme", "Credits", "CGPA", "Class"});
    std::map<std::string, int> perClass;
    int n = 0;
    for (const auto& r : rows)
    {
        table_.addRow({std::to_string(++n), colText(r, "student_number"), colText(r, "student_name"),
                       colText(r, "programme_code"), colText(r, "credits_attempted"), colText(r, "cgpa"),
                       colText(r, "degree_class")});
        ++perClass[colText(r, "degree_class")];
    }

    footerLines_.push_back("Total qualified: " + std::to_string(n));
    for (const auto& [cls, count] : perClass)
        footerLines_.push_back("  " + cls + ": " + std::to_string(count));
}

// =============================================================================
// Fee balances
// =============================================================================
void FeeBalanceReport::build()
{
    auto sem = SemesterRepository(db_).findById(semesterId_);
    if (!sem)
        throw ValidationError("No such semester.");
    headerLines_.push_back("Semester: " + sem->label());
    headerLines_.push_back(outstandingOnly_ ? "Showing students who still owe money." : "Showing all students.");

    std::string sql = "SELECT fb.student_number, CONCAT(p.first_name, ' ', p.last_name) AS name, pr.code, "
                      "fb.billed, fb.paid, fb.billed - fb.paid AS balance "
                      "FROM v_fee_balance fb JOIN persons p ON p.person_id = fb.student_id "
                      "JOIN students s ON s.person_id = fb.student_id "
                      "JOIN programmes pr ON pr.programme_id = s.programme_id "
                      "WHERE fb.semester_id = ? AND s.status = 'Active'";
    if (outstandingOnly_)
        sql += " AND fb.billed - fb.paid > 0";
    sql += " ORDER BY fb.student_number";

    table_.setHeaders({"Student No.", "Name", "Programme", "Billed", "Paid", "Balance"});
    double billed = 0, paid = 0;
    for (const auto& r : db_.query(sql, {semesterId_}))
    {
        billed += colDouble(r, "billed");
        paid += colDouble(r, "paid");
        table_.addRow({colText(r, "student_number"), colText(r, "name"), colText(r, "code"), colText(r, "billed"),
                       colText(r, "paid"), colText(r, "balance")});
    }
    footerLines_.push_back("Total billed     : GHS " + TextTable::fixed(billed));
    footerLines_.push_back("Total paid       : GHS " + TextTable::fixed(paid));
    footerLines_.push_back("Total outstanding: GHS " + TextTable::fixed(billed - paid));
}

// =============================================================================
// Class list
// =============================================================================
void ClassListReport::build()
{
    auto o = CourseOfferingRepository(db_).findById(offeringId_);
    if (!o)
        throw ValidationError("No such course offering.");
    headerLines_.push_back("Course   : " + o->courseCode + " - " + o->courseTitle + " (section " + o->section + ")");
    headerLines_.push_back("Semester : " + o->semesterLabel);
    headerLines_.push_back("Lecturer : " + (o->lecturerName.empty() ? std::string("(not assigned)") : o->lecturerName));

    table_.setHeaders({"Enrol. ID", "Student No.", "Name", "Status", "Score", "Grade"});
    double total = 0;
    int graded = 0, count = 0;
    for (const auto& r : EnrollmentRepository(db_).classList(offeringId_))
    {
        ++count;
        if (!colText(r, "score").empty())
        {
            total += colDouble(r, "score");
            ++graded;
        }
        table_.addRow({colText(r, "enrollment_id"), colText(r, "student_number"), colText(r, "student_name"),
                       colText(r, "status"), colText(r, "score"), colText(r, "letter")});
    }
    footerLines_.push_back("Enrolled: " + std::to_string(count) + " of " + std::to_string(o->capacity) +
                           "   Graded: " + std::to_string(graded));
    if (graded)
        footerLines_.push_back("Class average: " + TextTable::fixed(total / graded));
}

} // namespace uarms
