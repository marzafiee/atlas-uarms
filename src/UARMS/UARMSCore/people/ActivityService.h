#pragma once
// What the screens show from the audit log. Admins see everyone's
// latest activity and the full Audit log screen; everyone sees their own
// recent sign-ins.

#include "../common/Session.h"
#include "IAuditReader.h"

#include <string>
#include <vector>

namespace uarms {

class ActivityService {
public:
    explicit ActivityService(IAuditReader& reader) : reader_(reader) {}

    // Admin only (ViewAuditLog).
    std::vector<AuditEntry> latest(const Session& session, int limit = 5);

    // Admin only (ViewAuditLog). One page of the whole audit log, newest
    // first, for the Audit log screen. text "" = every row; otherwise
    // rows whose action, record type, details or name contain it.
    std::vector<AuditEntry> history(const Session& session,
                                    const std::string& text, int limit = 25,
                                    int offset = 0);

    // The logged-in person's own sign-ins.
    std::vector<AuditEntry> mySignIns(const Session& session, int limit = 3);

private:
    IAuditReader& reader_;
};

} // namespace uarms
