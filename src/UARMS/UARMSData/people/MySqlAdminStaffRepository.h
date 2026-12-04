#pragma once
// IAdminStaffRepository for MySQL. Tables: persons + admin_staff.
// Owner: Inez.

#include "../db/Repository.h"
#include "people/IAdminStaffRepository.h"

namespace uarms {
namespace data {

class MySqlAdminStaffRepository : public Repository<AdminStaff>,
                                  public IAdminStaffRepository {
  public:
    explicit MySqlAdminStaffRepository(Database& db)
        : Repository<AdminStaff>(db) {}

    std::optional<AdminStaff> findById(int personId) override;
    std::optional<AdminStaff>
    findByStaffNumber(const std::string& staffNumber) override;
    std::vector<AdminStaff> search(const std::string& text, int limit,
                                   int offset) override;
    int add(AdminStaff& staff) override;
    void update(const AdminStaff& staff) override;

  protected:
    AdminStaff mapRow(sql::ResultSet& row) const override;
};

} // namespace data
} // namespace uarms
