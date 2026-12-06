#include "MySqlEnrollmentRepository.h"

#include "../db/SqlHelpers.h"
#include "common/Exceptions.h"

namespace uarms {
namespace data {

namespace {

const char* const kSelect = "SELECT enrollment_id, student_id, offering_id, status, "
                            "DATE_FORMAT(enrolled_at, '%Y-%m-%d %H:%i') AS enrolled_at "
                            "FROM enrollments ";

// Must run inside a Transaction. Locks the offering row until the
// transaction ends, then checks there is a free seat. exceptEnrollmentId
// leaves one row out of the count (the one being switched back on).
void requireFreeSeat(sql::Connection& connection, int offeringId, int exceptEnrollmentId) {
    auto lock = prepare(connection,
                        "SELECT capacity FROM course_offerings WHERE offering_id = ? FOR UPDATE");
    lock->setInt(1, offeringId);
    auto offering = runQuery(*lock);
    if (!offering->next()) {
        throw NotFoundError("This course is not offered.");
    }
    const int capacity = offering->getInt("capacity");

    auto count = prepare(connection, "SELECT COUNT(*) AS enrolled FROM enrollments "
                                     "WHERE offering_id = ? AND status = 'ENROLLED' "
                                     "AND enrollment_id <> ?");
    count->setInt(1, offeringId);
    count->setInt(2, exceptEnrollmentId);
    auto rs = runQuery(*count);
    rs->next();
    if (rs->getInt("enrolled") >= capacity) {
        throw ValidationError("This course is full.");
    }
}

} // namespace

Enrollment MySqlEnrollmentRepository::mapRow(sql::ResultSet& row) const {
    return Enrollment(
        getInt(row, "enrollment_id"), getInt(row, "student_id"), getInt(row, "offering_id"),
        enrollmentStatusFromString(getString(row, "status")), getString(row, "enrolled_at"));
}

std::vector<Enrollment> MySqlEnrollmentRepository::list(sql::PreparedStatement& statement) const {
    std::vector<Enrollment> enrollments;
    auto rs = runQuery(statement);
    while (rs->next()) {
        enrollments.push_back(mapRow(*rs));
    }
    return enrollments;
}

std::optional<Enrollment> MySqlEnrollmentRepository::findById(int enrollmentId) {
    try {
        auto statement = prepare(db_, std::string(kSelect) + "WHERE enrollment_id = ?");
        statement->setInt(1, enrollmentId);
        auto rs = runQuery(*statement);
        if (!rs->next()) {
            return std::nullopt;
        }
        return mapRow(*rs);
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Loading the registration");
    }
}

std::optional<Enrollment> MySqlEnrollmentRepository::find(int studentId, int offeringId) {
    try {
        auto statement =
            prepare(db_, std::string(kSelect) + "WHERE student_id = ? AND offering_id = ?");
        statement->setInt(1, studentId);
        statement->setInt(2, offeringId);
        auto rs = runQuery(*statement);
        if (!rs->next()) {
            return std::nullopt;
        }
        return mapRow(*rs);
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Loading the registration");
    }
}

std::vector<Enrollment> MySqlEnrollmentRepository::forStudent(int studentId) {
    try {
        auto statement =
            prepare(db_, std::string(kSelect) + "WHERE student_id = ? ORDER BY enrolled_at");
        statement->setInt(1, studentId);
        return list(*statement);
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Listing registrations");
    }
}

std::vector<Enrollment> MySqlEnrollmentRepository::forOffering(int offeringId) {
    try {
        auto statement =
            prepare(db_, std::string(kSelect) + "WHERE offering_id = ? AND status = 'ENROLLED' "
                                                "ORDER BY enrolled_at");
        statement->setInt(1, offeringId);
        return list(*statement);
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Loading the class list");
    }
}

int MySqlEnrollmentRepository::countFor(int offeringId) {
    try {
        auto statement = prepare(db_, "SELECT COUNT(*) AS enrolled FROM enrollments "
                                      "WHERE offering_id = ? AND status = 'ENROLLED'");
        statement->setInt(1, offeringId);
        auto rs = runQuery(*statement);
        rs->next();
        return rs->getInt("enrolled");
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Counting registrations");
    }
}

int MySqlEnrollmentRepository::add(Enrollment& enrollment) {
    try {
        sql::Connection& connection = db_.connect();
        Transaction transaction(db_);
        requireFreeSeat(connection, enrollment.offeringId(), 0);

        auto insert = prepare(connection, "INSERT INTO enrollments (student_id, offering_id, "
                                          "status) VALUES (?, ?, ?)");
        insert->setInt(1, enrollment.studentId());
        insert->setInt(2, enrollment.offeringId());
        insert->setString(3, toString(enrollment.status()));
        insert->executeUpdate();
        const int id = lastInsertId(db_);

        transaction.commit();
        enrollment.setEnrollmentId(id);
        return id;
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Saving the registration");
    }
}

void MySqlEnrollmentRepository::update(const Enrollment& enrollment) {
    try {
        sql::Connection& connection = db_.connect();
        Transaction transaction(db_);
        if (enrollment.isEnrolled()) {
            // Coming back after a drop takes a seat again.
            requireFreeSeat(connection, enrollment.offeringId(), enrollment.enrollmentId());
        }
        auto update =
            prepare(connection, "UPDATE enrollments SET status = ? WHERE enrollment_id = ?");
        update->setString(1, toString(enrollment.status()));
        update->setInt(2, enrollment.enrollmentId());
        update->executeUpdate();
        transaction.commit();
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Updating the registration");
    }
}

} // namespace data
} // namespace uarms
