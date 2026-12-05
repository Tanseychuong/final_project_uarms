#include "repositories/SemesterRepository.h"

#include "core/Errors.h"

namespace uarms
{

namespace
{
const char* kSelect =
    "SELECT semester_id, academic_year, term, start_date, end_date, registration_open FROM semesters";
}

const std::vector<std::string>& SemesterRepository::terms()
{
    static const std::vector<std::string> values{"Fall", "Spring", "Summer"};
    return values;
}

Semester SemesterRepository::fromRow(const Row& row)
{
    Semester s;
    s.id = colUInt(row, "semester_id");
    s.academicYear = colText(row, "academic_year");
    s.term = colText(row, "term");
    s.startDate = colText(row, "start_date");
    s.endDate = colText(row, "end_date");
    s.registrationOpen = colBool(row, "registration_open");
    return s;
}

void SemesterRepository::validate(const Semester& s)
{
    // Expect "YYYY/YYYY" with consecutive years.
    const auto& y = s.academicYear;
    bool ok = y.size() == 9 && y[4] == '/';
    if (ok)
    {
        try
        {
            ok = std::stoi(y.substr(5, 4)) == std::stoi(y.substr(0, 4)) + 1;
        }
        catch (const std::exception&)
        {
            ok = false;
        }
    }
    if (!ok)
        throw ValidationError("Academic year must look like 2026/2027.");
    if (s.startDate.empty() || s.endDate.empty() || s.endDate <= s.startDate) // ISO dates compare as text
        throw ValidationError("The end date must be after the start date.");
}

unsigned int SemesterRepository::create(const Semester& s)
{
    validate(s);
    db_.execute("INSERT INTO semesters (academic_year, term, start_date, end_date, registration_open) "
                "VALUES (?, ?, ?, ?, ?)",
                {s.academicYear, s.term, s.startDate, s.endDate, s.registrationOpen});
    return static_cast<unsigned int>(db_.lastInsertId());
}

std::optional<Semester> SemesterRepository::findById(unsigned int id)
{
    auto rows = db_.query(std::string(kSelect) + " WHERE semester_id = ?", {id});
    if (rows.empty())
        return std::nullopt;
    return fromRow(rows.front());
}

std::vector<Semester> SemesterRepository::findAll()
{
    std::vector<Semester> out;
    for (const auto& row : db_.query(std::string(kSelect) + " ORDER BY start_date DESC"))
        out.push_back(fromRow(row));
    return out;
}

bool SemesterRepository::update(const Semester& s)
{
    validate(s);
    return db_.execute("UPDATE semesters SET academic_year = ?, term = ?, start_date = ?, end_date = ?, "
                       "registration_open = ? WHERE semester_id = ?",
                       {s.academicYear, s.term, s.startDate, s.endDate, s.registrationOpen, s.id}) > 0;
}

bool SemesterRepository::remove(unsigned int id)
{
    return db_.execute("DELETE FROM semesters WHERE semester_id = ?", {id}) > 0;
}

bool SemesterRepository::setRegistrationOpen(unsigned int id, bool open)
{
    return db_.execute("UPDATE semesters SET registration_open = ? WHERE semester_id = ?", {open, id}) > 0;
}

} // namespace uarms
