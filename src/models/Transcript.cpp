#include "models/Transcript.h"

#include <algorithm>
#include <cmath>
#include <utility>

namespace uarms
{

Transcript::Transcript(std::string studentNumber, std::string studentName, std::string programme)
    : studentNumber_(std::move(studentNumber)), studentName_(std::move(studentName)),
      programme_(std::move(programme))
{
}

std::vector<std::string> Transcript::semesters() const
{
    std::vector<std::string> out;
    for (const auto& e : entries_)
    {
        const std::string label = e.semesterLabel();
        if (std::find(out.begin(), out.end(), label) == out.end())
            out.push_back(label);
    }
    return out;
}

double Transcript::semesterGpa(const std::string& semesterLabel) const
{
    double credits = 0.0, points = 0.0;
    for (const auto& e : entries_)
        if (e.semesterLabel() == semesterLabel)
        {
            credits += e.credits;
            points += e.qualityPoints();
        }
    return credits > 0.0 ? round2(points / credits) : 0.0;
}

double Transcript::cgpa() const
{
    double credits = 0.0, points = 0.0;
    for (const auto& e : entries_)
    {
        credits += e.credits;
        points += e.qualityPoints();
    }
    return credits > 0.0 ? round2(points / credits) : 0.0;
}

double Transcript::totalCredits() const
{
    double credits = 0.0;
    for (const auto& e : entries_)
        credits += e.credits;
    return credits;
}

double Transcript::round2(double v)
{
    return std::round(v * 100.0) / 100.0;
}

} // namespace uarms
