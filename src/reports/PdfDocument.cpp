#include "reports/PdfDocument.h"

using namespace System;
using namespace System::IO;
using namespace System::Text;
using namespace System::Globalization;
using namespace System::Collections::Generic;

namespace UARMS
{
namespace
{
// Glyph widths (1/1000 em) for characters 32..126 from the standard Adobe
// metrics of Helvetica and Helvetica-Bold.
const short kHelvetica[95] = {
    278, 278, 355, 556, 556, 889, 667, 191, 333, 333, 389, 584, 278, 333, 278, 278, 556, 556, 556, 556,
    556, 556, 556, 556, 556, 556, 278, 278, 584, 584, 584, 556, 1015, 667, 667, 722, 722, 667, 611, 778,
    722, 278, 500, 667, 556, 833, 722, 778, 667, 778, 722, 667, 611, 722, 667, 944, 667, 667, 611, 278,
    278, 278, 469, 556, 333, 556, 556, 500, 556, 556, 278, 556, 556, 222, 222, 500, 222, 833, 556, 556,
    556, 556, 333, 500, 278, 556, 500, 722, 500, 500, 500, 334, 260, 334, 584};
const short kHelveticaBold[95] = {
    278, 333, 474, 556, 556, 889, 722, 238, 333, 333, 389, 584, 278, 333, 278, 278, 556, 556, 556, 556,
    556, 556, 556, 556, 556, 556, 333, 333, 584, 584, 584, 611, 975, 722, 722, 722, 722, 667, 611, 778,
    722, 278, 556, 722, 611, 833, 722, 778, 667, 778, 722, 667, 611, 722, 667, 944, 667, 667, 611, 333,
    278, 333, 584, 556, 333, 556, 611, 556, 611, 556, 333, 611, 611, 278, 278, 556, 278, 889, 611, 611,
    611, 611, 389, 556, 333, 611, 556, 778, 556, 556, 500, 389, 280, 389, 584};
} // namespace

PdfDocument::PdfDocument(String^ t) : title(t), currentPage(-1)
{
    pages = gcnew List<StringBuilder^>();
}

void PdfDocument::newPage()
{
    pages->Add(gcnew StringBuilder());
    currentPage = pages->Count - 1;
}

void PdfDocument::selectPage(int index)
{
    if (index < 0 || index >= pages->Count)
        throw gcnew ArgumentOutOfRangeException("index");
    currentPage = index;
}

StringBuilder^ PdfDocument::current()
{
    if (currentPage < 0)
        newPage();
    return pages[currentPage];
}

String^ PdfDocument::num(double v)
{
    return v.ToString("0.00", CultureInfo::InvariantCulture);
}

String^ PdfDocument::escape(String^ s)
{
    auto out = gcnew StringBuilder();
    for each (wchar_t c in (s == nullptr ? "" : s))
    {
        if (c == L'(' || c == L')' || c == L'\\')
            out->Append(L'\\');
        out->Append((c == L'\n' || c == L'\r' || c == L'\t') ? L' ' : c);
    }
    return out->ToString();
}

double PdfDocument::textWidth(String^ s, double size, bool bold)
{
    const short* table = bold ? kHelveticaBold : kHelvetica;
    double units = 0;
    for each (wchar_t c in (s == nullptr ? "" : s))
        units += (c >= 32 && c <= 126) ? table[c - 32] : 556;
    return units * size / 1000.0;
}

String^ PdfDocument::fit(String^ s, double maxWidth, double size, bool bold)
{
    if (s == nullptr || textWidth(s, size, bold) <= maxWidth)
        return s;
    String^ cut = s;
    while (cut->Length > 0 && textWidth(cut + "...", size, bold) > maxWidth)
        cut = cut->Substring(0, cut->Length - 1);
    return cut + "...";
}

void PdfDocument::text(double x, double y, String^ s, double size, bool bold)
{
    current()->Append("BT /" + (bold ? "F2 " : "F1 ") + num(size) + " Tf " + num(x) + " " + num(y) + " Td (" +
                      escape(s) + ") Tj ET\n");
}

void PdfDocument::textRight(double rightX, double y, String^ s, double size, bool bold)
{
    text(rightX - textWidth(s, size, bold), y, s, size, bold);
}

void PdfDocument::textCenter(double centerX, double y, String^ s, double size, bool bold)
{
    text(centerX - textWidth(s, size, bold) / 2.0, y, s, size, bold);
}

void PdfDocument::line(double x1, double y1, double x2, double y2, double width)
{
    current()->Append(num(width) + " w " + num(x1) + " " + num(y1) + " m " + num(x2) + " " + num(y2) + " l S\n");
}

void PdfDocument::fillRect(double x, double y, double w, double h, double gray)
{
    current()->Append(num(gray) + " g " + num(x) + " " + num(y) + " " + num(w) + " " + num(h) + " re f 0 g\n");
}

void PdfDocument::save(String^ path)
{
    // Objects: 1 catalog, 2 page tree, 3-4 fonts, 5 info, then (page, content) per page.
    Encoding^ ansi = Encoding::GetEncoding(1252); // WinAnsiEncoding of the standard fonts
    auto stream = gcnew MemoryStream();
    auto offsets = gcnew List<long long>();

    int n = pages->Count == 0 ? 1 : pages->Count;
    auto kids = gcnew StringBuilder();
    for (int i = 0; i < n; ++i)
        kids->Append((6 + 2 * i).ToString() + " 0 R ");

    auto objects = gcnew List<String^>();
    objects->Add("<< /Type /Catalog /Pages 2 0 R >>");
    objects->Add("<< /Type /Pages /Kids [" + kids->ToString() + "] /Count " + n.ToString() + " >>");
    objects->Add("<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica /Encoding /WinAnsiEncoding >>");
    objects->Add("<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica-Bold /Encoding /WinAnsiEncoding >>");
    objects->Add("<< /Title (" + escape(title) + ") /Producer (UARMS) >>");
    for (int i = 0; i < n; ++i)
    {
        String^ content = pages->Count == 0 ? "" : pages[i]->ToString();
        objects->Add("<< /Type /Page /Parent 2 0 R /MediaBox [0 0 " + num(PageWidth) + " " + num(PageHeight) +
                     "] /Resources << /Font << /F1 3 0 R /F2 4 0 R >> >> /Contents " + (7 + 2 * i).ToString() +
                     " 0 R >>");
        objects->Add("<< /Length " + ansi->GetByteCount(content).ToString() + " >>\nstream\n" + content + "endstream");
    }

    // The binary comment line (bytes above 127) tells tools the file is binary.
    String^ binaryMarker = gcnew String(gcnew array<wchar_t>{0xE2, 0xE3, 0xCF, 0xD3});
    array<Byte>^ header = ansi->GetBytes("%PDF-1.4\n%" + binaryMarker + "\n");
    stream->Write(header, 0, header->Length);
    for (int i = 0; i < objects->Count; ++i)
    {
        offsets->Add(stream->Position);
        array<Byte>^ bytes = ansi->GetBytes((i + 1).ToString() + " 0 obj\n" + objects[i] + "\nendobj\n");
        stream->Write(bytes, 0, bytes->Length);
    }
    long long xref = stream->Position;
    auto tail = gcnew StringBuilder();
    tail->Append("xref\n0 " + (objects->Count + 1).ToString() + "\n0000000000 65535 f \n");
    for each (long long off in offsets)
        tail->Append(off.ToString("D10") + " 00000 n \n");
    tail->Append("trailer\n<< /Size " + (objects->Count + 1).ToString() + " /Root 1 0 R /Info 5 0 R >>\nstartxref\n" +
                 xref.ToString() + "\n%%EOF\n");
    array<Byte>^ end = ansi->GetBytes(tail->ToString());
    stream->Write(end, 0, end->Length);

    String^ folder = Path::GetDirectoryName(Path::GetFullPath(path));
    if (!String::IsNullOrEmpty(folder))
        Directory::CreateDirectory(folder);
    File::WriteAllBytes(path, stream->ToArray());
}
} // namespace UARMS
