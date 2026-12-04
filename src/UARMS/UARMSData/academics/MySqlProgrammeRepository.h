#pragma once
// IProgrammeRepository for MySQL. Table: programmes. Owner: Suzie.

#include "../db/Repository.h"
#include "academics/IProgrammeRepository.h"

namespace uarms {
namespace data {

class MySqlProgrammeRepository : public Repository<Programme>, public IProgrammeRepository {
public:
    explicit MySqlProgrammeRepository(Database& db) : Repository<Programme>(db) {}

    std::optional<Programme> findById(int programmeId) override;
    std::optional<Programme> findByCode(const std::string& code) override;
    std::vector<Programme> findAll(bool activeOnly = true) override;
    std::vector<Programme> forDepartment(int departmentId) override;
    int add(Programme& programme) override;
    void update(const Programme& programme) override;

protected:
    Programme mapRow(sql::ResultSet& row) const override;
};

} // namespace data
} // namespace uarms
