#include "UserAccount.h"

namespace uarms {

bool UserAccount::recordFailedLogin(DateTime now) {
    ++failedAttempts_;
    if (failedAttempts_ >= kMaxFailedAttempts) {
        lockedUntil_ = now + kLockSeconds;
        failedAttempts_ = 0;
        return true;
    }
    return false;
}

void UserAccount::recordSuccessfulLogin(DateTime now) {
    failedAttempts_ = 0;
    lockedUntil_ = 0;
    lastLoginAt_ = now;
}

void UserAccount::unlock() {
    failedAttempts_ = 0;
    lockedUntil_ = 0;
}

void UserAccount::setPersonInfo(const std::string& username,
                                const std::string& displayName,
                                bool personActive) {
    username_ = username;
    displayName_ = displayName;
    personActive_ = personActive;
}

} // namespace uarms
