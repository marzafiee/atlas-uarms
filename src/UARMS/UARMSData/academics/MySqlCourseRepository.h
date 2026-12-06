#pragma once
// ICourseRepository for MySQL. Table: courses. Owner: Suzie.

#include "../db/Repository.h"
#include "academics/ICourseRepository.h"

namespace uarms {
namespace data {

class MySqlCourseRepository : public Repository<Course>, public ICourseRepository {
public:
    explicit MySqlCourseRepository(Database& db) : Repository<Course>(db) {}

    std::optional<Course> findById(int courseId) override;
    std::optional<Course> findByCode(const std::string& code) override;
    std::vector<Course> findAll(bool activeOnly = true) override;
    std::vector<Course> forDepartment(int departmentId) override;
    int add(Course& course) override;
    void update(const Course& course) override;

protected:
    Course mapRow(sql::ResultSet& row) const override;
};

} // namespace data
} // namespace uarms
