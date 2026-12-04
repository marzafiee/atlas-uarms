#pragma once
// IFacultyRepository for MySQL. Tables: persons + faculty. Owner: Inez.

#include "../db/Repository.h"
#include "people/IFacultyRepository.h"

namespace uarms {
namespace data {

class MySqlFacultyRepository : public Repository<Faculty>,
                               public IFacultyRepository {
  public:
    explicit MySqlFacultyRepository(Database& db) : Repository<Faculty>(db) {}

    std::optional<Faculty> findById(int personId) override;
    std::optional<Faculty>
    findByStaffNumber(const std::string& staffNumber) override;
    std::vector<Faculty> search(const std::string& text, int limit,
                                int offset) override;
    int add(Faculty& faculty) override;
    void update(const Faculty& faculty) override;

  protected:
    Faculty mapRow(sql::ResultSet& row) const override;
};

} // namespace data
} // namespace uarms
