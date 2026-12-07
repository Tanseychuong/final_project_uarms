#include "models/Grade.h"
#include "core/Exceptions.h"
#include "data/DatabaseManager.h"
#include "data/Repositories.h"
#include "services/AuthService.h"

using namespace System;
using namespace System::Data;
using namespace System::Collections::Generic;

namespace UARMS
{
// ----------------------------------------------------------------------------- GradingScale
List<GradeBand^>^ GradingScale::getBands()
{
    if (bands == nullptr)
    {
        auto loaded = gcnew List<GradeBand^>();
        for each (DataRow^ r in DatabaseManager::getInstance()
                                    ->query("SELECT * FROM grading_scale ORDER BY min_score DESC")
                                    ->Rows)
        {
            auto b = gcnew GradeBand();
            b->Letter = Db::text(r, "letter");
            b->MinScore = Db::toDouble(r, "min_score");
            b->MaxScore = Db::toDouble(r, "max_score");
            b->GradePoint = Db::toDouble(r, "grade_point");
            loaded->Add(b);
        }
        if (loaded->Count == 0)
            throw gcnew DatabaseException("The grading_scale table is empty. Run database/seed.sql.");
        bands = loaded;
    }
    return bands;
}

GradeBand^ GradingScale::lookup(double score)
{
    for each (GradeBand^ b in getBands()) // highest band first
        if (score >= b->MinScore)
            return b;
    return getBands()[getBands()->Count - 1];
}

// ----------------------------------------------------------------------------- Grade
void Grade::setScore(double score)
{
    if (score < 0 || score > 100 || Double::IsNaN(score))
        throw gcnew ValidationException("A score must be between 0 and 100.");
    Score = Math::Round(score, 2);
    GradeBand^ band = GradingScale::lookup(Score);
    Letter = band->Letter;
    GradePoint = band->GradePoint;
}

Grade^ Grade::record(Enrollment^ enrollment, double score)
{
    AuthService::getInstance()->demand(Permission::EnterGrade, enrollment);
    if (enrollment->Status != EnrollmentStatus::Registered)
        throw gcnew ValidationException("Only Registered students can be graded (this enrollment is " +
                                        EnumText::toText(enrollment->Status) + ").");

    auto grades = gcnew GradeRepository();
    Grade^ grade = grades->getByEnrollment(enrollment->EnrollmentId);
    bool isNew = grade == nullptr;
    if (isNew)
    {
        grade = gcnew Grade();
        grade->EnrollmentId = enrollment->EnrollmentId;
    }
    grade->setScore(score);
    grade->EnteredBy = AuthService::getInstance()->currentUser();
    grade->EnteredAt = DateTime::Now;
    if (isNew)
        grades->create(grade); // trg_grades_before_insert writes the audit entry
    else
        grades->update(grade); // trg_grades_before_update logs old -> new
    enrollment->EnrollmentGrade = grade;
    return grade;
}

void Grade::removeFor(Enrollment^ enrollment)
{
    AuthService::getInstance()->demand(Permission::EnterGrade, enrollment);
    auto grades = gcnew GradeRepository();
    Grade^ grade = grades->getByEnrollment(enrollment->EnrollmentId);
    if (grade == nullptr)
        throw gcnew ValidationException("This student has no grade yet.");
    grades->remove(grade->GradeId); // trg_grades_before_delete writes the audit entry
    enrollment->EnrollmentGrade = nullptr;
}
} // namespace UARMS
