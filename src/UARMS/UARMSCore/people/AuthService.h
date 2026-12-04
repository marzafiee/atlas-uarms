#pragma once
// Login, logout, passwords, lockout. Owner: Inez.

#include "../common/Session.h"
#include "IAuditLog.h"
#include "IPasswordHasher.h"
#include "IUserAccountRepository.h"

#include <string>

namespace uarms {

class AuthService {
  public:
    AuthService(IUserAccountRepository& accounts, IPasswordHasher& hasher,
                IAuditLog& audit);

    // Returns a Session, or throws AuthError. A wrong username and a
    // wrong password give the SAME message, so nobody can find out which
    // usernames exist. 5 wrong passwords lock the account for 15 minutes.
    Session login(const std::string& username, const std::string& password);

    void logout(const Session& session);

    // Needs the current password. Clears must_change_password.
    void changePassword(Session& session, const std::string& oldPassword,
                        const std::string& newPassword);

    // Admin only.
    void unlockAccount(const Session& session, int accountId);

    // Admin only. Returns a new temporary password to give to the user.
    // The user must change it at their next login.
    std::string resetPassword(const Session& session, int accountId);

    // Admin only. Finds the account id for a username.
    int accountIdFor(const Session& session, const std::string& username);

    // Throws ValidationError unless the password has 8+ characters, at
    // least one letter and at least one digit.
    static void checkPasswordPolicy(const std::string& password);

    static const char* const kGenericLoginError;

  private:
    UserAccount loadAccount(int accountId);

    IUserAccountRepository& accounts_;
    IPasswordHasher& hasher_;
    IAuditLog& audit_;
};

} // namespace uarms
