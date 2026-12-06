#include "reports/PdfDocument.h"

#include <cstdio>
#include <fstream>
#include <stdexcept>

namespace uarms
{

namespace
{
// Glyph widths (1/1000 em) for characters 32..126, from the standard Adobe
// font metrics of Helvetica and Helvetica-Bold with WinAnsiEncoding.
const short kHelvetica[95] = {
    278, 278, 355, 556, 556, 889, 667, 191, 333, 333, 389, 584, 278, 333, 278, 278, // space../
    556, 556, 556, 556, 556, 556, 556, 556, 556, 556,                               // 0-9
    278, 278, 584, 584, 584, 556, 1015,                                             // :;<=>?@
    667, 667, 722, 722, 667, 611, 778, 722, 278, 500, 667, 556, 833,                // A-M
    722, 778, 667, 778, 722, 667, 611, 722, 667, 944, 667, 667, 611,                // N-Z
    278, 278, 278, 469, 556, 333,                                                   // [\]^_`
    556, 556, 500, 556, 556, 278, 556, 556, 222, 222, 500, 222, 833,                // a-m
    556, 556, 556, 556, 333, 500, 278, 556, 500, 722, 500, 500, 500,                // n-z
    334, 260, 334, 584};                                                            // {|}~
const short kHelveticaBold[95] = {
    278, 333, 474, 556, 556, 889, 722, 238, 333, 333, 389, 584, 278, 333, 278, 278,
    556, 556, 556, 556, 556, 556, 556, 556, 556, 556,
    333, 333, 584, 584, 584, 611, 975,
    722, 722, 722, 722, 667, 611, 778, 722, 278, 556, 722, 611, 833,
    722, 778, 667, 778, 722, 667, 611, 722, 667, 944, 667, 667, 611,
    333, 278, 333, 584, 556, 333,
    556, 611, 556, 611, 556, 333, 611, 611, 278, 278, 556, 278, 889,
    611, 611, 611, 611, 389, 556, 333, 611, 556, 778, 556, 556, 500,
    389, 280, 389, 584};

std::string num(double v)
{
    char buf[32];
    std::snprintf(buf, sizeof buf, "%.2f", v);
    return buf;
}
} // namespace

void PdfDocument::newPage()
{
    pages_.emplace_back();
    current_ = static_cast<int>(pages_.size()) - 1;
}

void PdfDocument::selectPage(int index)
{
    if (index < 0 || index >= pageCount())
        throw std::out_of_range("PdfDocument: no such page");
    current_ = index;
}

std::string& PdfDocument::current()
{
    if (current_ < 0)
        newPage();
    return pages_[static_cast<std::size_t>(current_)];
}

std::string PdfDocument::toWinAnsi(const std::string& utf8)
{
    std::string out;
    for (std::size_t i = 0; i < utf8.size();)
    {
        const auto c = static_cast<unsigned char>(utf8[i]);
        unsigned int cp = 0;
        std::size_t len = 1;
        if (c < 0x80)
            cp = c;
        else if ((c & 0xE0) == 0xC0)
            cp = c & 0x1Fu, len = 2;
        else if ((c & 0xF0) == 0xE0)
            cp = c & 0x0Fu, len = 3;
        else if ((c & 0xF8) == 0xF0)
            cp = c & 0x07u, len = 4;
        else
            len = 0; // not UTF-8 at all

        bool valid = len > 0 && i + len <= utf8.size();
        for (std::size_t k = 1; valid && k < len; ++k)
        {
            const auto cc = static_cast<unsigned char>(utf8[i + k]);
            valid = (cc & 0xC0) == 0x80;
            cp = (cp << 6) | (cc & 0x3Fu);
        }
        if (!valid) // already a single-byte (Windows code page) character: keep it
        {
            out.push_back(static_cast<char>(c));
            ++i;
            continue;
        }
        i += len;

        if (cp < 0x80 || (cp >= 0xA0 && cp <= 0xFF))
            out.push_back(static_cast<char>(cp));
        else if (cp == 0x2013)
            out.push_back('\x96'); // en dash
        else if (cp == 0x2014)
            out.push_back('\x97'); // em dash
        else if (cp == 0x2018 || cp == 0x2019)
            out.push_back(cp == 0x2018 ? '\x91' : '\x92');
        else if (cp == 0x201C || cp == 0x201D)
            out.push_back(cp == 0x201C ? '\x93' : '\x94');
        else if (cp == 0x2022)
            out.push_back('\x95'); // bullet
        else if (cp == 0x20AC)
            out.push_back('\x80'); // euro
        else
            out.push_back('?');
    }
    return out;
}

std::string PdfDocument::escape(const std::string& winAnsi)
{
    std::string out;
    for (char ch : winAnsi)
    {
        if (ch == '(' || ch == ')' || ch == '\\')
            out.push_back('\\');
        if (ch == '\n' || ch == '\r' || ch == '\t')
            ch = ' ';
        out.push_back(ch);
    }
    return out;
}

double PdfDocument::textWidth(const std::string& s, double size, bool bold)
{
    const short* table = bold ? kHelveticaBold : kHelvetica;
    double units = 0;
    for (char ch : toWinAnsi(s))
    {
        const auto c = static_cast<unsigned char>(ch);
        units += (c >= 32 && c <= 126) ? table[c - 32] : 556;
    }
    return units * size / 1000.0;
}

std::string PdfDocument::fit(const std::string& s, double maxWidth, double size, bool bold)
{
    if (textWidth(s, size, bold) <= maxWidth)
        return s;
    std::string cut = s;
    while (!cut.empty() && textWidth(cut + "...", size, bold) > maxWidth)
        cut.pop_back();
    return cut + "...";
}

void PdfDocument::text(double x, double y, const std::string& s, double size, bool bold)
{
    current() += "BT /" + std::string(bold ? "F2 " : "F1 ") + num(size) + " Tf " + num(x) + " " + num(y) +
                 " Td (" + escape(toWinAnsi(s)) + ") Tj ET\n";
}

void PdfDocument::textRight(double rightX, double y, const std::string& s, double size, bool bold)
{
    text(rightX - textWidth(s, size, bold), y, s, size, bold);
}

void PdfDocument::textCenter(double centerX, double y, const std::string& s, double size, bool bold)
{
    text(centerX - textWidth(s, size, bold) / 2.0, y, s, size, bold);
}

void PdfDocument::line(double x1, double y1, double x2, double y2, double width)
{
    current() += num(width) + " w " + num(x1) + " " + num(y1) + " m " + num(x2) + " " + num(y2) + " l S\n";
}

void PdfDocument::fillRect(double x, double y, double w, double h, double gray)
{
    current() += num(gray) + " g " + num(x) + " " + num(y) + " " + num(w) + " " + num(h) + " re f 0 g\n";
}

void PdfDocument::save(const std::string& path) const
{
    // Object layout: 1 catalog, 2 page tree, 3-4 fonts, 5 info, then a
    // (page, content) pair for every page.
    std::string out = "%PDF-1.4\n%\xE2\xE3\xCF\xD3\n";
    std::vector<std::size_t> offsets;
    auto addObject = [&](const std::string& body) {
        offsets.push_back(out.size());
        out += std::to_string(offsets.size()) + " 0 obj\n" + body + "\nendobj\n";
    };

    const int n = static_cast<int>(pages_.empty() ? 1 : pages_.size());
    std::string kids;
    for (int i = 0; i < n; ++i)
        kids += std::to_string(6 + 2 * i) + " 0 R ";

    addObject("<< /Type /Catalog /Pages 2 0 R >>");
    addObject("<< /Type /Pages /Kids [" + kids + "] /Count " + std::to_string(n) + " >>");
    addObject("<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica /Encoding /WinAnsiEncoding >>");
    addObject("<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica-Bold /Encoding /WinAnsiEncoding >>");
    addObject("<< /Title (" + escape(toWinAnsi(title_)) + ") /Producer (UARMS) >>");

    for (int i = 0; i < n; ++i)
    {
        const std::string content = pages_.empty() ? std::string() : pages_[static_cast<std::size_t>(i)];
        addObject("<< /Type /Page /Parent 2 0 R /MediaBox [0 0 " + num(kPageWidth) + " " + num(kPageHeight) +
                  "] /Resources << /Font << /F1 3 0 R /F2 4 0 R >> >> /Contents " + std::to_string(7 + 2 * i) +
                  " 0 R >>");
        addObject("<< /Length " + std::to_string(content.size()) + " >>\nstream\n" + content + "endstream");
    }

    const std::size_t xref = out.size();
    out += "xref\n0 " + std::to_string(offsets.size() + 1) + "\n0000000000 65535 f \n";
    for (const auto off : offsets)
    {
        char buf[24];
        std::snprintf(buf, sizeof buf, "%010zu 00000 n \n", off);
        out += buf;
    }
    out += "trailer\n<< /Size " + std::to_string(offsets.size() + 1) + " /Root 1 0 R /Info 5 0 R >>\nstartxref\n" +
           std::to_string(xref) + "\n%%EOF\n";

    std::ofstream file(path, std::ios::binary);
    if (!file || !file.write(out.data(), static_cast<std::streamsize>(out.size())))
        throw std::runtime_error("Cannot write " + path);
}

} // namespace uarms
