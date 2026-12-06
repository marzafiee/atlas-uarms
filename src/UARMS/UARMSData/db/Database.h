#pragma once
// Owns the one MySQL connection the app uses.
// Repositories call db_.connect() to get it. Owner: Inez.
//
// This header does NOT include the MySQL headers (only a forward
// declaration), so the CLI and the GUI can include AppServices.h safely.

#include "Config.h"

#include <memory>
#include <string>

namespace sql {
class Connection;
}

namespace uarms {
namespace data {

class Database {
  public:
    explicit Database(Config config);
    ~Database();

    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    // Connects the first time, and again if the connection dropped.
    // Throws DatabaseError if MySQL cannot be reached.
    sql::Connection& connect();

    // e.g. "8.4.3". Handy for the System info screen.
    std::string serverVersion();

    const Config& config() const { return config_; }

  private:
    Config config_;
    std::unique_ptr<sql::Connection> connection_;
};

} // namespace data
} // namespace uarms
