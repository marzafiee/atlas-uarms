#pragma once
// Base class for every MySQL repository (one per table).
//
// How to make your own (Suzie, Favour):
//   class MySqlCourseRepository : public Repository<Course>,
//                                 public ICourseRepository {
//     public:
//       explicit MySqlCourseRepository(Database& db)
//           : Repository<Course>(db) {}
//       std::optional<Course> findByCode(const std::string& code) override;
//     protected:
//       Course mapRow(sql::ResultSet& row) const override;
//   };
// In the .cpp file, include "../db/SqlHelpers.h" for prepare(),
// getString(), Transaction and rethrowDb().
// MySqlStudentRepository.cpp is a full example. Owner: Inez.

#include "Database.h"

namespace sql {
class ResultSet;
}

namespace uarms {
namespace data {

template <typename T> class Repository {
  public:
    explicit Repository(Database& db) : db_(db) {}
    virtual ~Repository() = default;

  protected:
    // Turns the current row of a SELECT into one object.
    virtual T mapRow(sql::ResultSet& row) const = 0;

    Database& db_;
};

} // namespace data
} // namespace uarms
