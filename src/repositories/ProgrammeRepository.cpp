#include "repositories/ProgrammeRepository.h"

#include "core/Errors.h"

namespace uarms
{

namespace
{
const char* kSelect = "SELECT programme_id, department_id, code, name, degree_type, duration_years, "
                      "required_credits, is_active FROM programmes";
}

const std::vector<std::string>& ProgrammeRepository::degreeTypes()
{
    static const std::vector<std::string> values{"BSc", "BA", "MSc", "MA", "PhD", "Diploma"};
    return values;
}

Programme ProgrammeRepository::fromRow(const Row& row)
{
    Programme p;
    p.id = colUInt(row, "programme_id");
    p.departmentId = colUInt(row, "department_id");
    p.code = colText(row, "code");
    p.name = colText(row, "name");
    p.degreeType = colText(row, "degree_type");
    p.durationYears = colInt(row, "duration_years");
    p.requiredCredits = colDouble(row, "required_credits");
    p.isActive = colBool(row, "is_active");
    return p;
}

void ProgrammeRepository::validate(const Programme& p)
{
    if (p.code.empty() || p.name.empty())
        throw ValidationError("Programme code and name are required.");
    if (p.departmentId == 0)
        throw ValidationError("A programme must belong to a department.");
    if (p.durationYears < 1 || p.durationYears > 10)
        throw ValidationError("Duration must be 1 to 10 years.");
    if (p.requiredCredits <= 0)
        throw ValidationError("Required credits must be positive.");
}

unsigned int ProgrammeRepository::create(const Programme& p)
{
    validate(p);
    db_.execute("INSERT INTO programmes (department_id, code, name, degree_type, duration_years, required_credits, "
                "is_active) VALUES (?, ?, ?, ?, ?, ?, ?)",
                {p.departmentId, p.code, p.name, p.degreeType, p.durationYears, p.requiredCredits, p.isActive});
    return static_cast<unsigned int>(db_.lastInsertId());
}

std::optional<Programme> ProgrammeRepository::findById(unsigned int id)
{
    auto rows = db_.query(std::string(kSelect) + " WHERE programme_id = ?", {id});
    if (rows.empty())
        return std::nullopt;
    return fromRow(rows.front());
}

std::vector<Programme> ProgrammeRepository::findAll()
{
    std::vector<Programme> out;
    for (const auto& row : db_.query(std::string(kSelect) + " ORDER BY code"))
        out.push_back(fromRow(row));
    return out;
}

bool ProgrammeRepository::update(const Programme& p)
{
    validate(p);
    return db_.execute("UPDATE programmes SET department_id = ?, code = ?, name = ?, degree_type = ?, "
                       "duration_years = ?, required_credits = ?, is_active = ? WHERE programme_id = ?",
                       {p.departmentId, p.code, p.name, p.degreeType, p.durationYears, p.requiredCredits,
                        p.isActive, p.id}) > 0;
}

bool ProgrammeRepository::remove(unsigned int id)
{
    return db_.execute("DELETE FROM programmes WHERE programme_id = ?", {id}) > 0;
}

} // namespace uarms
