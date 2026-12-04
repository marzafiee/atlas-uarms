#pragma once
// Reads rows back from audit_log, for the dashboards ("Latest activity"
// and "Your recent sign-ins"). Writing stays in IAuditLog.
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
};

class IAuditReader {
public:
    virtual ~IAuditReader() = default;

    // The newest rows first.
    virtual std::vector<AuditEntry> latest(int limit) = 0;

    // Sign-in events for one account, newest first: its own sign-ins and
    // password changes, and an admin unlocking or resetting it.
    virtual std::vector<AuditEntry> signInsFor(int accountId, int limit) = 0;
};

} // namespace uarms
