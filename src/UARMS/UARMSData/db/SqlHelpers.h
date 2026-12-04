#pragma once
// Small helpers so every repository reads and writes MySQL the same way.
// Only include this in .cpp files inside UARMSData. Owner: Inez.

#include "Database.h"

#include <mysql/jdbc.h>

#include <cstdint>
#include <memory>
#include <string>

namespace uarms {
namespace data {

// db.connect() + prepareStatement, wrapped in a unique_ptr so it is
// always freed. Use ? for every value, never string concatenation.
std::unique_ptr<sql::PreparedStatement> prepare(Database& db,
                                                const std::string& query);
// Same, on a connection you already have. Use this inside a Transaction.
std::unique_ptr<sql::PreparedStatement> prepare(sql::Connection& connection,
                                                const std::string& query);

// Runs a SELECT. The unique_ptr frees the result for you.
std::unique_ptr<sql::ResultSet> runQuery(sql::PreparedStatement& statement);

// NULL-safe readers: NULL comes back as "", 0 or false.
std::string getString(sql::ResultSet& row, const std::string& column);
int getInt(sql::ResultSet& row, const std::string& column);
std::int64_t getInt64(sql::ResultSet& row, const std::string& column);
bool getBool(sql::ResultSet& row, const std::string& column);

// Writers that turn "empty" into NULL: "" for text, 0 for ids.
void setOptionalString(sql::PreparedStatement& statement, unsigned int index,
                       const std::string& value);
void setOptionalInt(sql::PreparedStatement& statement, unsigned int index,
                    int value);

// The id MySQL gave the last INSERT on this connection.
int lastInsertId(Database& db);

// Turns a MySQL error into one of our exceptions with a clear message,
// e.g. duplicate value (1062) -> ValidationError. Never returns.
// Use it in every repository:
//   } catch (const sql::SQLException& e) {
//       rethrowDb(e, "Saving the course");
//   }
[[noreturn]] void rethrowDb(const sql::SQLException& e,
                            const std::string& context);

// Groups several statements so they all save or none do.
//   Transaction tx(db_);
//   ... statements ...
//   tx.commit();      // if this line is not reached, everything is undone
class Transaction {
  public:
    explicit Transaction(Database& db);
    ~Transaction();
    void commit();

    Transaction(const Transaction&) = delete;
    Transaction& operator=(const Transaction&) = delete;

  private:
    sql::Connection& connection_;
    bool finished_ = false;
};

} // namespace data
} // namespace uarms
