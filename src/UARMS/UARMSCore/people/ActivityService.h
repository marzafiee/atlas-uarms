#pragma once
// What the dashboards show from the audit log. Admins see everyone's
// latest activity; everyone sees their own recent sign-ins.

#include "../common/Session.h"
#include "IAuditReader.h"

#include <vector>

namespace uarms {

class ActivityService {
public:
    explicit ActivityService(IAuditReader& reader) : reader_(reader) {}

    // Admin only (ViewAuditLog).
    std::vector<AuditEntry> latest(const Session& session, int limit = 5);

    // The logged-in person's own sign-ins.
    std::vector<AuditEntry> mySignIns(const Session& session, int limit = 3);

private:
    IAuditReader& reader_;
};

} // namespace uarms
