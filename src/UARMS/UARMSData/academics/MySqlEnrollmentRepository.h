#pragma once
// IEnrollmentRepository for MySQL. Table: enrollments. Owner: Suzie.
//
// add() and update() lock the offering row (SELECT ... FOR UPDATE) and
// count the seats again inside the same transaction, so two students can
// never both take the last seat.

#include "../db/Repository.h"
#include "academics/IEnrollmentRepository.h"

namespace sql {
class PreparedStatement;
}

namespace uarms {
namespace data {

class MySqlEnrollmentRepository : public Repository<Enrollment>, public IEnrollmentRepository {
public:
    explicit MySqlEnrollmentRepository(Database& db) : Repository<Enrollment>(db) {}

    std::optional<Enrollment> findById(int enrollmentId) override;
    std::optional<Enrollment> find(int studentId, int offeringId) override;
    std::vector<Enrollment> forStudent(int studentId) override;
    std::vector<Enrollment> forOffering(int offeringId) override;
    int countFor(int offeringId) override;
    int add(Enrollment& enrollment) override;
    void update(const Enrollment& enrollment) override;

protected:
    Enrollment mapRow(sql::ResultSet& row) const override;

private:
    std::vector<Enrollment> list(sql::PreparedStatement& statement) const;
};

} // namespace data
} // namespace uarms
