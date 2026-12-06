#pragma once
// Writes one row to audit_log for every important action.
// MySqlAuditLog (UARMSData) fills it in. Owner: Inez.
// Suzie and Favour: call record() after every create or update.
//   audit_.record(session.accountId, "CREATE", "course", newId, "CS313");

#include <string>

namespace uarms {

class IAuditLog {
  public:
    virtual ~IAuditLog() = default;

    // accountId 0 = unknown user (e.g. a failed login with a wrong
    // username). entityId 0 = none. Never put a password in details.
    virtual void record(int accountId, const std::string& action,
                        const std::string& entityType, int entityId,
                        const std::string& details) = 0;
};

} // namespace uarms
