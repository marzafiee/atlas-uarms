#include "GraduationService.h"
#include "../common/AccessControl.h"

namespace uarms {

std::vector<GraduateRow> GraduationService::graduatingList(const Session& session) {
    AccessControl::require(session, Permission::ViewGraduatingList);
    return grades_.graduatingList();
}

} // namespace uarms
