#include "MySqlAuditLog.h"

#include "../db/SqlHelpers.h"

namespace uarms {
namespace data {

void MySqlAuditLog::record(int accountId, const std::string& action,
                           const std::string& entityType, int entityId,
                           const std::string& details) {
    try {
        auto insert = prepare(
            db_, "INSERT INTO audit_log (account_id, action, entity_type, "
                 "entity_id, details) VALUES (?, ?, ?, ?, ?)");
        setOptionalInt(*insert, 1, accountId);
        insert->setString(2, action.substr(0, 30));
        setOptionalString(*insert, 3, entityType.substr(0, 40));
        setOptionalInt(*insert, 4, entityId);
        setOptionalString(*insert, 5, details.substr(0, 255));
        insert->executeUpdate();
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Writing the audit log");
    }
}

} // namespace data
} // namespace uarms
