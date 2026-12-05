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
#include "reports/Report.h"

namespace uarms
{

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
