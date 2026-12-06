#include "AuthService.h"

#include "../common/AccessControl.h"
#include "../common/DateTime.h"
#include "../common/Exceptions.h"
#include "../common/Validation.h"

#include <cctype>

namespace uarms {

const char* const AuthService::kGenericLoginError =
    "Wrong username or password.";

AuthService::AuthService(IUserAccountRepository& accounts,
                         IPasswordHasher& hasher, IAuditLog& audit)
    : accounts_(accounts), hasher_(hasher), audit_(audit) {}

Session AuthService::login(const std::string& username,
                           const std::string& password) {
    std::string name = validation::toLower(validation::trim(username));
    if (name.empty() || password.empty()) {
        throw AuthError(kGenericLoginError);
    }

    std::optional<UserAccount> found = accounts_.findByUsername(name);
    if (!found) {
        // Do not save the typed name: it could be a password by mistake.
        audit_.record(0, "LOGIN_FAIL", "user_account", 0, "unknown username");
        throw AuthError(kGenericLoginError);
    }
    UserAccount account = *found;
    DateTime now = nowSeconds();

    if (account.isLocked(now)) {
        audit_.record(account.accountId(), "LOGIN_LOCKED", "user_account",
                      account.accountId(), "tried while locked");
        DateTime minutes = (account.lockedUntil() - now + 59) / 60;
        throw AuthError("This account is locked after too many wrong "
                        "passwords. Try again in " +
                        std::to_string(minutes) +
                        " minute(s), or ask an admin to unlock it.");
    }

    if (!hasher_.verify(password, account.passwordHash())) {
        bool justLocked = account.recordFailedLogin(now);
        accounts_.update(account);
        audit_.record(account.accountId(), "LOGIN_FAIL", "user_account",
                      account.accountId(), "wrong password");
        if (justLocked) {
            audit_.record(account.accountId(), "LOCKOUT", "user_account",
                          account.accountId(), "5 wrong passwords");
            throw AuthError("Too many wrong passwords. This account is "
                            "locked for 15 minutes.");
        }
        throw AuthError(kGenericLoginError);
    }

    // Checked after the password, so strangers learn nothing.
    if (!account.isActive() || !account.isPersonActive()) {
        audit_.record(account.accountId(), "LOGIN_INACTIVE", "user_account",
                      account.accountId(), "account deactivated");
        throw AuthError("This account is deactivated. Please contact the "
                        "registry.");
    }

    account.recordSuccessfulLogin(now);
    accounts_.update(account);
    audit_.record(account.accountId(), "LOGIN_OK", "user_account",
                  account.accountId(), "");

    Session session;
    session.personId = account.personId();
    session.accountId = account.accountId();
    session.displayName = account.displayName();
    session.role = account.role();
    session.mustChangePassword = account.mustChangePassword();
    return session;
}

void AuthService::logout(const Session& session) {
    if (session.accountId != 0) {
        audit_.record(session.accountId, "LOGOUT", "user_account",
                      session.accountId, "");
    }
}

void AuthService::changePassword(Session& session,
                                 const std::string& oldPassword,
                                 const std::string& newPassword) {
    AccessControl::require(session, Permission::ChangeOwnPassword);
    UserAccount account = loadAccount(session.accountId);

    if (!hasher_.verify(oldPassword, account.passwordHash())) {
        audit_.record(account.accountId(), "PASSWORD_FAIL", "user_account",
                      account.accountId(), "wrong current password");
        throw AuthError("Your current password is wrong.");
    }
    checkPasswordPolicy(newPassword);
    if (newPassword == oldPassword) {
        throw ValidationError("The new password must be different from the "
                              "old one.");
    }

    account.setPasswordHash(hasher_.hash(newPassword));
    account.setMustChangePassword(false);
    accounts_.update(account);
    session.mustChangePassword = false;
    audit_.record(account.accountId(), "PASSWORD_CHANGE", "user_account",
                  account.accountId(), "");
}

void AuthService::unlockAccount(const Session& session, int accountId) {
    AccessControl::require(session, Permission::ManageAccounts);
    UserAccount account = loadAccount(accountId);
    account.unlock();
    accounts_.update(account);
    audit_.record(session.accountId, "UNLOCK", "user_account", accountId,
                  account.username());
}

std::string AuthService::resetPassword(const Session& session,
                                       int accountId) {
    AccessControl::require(session, Permission::ManageAccounts);
    UserAccount account = loadAccount(accountId);

    std::string temporary = hasher_.generateTemporaryPassword();
    account.setPasswordHash(hasher_.hash(temporary));
    account.setMustChangePassword(true);
    account.unlock();
    accounts_.update(account);
    audit_.record(session.accountId, "PASSWORD_RESET", "user_account",
                  accountId, account.username());
    return temporary;
}

int AuthService::accountIdFor(const Session& session,
                              const std::string& username) {
    AccessControl::require(session, Permission::ManageAccounts);
    std::string name = validation::toLower(validation::trim(username));
    std::optional<UserAccount> account = accounts_.findByUsername(name);
    if (!account) {
        throw NotFoundError("No login found for username '" + name + "'.");
    }
    return account->accountId();
}

void AuthService::checkPasswordPolicy(const std::string& password) {
    bool hasLetter = false;
    bool hasDigit = false;
    for (char c : password) {
        unsigned char u = static_cast<unsigned char>(c);
        if (std::isalpha(u)) {
            hasLetter = true;
        } else if (std::isdigit(u)) {
            hasDigit = true;
        }
    }
    if (password.size() < 8 || !hasLetter || !hasDigit) {
        throw ValidationError("A password needs at least 8 characters, with "
                              "at least one letter and one number.");
    }
    if (password.size() > 128) {
        throw ValidationError("A password can have at most 128 characters.");
    }
}

UserAccount AuthService::loadAccount(int accountId) {
    std::optional<UserAccount> account = accounts_.findById(accountId);
    if (!account) {
        throw NotFoundError("No account with id " + std::to_string(accountId) +
                            ".");
    }
    return *account;
}

} // namespace uarms
