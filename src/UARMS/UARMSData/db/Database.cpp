#include "Database.h"

#include "SqlHelpers.h"

#include <mysql/jdbc.h>

namespace uarms {
namespace data {

Database::Database(Config config) : config_(std::move(config)) {}

// Defined here, where sql::Connection is a complete type.
Database::~Database() = default;

sql::Connection& Database::connect() {
    try {
        if (connection_ && !connection_->isClosed() &&
            connection_->isValid()) {
            return *connection_;
        }
        sql::mysql::MySQL_Driver* driver =
            sql::mysql::get_mysql_driver_instance();
        connection_.reset(
            driver->connect(config_.url(), config_.user, config_.password));
        connection_->setSchema(config_.schema);
        connection_->setAutoCommit(true);
        return *connection_;
    } catch (const sql::SQLException& e) {
        connection_.reset();
        rethrowDb(e, "Connecting to MySQL at " + config_.url());
    }
}

std::string Database::serverVersion() {
    try {
        std::unique_ptr<sql::Statement> statement(connect().createStatement());
        std::unique_ptr<sql::ResultSet> rs(
            statement->executeQuery("SELECT VERSION() AS v"));
        return rs->next() ? getString(*rs, "v") : "unknown";
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Reading the MySQL version");
    }
}

} // namespace data
} // namespace uarms
