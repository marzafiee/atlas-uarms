#include "MySqlAuditReader.h"

#include "../db/SqlHelpers.h"

namespace uarms {
namespace data {

namespace {

const char* const kSelect = "SELECT a.action, a.entity_type, a.entity_id, a.details, a.account_id, "
                            "DATE_FORMAT(a.created_at, '%Y-%m-%d %H:%i') AS created_at, "
                            "CONCAT(p.preferred_name, ' ', p.last_name) AS actor "
                            "FROM audit_log a "
                            "LEFT JOIN user_accounts u ON u.account_id = a.account_id "
                            "LEFT JOIN persons p ON p.person_id = u.person_id ";

std::vector<AuditEntry> readAll(sql::PreparedStatement& statement) {
    std::vector<AuditEntry> entries;
    auto rs = runQuery(statement);
    while (rs->next()) {
        AuditEntry e;
        e.action = getString(*rs, "action");
        e.entityType = getString(*rs, "entity_type");
        e.entityId = getInt(*rs, "entity_id");
        e.details = getString(*rs, "details");
        e.actorAccountId = getInt(*rs, "account_id");
        e.actorName = getString(*rs, "actor");
        e.when = getString(*rs, "created_at");
        entries.push_back(e);
    }
    return entries;
}

} // namespace

std::vector<AuditEntry> MySqlAuditReader::latest(int limit) {
    try {
        auto statement = prepare(db_, std::string(kSelect) + "ORDER BY a.log_id DESC LIMIT ?");
        statement->setInt(1, limit);
        return readAll(*statement);
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Reading the audit log");
    }
}

std::vector<AuditEntry> MySqlAuditReader::signInsFor(int accountId, int limit) {
    try {
        auto statement =
            prepare(db_, std::string(kSelect) +
                             "WHERE (a.account_id = ? AND a.action IN ('LOGIN_OK', 'LOGIN_FAIL', "
                             "'LOGIN_LOCKED', 'LOCKOUT', 'PASSWORD_CHANGE')) "
                             "OR (a.entity_type = 'user_account' AND a.entity_id = ? "
                             "AND a.action IN ('PASSWORD_RESET', 'UNLOCK')) "
                             "ORDER BY a.log_id DESC LIMIT ?");
        statement->setInt(1, accountId);
        statement->setInt(2, accountId);
        statement->setInt(3, limit);
        return readAll(*statement);
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Reading your sign-ins");
    }
}

} // namespace data
} // namespace uarms
