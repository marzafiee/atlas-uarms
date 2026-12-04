#include "ActivityService.h"
#include "../common/AccessControl.h"
#include "../common/Exceptions.h"

namespace uarms {

std::vector<AuditEntry> ActivityService::latest(const Session& session, int limit) {
    AccessControl::require(session, Permission::ViewAuditLog);
    return reader_.latest(limit);
}

std::vector<AuditEntry> ActivityService::mySignIns(const Session& session, int limit) {
    if (session.personId == 0) {
        throw AccessDeniedError("Please log in first.");
    }
    return reader_.signInsFor(session.accountId, limit);
}

} // namespace uarms
