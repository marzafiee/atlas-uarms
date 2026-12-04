#include "AccessControl.h"

#include "Exceptions.h"

#include <set>

namespace uarms {

namespace {

// The permission matrix. Change access rules here and nowhere else.
const std::set<Permission>& permissionsFor(Role role) {
    static const std::set<Permission> admin = {
        Permission::ManagePeople,        Permission::ManageAccounts,
        Permission::ViewOwnProfile,      Permission::EditOwnContact,
        Permission::ChangeOwnPassword,   Permission::ViewAuditLog,
        Permission::ViewCatalogue,       Permission::ManageAcademics,
        Permission::ManageRegistrations, Permission::ViewClassList,
        Permission::ManageFees,          Permission::ViewAnyTranscript,
        Permission::ViewGraduatingList};

    static const std::set<Permission> faculty = {
        Permission::ViewOwnProfile, Permission::EditOwnContact,
        Permission::ChangeOwnPassword, Permission::ViewCatalogue,
        Permission::ViewClassList, Permission::EnterGrades};

    static const std::set<Permission> student = {
        Permission::ViewOwnProfile,    Permission::EditOwnContact,
        Permission::ChangeOwnPassword, Permission::ViewCatalogue,
        Permission::RegisterSelf,      Permission::ViewOwnFees,
        Permission::ViewOwnTranscript};

    switch (role) {
    case Role::Admin:
        return admin;
    case Role::Faculty:
        return faculty;
    case Role::Student:
        return student;
    }
    return student;
}

} // namespace

bool AccessControl::can(Role role, Permission permission) {
    const std::set<Permission>& allowed = permissionsFor(role);
    return allowed.find(permission) != allowed.end();
}

void AccessControl::require(const Session& session, Permission permission) {
    if (session.personId == 0) {
        throw AccessDeniedError("Please log in first.");
    }
    if (!can(session.role, permission)) {
        throw AccessDeniedError("Your role (" + roleLabel(session.role) +
                                ") is not allowed to do this.");
    }
}

void AccessControl::requireSelfOr(const Session& session, int personId,
                                  Permission permission) {
    if (session.personId != 0 && session.personId == personId) {
        return; // their own data
    }
    require(session, permission);
}

} // namespace uarms
