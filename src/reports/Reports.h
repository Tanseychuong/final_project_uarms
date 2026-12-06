#pragma once
/**
 * @file Reports.h
 * @brief The concrete reports UARMS can produce.
 *
 *  - TranscriptReport      one student's graded courses by semester, semester GPA, CGPA
 *  - GraduatingListReport  students who met their credit requirement, with CGPA and degree class
 *  - FeeBalanceReport      billed / paid / outstanding per student for a semester
 *  - ClassListReport       students in one course offering, with grades
 */
#include "models/Student.h"
#include "models/Transcript.h"
#include "reports/Report.h"

namespace uarms
{

/// Everything a transcript shows, loaded once and shared by the text/CSV report and the PDF.
struct TranscriptData
{
    Student student;
    std::string programme;          ///< e.g. "BSc Computer Science"
    std::string departmentName;
    double requiredCredits = 0.0;
    Transcript transcript;          ///< graded courses, oldest semester first
    std::string degreeClass;        ///< class for the CGPA ("" = below pass)
    std::vector<std::string> inProgress; ///< course codes registered but not graded yet
};

/// Loads a student's transcript. @throws ValidationError if the student does not exist.
TranscriptData loadTranscript(Database& db, unsigned int studentId);

class TranscriptReport : public Report
{
  public:
    TranscriptReport(Database& db, unsigned int studentId) : Report(db), studentId_(studentId) {}
    std::string title() const override { return "ACADEMIC TRANSCRIPT"; }

  protected:
    void build() override;
    std::string fileStem() const override { return "transcript_" + studentNumber_; }

  private:
    unsigned int studentId_;
    std::string studentNumber_;
};

class GraduatingListReport : public Report
{
  public:
    /// @param programmeId 0 = all programmes
    GraduatingListReport(Database& db, unsigned int programmeId = 0) : Report(db), programmeId_(programmeId) {}
    std::string title() const override { return "GRADUATING LIST"; }

  protected:
    void build() override;
    std::string fileStem() const override;

  private:
    unsigned int programmeId_;
};

class FeeBalanceReport : public Report
{
  public:
    FeeBalanceReport(Database& db, unsigned int semesterId, bool outstandingOnly)
        : Report(db), semesterId_(semesterId), outstandingOnly_(outstandingOnly)
    {
    }
    std::string title() const override { return "FEE BALANCE REPORT"; }

  protected:
    void build() override;
    std::string fileStem() const override { return "fees_semester_" + std::to_string(semesterId_); }

  private:
    unsigned int semesterId_;
    bool outstandingOnly_;
};

class ClassListReport : public Report
{
  public:
    ClassListReport(Database& db, unsigned int offeringId) : Report(db), offeringId_(offeringId) {}
    std::string title() const override { return "CLASS LIST"; }

  protected:
    void build() override;
    std::string fileStem() const override { return "class_list_" + std::to_string(offeringId_); }

  private:
    unsigned int offeringId_;
};

} // namespace uarms
