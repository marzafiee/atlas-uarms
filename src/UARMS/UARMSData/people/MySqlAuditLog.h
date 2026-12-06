#pragma once
// IAuditLog for MySQL. Table: audit_log (rows are only ever added).
// Owner: Inez.

#include "../db/Database.h"
#include "people/IAuditLog.h"

namespace uarms {
namespace data {

class MySqlAuditLog : public IAuditLog {
  public:
    explicit MySqlAuditLog(Database& db) : db_(db) {}

    void record(int accountId, const std::string& action,
                const std::string& entityType, int entityId,
                const std::string& details) override;

  private:
    Database& db_;
};

} // namespace data
} // namespace uarms
