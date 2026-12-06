#pragma once
// IOfferingRepository for MySQL. Table: course_offerings. Owner: Suzie.

#include "../db/Repository.h"
#include "academics/IOfferingRepository.h"

namespace sql {
class PreparedStatement;
}

namespace uarms {
namespace data {

class MySqlOfferingRepository : public Repository<CourseOffering>, public IOfferingRepository {
public:
    explicit MySqlOfferingRepository(Database& db) : Repository<CourseOffering>(db) {}

    std::optional<CourseOffering> findById(int offeringId) override;
    std::optional<CourseOffering> find(int courseId, int semesterId) override;
    std::vector<CourseOffering> forSemester(int semesterId) override;
    std::vector<CourseOffering> forLecturer(int lecturerId, int semesterId) override;
    int add(CourseOffering& offering) override;
    void update(const CourseOffering& offering) override;

protected:
    CourseOffering mapRow(sql::ResultSet& row) const override;

private:
    std::vector<CourseOffering> list(sql::PreparedStatement& statement) const;
};

} // namespace data
} // namespace uarms
