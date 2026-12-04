#pragma once
/**
 * @file Repository.h
 * @brief Generic CRUD interface every table repository implements.
 *
 * Pattern for the team: for each entity (Student, Course, Grade, ...) write
 *   class XRepository : public Repository<X>
 * and implement the five methods with SQL via Database. See DepartmentRepository
 * for a complete worked example.
 */
#include "db/Database.h"

#include <optional>
#include <vector>

namespace uarms
{

template <typename T>
class Repository
{
  public:
    explicit Repository(Database& db) : db_(db) {}
    virtual ~Repository() = default;

    virtual unsigned int create(const T& item) = 0;          ///< returns new id
    virtual std::optional<T> findById(unsigned int id) = 0;  ///< Read one
    virtual std::vector<T> findAll() = 0;                    ///< Read many
    virtual bool update(const T& item) = 0;                  ///< true if a row changed
    virtual bool remove(unsigned int id) = 0;                ///< true if a row was deleted

  protected:
    Database& db_;
};

} // namespace uarms
