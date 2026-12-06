#include "ActivityService.h"
#include "../common/AccessControl.h"
#include "../common/Exceptions.h"
#include "../common/Validation.h"

namespace uarms {

std::vector<AuditEntry> ActivityService::latest(const Session& session, int limit) {
    AccessControl::require(session, Permission::ViewAuditLog);
    return reader_.latest(limit);
}

std::vector<AuditEntry> ActivityService::history(const Session& session,
                                                 const std::string& text, int limit,
                                                 int offset) {
    AccessControl::require(session, Permission::ViewAuditLog);
    if (limit < 1) {
        limit = 1;
    }
    if (offset < 0) {
        offset = 0;
    }
    return reader_.search(validation::trim(text), limit, offset);
}

std::vector<AuditEntry> ActivityService::mySignIns(const Session& session, int limit) {
    if (session.personId == 0) {
        throw AccessDeniedError("Please log in first.");
    }
    return reader_.signInsFor(session.accountId, limit);
}

} // namespace uarms
