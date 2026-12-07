#pragma once
// =============================================================================
// IRepository<T> (Figure 6, <<interface>>): the CRUD contract every
// repository implements. The forms and domain classes work against this
// interface; only the repositories know the SQL.
// =============================================================================

namespace UARMS
{
generic <typename T>
public interface class IRepository
{
    /// Inserts the item and returns its new id.
    int create(T item);
    /// The item with this id, or nullptr if there is none.
    T getById(int id);
    System::Collections::Generic::List<T>^ getAll();
    void update(T item);
    void remove(int id);
};
} // namespace UARMS
