#pragma once
/**
 * @file TranscriptPdf.h
 * @brief Produces a student's academic transcript as a printable PDF (admin only).
 *
 * Access control lives here, not only in the menu: the constructor refuses any
 * session that is not an Admin, so no other screen can produce a PDF transcript
 * by mistake. Every PDF produced is recorded in the audit log.
 */
#include "db/Database.h"
#include "services/AuthService.h"

#include <string>

namespace uarms
{

class PdfDocument;
struct TranscriptData;

class TranscriptPdf
{
  public:
    /// @throws AccessDeniedError unless actor is an Admin.
    TranscriptPdf(Database& db, const Session& actor);

    /// Writes <folder>/transcript_<student number>.pdf. @return the file path.
    std::string exportFor(unsigned int studentId, const std::string& folder = "exports");

  private:
    void draw(PdfDocument& pdf, const TranscriptData& data) const;

    Database& db_;
    const Session& actor_;
};

} // namespace uarms
