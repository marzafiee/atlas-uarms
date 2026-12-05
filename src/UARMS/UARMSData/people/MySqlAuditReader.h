#pragma once
// IAuditReader for MySQL. Table: audit_log (+ user_accounts, persons for
// the name of whoever did it).

#include "../db/Database.h"
#include "people/IAuditReader.h"

namespace uarms {
namespace data {

class MySqlAuditReader : public IAuditReader {
public:
    explicit MySqlAuditReader(Database& db) : db_(db) {}

    std::vector<AuditEntry> latest(int limit) override;
    std::vector<AuditEntry> signInsFor(int accountId, int limit) override;
    std::vector<AuditEntry> search(const std::string& text, int limit,
                                   int offset) override;

private:
    Database& db_;
};

} // namespace data
} // namespace uarms
