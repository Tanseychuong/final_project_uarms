#pragma once
// =============================================================================
// Small value classes owned by the Person hierarchy (Figure 4, composition):
//   Person 1 --<> 1 Address,  Student 1 --<> 1 Guardian,
//   Faculty 1 --<> 1..* Qualification.
// =============================================================================

namespace UARMS
{
public ref class Address
{
  public:
    property System::String^ Street;
    property System::String^ City;
    property System::String^ Region;
    property System::String^ Country;

    /// "Street, City, Region, Country" (empty parts are skipped).
    System::String^ toString()
    {
        auto parts = gcnew System::Collections::Generic::List<System::String^>();
        for each (System::String^ p in gcnew array<System::String^>{Street, City, Region, Country})
            if (!System::String::IsNullOrWhiteSpace(p))
                parts->Add(p->Trim());
        return System::String::Join(", ", parts);
    }
    virtual System::String^ ToString() override { return toString(); }
};

public ref class Guardian
{
  public:
    property System::String^ FullName;
    property System::String^ Relationship;
    property System::String^ Phone;
    property System::String^ Email;
    property System::String^ Occupation;

    System::String^ toString()
    {
        if (System::String::IsNullOrWhiteSpace(FullName))
            return "(none recorded)";
        System::String^ s = FullName;
        if (!System::String::IsNullOrWhiteSpace(Relationship))
            s += " (" + Relationship + ")";
        if (!System::String::IsNullOrWhiteSpace(Phone))
            s += ", " + Phone;
        if (!System::String::IsNullOrWhiteSpace(Email))
            s += ", " + Email;
        if (!System::String::IsNullOrWhiteSpace(Occupation))
            s += ", " + Occupation;
        return s;
    }
    virtual System::String^ ToString() override { return toString(); }
};

public ref class Qualification
{
  public:
    property int QualificationId;
    property System::String^ Degree;
    property System::String^ Institution;
    property int YearAwarded; ///< 0 = not recorded

    System::String^ toString()
    {
        System::String^ s = Degree + ", " + Institution;
        if (YearAwarded > 0)
            s += " (" + YearAwarded.ToString() + ")";
        return s;
    }
    virtual System::String^ ToString() override { return toString(); }
};
} // namespace UARMS
