#include "services/GpaCalculator.h"
#include "data/DatabaseManager.h"
#include "models/Academic.h"
#include "models/Student.h"

using namespace System;
using namespace System::Data;
using namespace System::Collections::Generic;

namespace UARMS
{
List<TranscriptLine^>^ GpaCalculator::transcriptLines(int studentId)
{
    auto lines = gcnew List<TranscriptLine^>();
    DataTable^ t = DatabaseManager::getInstance()->query(
        "SELECT v.*, sem.start_date FROM v_transcript v JOIN semesters sem ON sem.semester_id = v.semester_id "
        "WHERE v.student_id = @p0 ORDER BY sem.start_date, v.course_code",
        studentId);
    for each (DataRow^ r in t->Rows)
    {
        auto l = gcnew TranscriptLine();
        l->SemesterId = Db::toInt(r, "semester_id");
        l->SemesterLabel = Db::text(r, "academic_year") + " " + Db::text(r, "term");
        l->CourseCode = Db::text(r, "course_code");
        l->CourseTitle = Db::text(r, "course_title");
        l->Credits = Db::toDouble(r, "credits");
        l->Score = Db::toDouble(r, "score");
        l->Letter = Db::text(r, "letter");
        l->GradePoint = Db::toDouble(r, "grade_point");
        lines->Add(l);
    }
    return lines;
}

double GpaCalculator::gpaOf(IEnumerable<TranscriptLine^>^ lines)
{
    double credits = 0, points = 0;
    for each (TranscriptLine^ l in lines)
    {
        credits += l->Credits;
        points += l->qualityPoints();
    }
    return credits > 0 ? Math::Round(points / credits, 2) : 0.0;
}

double GpaCalculator::semesterGpa(Student^ student, Semester^ semester)
{
    auto inSemester = gcnew List<TranscriptLine^>();
    for each (TranscriptLine^ l in transcriptLines(student->PersonId))
        if (l->SemesterId == semester->SemesterId)
            inSemester->Add(l);
    return gpaOf(inSemester);
}

double GpaCalculator::cgpa(Student^ student)
{
    return gpaOf(transcriptLines(student->PersonId));
}

String^ GpaCalculator::classOfDegree(double cgpa)
{
    Object^ name = DatabaseManager::getInstance()->scalar(
        "SELECT class_name FROM degree_classes WHERE @p0 BETWEEN min_cgpa AND max_cgpa ORDER BY rank_order LIMIT 1",
        Math::Round(cgpa, 2));
    return name == nullptr ? "" : name->ToString();
}
} // namespace UARMS
