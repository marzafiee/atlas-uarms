#pragma once
// What AuthService needs from storage for logins.
// MySqlUserAccountRepository (UARMSData) fills it in. Owner: Inez.

#include "UserAccount.h"

#include <optional>
#include <string>

namespace uarms {

class IUserAccountRepository {
  public:
    virtual ~IUserAccountRepository() = default;

    virtual std::optional<UserAccount> findByUsername(
        const std::string& username) = 0;
    virtual std::optional<UserAccount> findById(int accountId) = 0;
    virtual std::optional<UserAccount> findByPersonId(int personId) = 0;

    // Fills in the new accountId and returns it.
    virtual int add(UserAccount& account) = 0;
    virtual void update(const UserAccount& account) = 0;

    // How many accounts exist. 0 means the app needs its first admin.
    virtual int count() = 0;
};

} // namespace uarms
