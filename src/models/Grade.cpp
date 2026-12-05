#include "models/Grade.h"

#include "core/Errors.h"

namespace uarms
{

Grade::Grade(unsigned int enrollmentId, double score) : enrollmentId_(enrollmentId)
{
    setScore(score);
}

void Grade::setScore(double v)
{
    if (v < 0.0 || v > 100.0)
        throw ValidationError("Score must be between 0 and 100.");
    score_ = v;
}

const GradeBand& Grade::bandFor(double score, const std::vector<GradeBand>& scale)
{
    // The scale has gaps of 0.01 between bands (e.g. 79.99 / 80.00), so pick the
    // highest band whose minimum the score reaches rather than testing max too.
    const GradeBand* best = nullptr;
    for (const auto& band : scale)
        if (score >= band.minScore && (!best || band.minScore > best->minScore))
            best = &band;
    if (!best)
        throw ValidationError("No grade band covers a score of " + std::to_string(score));
    return *best;
}

} // namespace uarms
