#pragma once
// The one place that decides who may do what.
//
// Use it as the FIRST line of every service method:
//   AccessControl::require(session, Permission::ManageAcademics);
// For "own data, or an admin":
//   AccessControl::requireSelfOr(session, studentId, Permission::ViewAnyTranscript);
// Owner: Inez.

#include "Permission.h"
#include "Role.h"
#include "Session.h"

namespace uarms {

class AccessControl {
  public:
    // true if this role has this permission.
    static bool can(Role role, Permission permission);

    // Throws AccessDeniedError if the session's role lacks the permission.
    static void require(const Session& session, Permission permission);

    // Passes if the data belongs to the logged-in person (personId is
    // their own), otherwise needs the permission.
    static void requireSelfOr(const Session& session, int personId,
                              Permission permission);
};

} // namespace uarms
