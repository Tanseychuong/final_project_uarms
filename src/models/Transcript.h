#pragma once
/**
 * @file Transcript.h
 * @brief A student's academic record: graded courses grouped by semester, with GPA.
 *
 * Composition: a Transcript owns a list of TranscriptEntry objects and computes
 * semester GPA and cumulative GPA (CGPA) from them. The calculation is the
 * standard credit-weighted average:  sum(credits * grade_point) / sum(credits).
 */
#include <string>
#include <vector>

namespace uarms
{

/// One graded course on a transcript.
struct TranscriptEntry
{
    std::string academicYear;
    std::string term;
    std::string courseCode;
    std::string courseTitle;
    double credits = 0.0;
    double score = 0.0;
    std::string letter;
    double gradePoint = 0.0;

    double qualityPoints() const { return credits * gradePoint; }
    std::string semesterLabel() const { return academicYear + " " + term; }
};

class Transcript
{
  public:
    Transcript(std::string studentNumber, std::string studentName, std::string programme);

    /// Entries must be added in chronological order (the repository sorts them).
    void addEntry(const TranscriptEntry& entry) { entries_.push_back(entry); }

    const std::vector<TranscriptEntry>& entries() const { return entries_; }
    bool empty() const { return entries_.empty(); }

    const std::string& studentNumber() const { return studentNumber_; }
    const std::string& studentName() const { return studentName_; }
    const std::string& programme() const { return programme_; }

    /// Semester labels in the order they first appear.
    std::vector<std::string> semesters() const;
    /// GPA for a single semester (0 if nothing graded).
    double semesterGpa(const std::string& semesterLabel) const;
    /// Cumulative GPA across every graded course, rounded to 2 decimals.
    double cgpa() const;
    double totalCredits() const;

  private:
    static double round2(double v);

    std::string studentNumber_;
    std::string studentName_;
    std::string programme_;
    std::vector<TranscriptEntry> entries_;
};

} // namespace uarms
