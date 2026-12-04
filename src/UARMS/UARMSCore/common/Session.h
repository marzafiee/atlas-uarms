#pragma once
// Who is logged in. AuthService::login() creates it.
// Every service method takes it as its first parameter and checks it
// with AccessControl::require().
// Owner: Inez.

#include "Role.h"

#include <string>

namespace uarms {

struct Session {
    int personId = 0;  // persons.person_id
    int accountId = 0; // user_accounts.account_id (for the audit log)
    std::string displayName;
    Role role = Role::Student;
    bool mustChangePassword = false;
};

} // namespace uarms
