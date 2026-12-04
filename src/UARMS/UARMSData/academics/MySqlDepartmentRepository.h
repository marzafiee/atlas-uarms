#pragma once
// IDepartmentRepository for MySQL. Table: departments. Owner: Suzie.

#include "../db/Repository.h"
#include "academics/IDepartmentRepository.h"

namespace uarms {
namespace data {

class MySqlDepartmentRepository : public Repository<Department>, public IDepartmentRepository {
public:
    explicit MySqlDepartmentRepository(Database& db) : Repository<Department>(db) {}

    std::optional<Department> findById(int departmentId) override;
    std::optional<Department> findByCode(const std::string& code) override;
    std::vector<Department> findAll(bool activeOnly = true) override;
    int add(Department& department) override;
    void update(const Department& department) override;

protected:
    Department mapRow(sql::ResultSet& row) const override;
};

} // namespace data
} // namespace uarms
