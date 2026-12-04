#include "SqlHelpers.h"

#include "common/Exceptions.h"

namespace uarms {
namespace data {

std::unique_ptr<sql::PreparedStatement> prepare(Database& db,
                                                const std::string& query) {
    return std::unique_ptr<sql::PreparedStatement>(
        db.connect().prepareStatement(query));
}

std::unique_ptr<sql::PreparedStatement> prepare(sql::Connection& connection,
                                                const std::string& query) {
    return std::unique_ptr<sql::PreparedStatement>(
        connection.prepareStatement(query));
}

std::unique_ptr<sql::ResultSet> runQuery(sql::PreparedStatement& statement) {
    return std::unique_ptr<sql::ResultSet>(statement.executeQuery());
}

std::string getString(sql::ResultSet& row, const std::string& column) {
    if (row.isNull(column)) {
        return "";
    }
    return row.getString(column).asStdString();
}

int getInt(sql::ResultSet& row, const std::string& column) {
    return row.isNull(column) ? 0 : row.getInt(column);
}

std::int64_t getInt64(sql::ResultSet& row, const std::string& column) {
    return row.isNull(column) ? 0 : row.getInt64(column);
}

bool getBool(sql::ResultSet& row, const std::string& column) {
    return row.isNull(column) ? false : row.getInt(column) != 0;
}

void setOptionalString(sql::PreparedStatement& statement, unsigned int index,
                       const std::string& value) {
    if (value.empty()) {
        statement.setNull(index, sql::DataType::VARCHAR);
    } else {
        statement.setString(index, value);
    }
}

void setOptionalInt(sql::PreparedStatement& statement, unsigned int index,
                    int value) {
    if (value == 0) {
        statement.setNull(index, sql::DataType::INTEGER);
    } else {
        statement.setInt(index, value);
    }
}

int lastInsertId(Database& db) {
    std::unique_ptr<sql::Statement> statement(db.connect().createStatement());
    std::unique_ptr<sql::ResultSet> rs(
        statement->executeQuery("SELECT LAST_INSERT_ID() AS id"));
    if (!rs->next()) {
        throw DatabaseError("MySQL did not return the new id.");
    }
    return static_cast<int>(rs->getInt64("id"));
}

void rethrowDb(const sql::SQLException& e, const std::string& context) {
    const int code = e.getErrorCode();
    const std::string detail = e.what();
    switch (code) {
    case 1062: // duplicate value in a UNIQUE column
        throw ValidationError(context + ": that value is already used (" +
                              detail + ").");
    case 1452: // foreign key points to a row that does not exist
        throw ValidationError(context + ": a linked record does not exist "
                                        "(check the programme, department "
                                        "or other id).");
    case 1451: // row is used by another table
        throw ValidationError(context + ": other records still use this "
                                        "one.");
    case 3819: // CHECK constraint failed
        throw ValidationError(context + ": a value breaks a database rule (" +
                              detail + ").");
    case 1644: // SIGNAL from one of our triggers: the message is for users
        throw ValidationError(detail);
    case 1406:
        throw ValidationError(context + ": a value is too long.");
    case 1048:
        throw ValidationError(context + ": a required value is missing.");
    case 1292:
    case 1366:
        throw ValidationError(context + ": a value has the wrong format (" +
                              detail + ").");
    case 1142:
    case 1143:
        throw DatabaseError(context + ": the uarms_app MySQL account is not "
                                      "allowed to do this.",
                            code);
    case 1045:
        throw DatabaseError("MySQL rejected the user or password in db.ini.",
                            code);
    case 1049:
        throw DatabaseError("The database in db.ini does not exist. Run the "
                            "SQL files in database/ first.",
                            code);
    case 2002:
    case 2003:
    case 2006:
    case 2013:
        throw DatabaseError("Cannot reach MySQL. Is the MySQL service "
                            "running? (" +
                                detail + ")",
                            code);
    default:
        throw DatabaseError(context + " failed (MySQL error " +
                                std::to_string(code) + ": " + detail + ").",
                            code);
    }
}

Transaction::Transaction(Database& db) : connection_(db.connect()) {
    connection_.setAutoCommit(false);
}

Transaction::~Transaction() {
    if (finished_) {
        return;
    }
    try {
        connection_.rollback();
        connection_.setAutoCommit(true);
    } catch (...) {
        // A destructor must never throw.
    }
}

void Transaction::commit() {
    connection_.commit();
    connection_.setAutoCommit(true);
    finished_ = true;
}

} // namespace data
} // namespace uarms
