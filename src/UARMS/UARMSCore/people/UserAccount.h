#pragma once
// UserAccount: the login and security data for one person.
// Table: user_accounts (username and names come from persons).
// Owner: Inez.

#include "../common/DateTime.h"
#include "../common/Role.h"

#include <string>

namespace uarms {

class UserAccount {
  public:
    static constexpr int kMaxFailedAttempts = 5;
    static constexpr DateTime kLockSeconds = 15 * 60; // 15 minutes

    // true while locked_until is in the future.
    bool isLocked(DateTime now) const { return lockedUntil_ > now; }

    // Adds one failed attempt. On the 5th it locks the account for 15
    // minutes and starts the count again. Returns true if it just locked.
    bool recordFailedLogin(DateTime now);

    // Clears the failed attempts and the lock, and saves the login time.
    void recordSuccessfulLogin(DateTime now);

    // What an admin's "unlock" does.
    void unlock();

    int accountId() const { return accountId_; }
    int personId() const { return personId_; }
    Role role() const { return role_; }
    const std::string& passwordHash() const { return passwordHash_; }
    bool mustChangePassword() const { return mustChangePassword_; }
    int failedAttempts() const { return failedAttempts_; }
    DateTime lockedUntil() const { return lockedUntil_; } // 0 = not locked
    DateTime lastLoginAt() const { return lastLoginAt_; } // 0 = never
    bool isActive() const { return active_; }

    void setAccountId(int value) { accountId_ = value; }
    void setPersonId(int value) { personId_ = value; }
    void setRole(Role value) { role_ = value; }
    void setPasswordHash(const std::string& value) { passwordHash_ = value; }
    void setMustChangePassword(bool value) { mustChangePassword_ = value; }
    void setFailedAttempts(int value) { failedAttempts_ = value; }
    void setLockedUntil(DateTime value) { lockedUntil_ = value; }
    void setLastLoginAt(DateTime value) { lastLoginAt_ = value; }
    void setActive(bool value) { active_ = value; }

    // Read-only copies from persons, filled in by the repository.
    const std::string& username() const { return username_; }
    const std::string& displayName() const { return displayName_; }
    bool isPersonActive() const { return personActive_; }
    void setPersonInfo(const std::string& username,
                       const std::string& displayName, bool personActive);

  private:
    int accountId_ = 0;
    int personId_ = 0;
    Role role_ = Role::Student;
    std::string passwordHash_;
    bool mustChangePassword_ = true;
    int failedAttempts_ = 0;
    DateTime lockedUntil_ = 0;
    DateTime lastLoginAt_ = 0;
    bool active_ = true;

    std::string username_;
    std::string displayName_;
    bool personActive_ = true;
};

} // namespace uarms
