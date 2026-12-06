#pragma once
// ISemesterRepository for MySQL. Table: semesters. Owner: Suzie.

#include "../db/Repository.h"
#include "academics/ISemesterRepository.h"

namespace uarms {
namespace data {

class MySqlSemesterRepository : public Repository<Semester>, public ISemesterRepository {
public:
    explicit MySqlSemesterRepository(Database& db) : Repository<Semester>(db) {}

    std::optional<Semester> findById(int semesterId) override;
    std::optional<Semester> findByName(const std::string& name) override;
    std::optional<Semester> findCurrent() override;
    std::vector<Semester> findAll(bool activeOnly = true) override;
    int add(Semester& semester) override;
    void update(const Semester& semester) override;
    void setCurrent(int semesterId) override;

protected:
    Semester mapRow(sql::ResultSet& row) const override;

private:
    std::optional<Semester> findOne(const std::string& where, const std::string& value);
};

} // namespace data
} // namespace uarms
