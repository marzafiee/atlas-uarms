#pragma once
// Everything a role can be allowed to do.
// AccessControl.cpp decides which role gets which permission.
// Owner: Inez. Suzie and Favour use the ones in their section.

namespace uarms {

enum class Permission {
    // People (Inez)
    ManagePeople,      // create, edit, deactivate students and staff
    ManageAccounts,    // unlock accounts, reset passwords, create logins
    ViewOwnProfile,
    EditOwnContact,
    ChangeOwnPassword,
    ViewAuditLog,

    // Academics (Suzie)
    ViewCatalogue,       // see departments, programmes, courses, offerings
    ManageAcademics,     // add and edit them, assign lecturers
    RegisterSelf,        // a student registers or drops their own courses
    ManageRegistrations, // an admin registers or drops for any student
    ViewClassList,

    // Records (Favour)
    EnterGrades,
    ManageFees,
    ViewOwnFees,
    ViewOwnTranscript,
    ViewAnyTranscript,
    ViewGraduatingList
};

} // namespace uarms
