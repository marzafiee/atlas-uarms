#pragma once
// Reads rows back from audit_log, for the dashboards ("Latest activity"
// and "Your recent sign-ins") and the Audit log screen. Writing stays in
// IAuditLog.
// MySqlAuditReader (UARMSData) fills it in.

#include <string>
#include <vector>

namespace uarms {

// One audit_log row, with the name of whoever did it.
struct AuditEntry {
    std::string action;     // LOGIN_OK, CREATE, REGISTER...
    std::string entityType; // student, course, user_account...
    int entityId = 0;
    std::string details;
    std::string actorName; // "Ama Mensah", or "" for an unknown user
    int actorAccountId = 0;
    std::string when; // "YYYY-MM-DD HH:MM"
    int logId = 0;    // audit_log.log_id, so a screen can tell rows apart
};

class IAuditReader {
public:
    virtual ~IAuditReader() = default;

    // The newest rows first.
    virtual std::vector<AuditEntry> latest(int limit) = 0;

    // Sign-in events for one account, newest first: its own sign-ins and
    // password changes, and an admin unlocking or resetting it.
    virtual std::vector<AuditEntry> signInsFor(int accountId, int limit) = 0;

    // One page of the audit log, newest first, for the Audit log screen.
    // text "" = every row. Otherwise only rows whose action, record type,
    // details or person's name contain text.
    // MySqlAuditReader does this with one SQL query. The simple version
    // below works from latest(), so test fakes need nothing new.
    virtual std::vector<AuditEntry> search(const std::string& text, int limit,
                                           int offset) {
        std::vector<AuditEntry> page;
        int matches = 0;
        for (const AuditEntry& e : latest(100000)) {
            bool hit = text.empty() || e.action.find(text) != std::string::npos ||
                       e.entityType.find(text) != std::string::npos ||
                       e.details.find(text) != std::string::npos ||
                       e.actorName.find(text) != std::string::npos;
            if (!hit) {
                continue;
            }
            if (matches >= offset && static_cast<int>(page.size()) < limit) {
                page.push_back(e);
            }
            ++matches;
        }
        return page;
    }
};

} // namespace uarms
