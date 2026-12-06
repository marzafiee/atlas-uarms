#pragma once
// Turns passwords into one-way hashes and checks them.
// Argon2PasswordHasher (UARMSData, libsodium) fills it in.
// Owner: Inez.

#include <string>

namespace uarms {

class IPasswordHasher {
  public:
    virtual ~IPasswordHasher() = default;

    // The full hash string to store in user_accounts.password_hash.
    virtual std::string hash(const std::string& password) const = 0;

    // true if password matches the stored hash.
    virtual bool verify(const std::string& password,
                        const std::string& storedHash) const = 0;

    // A random password for new accounts and resets, e.g. "k7Pq2mXa9TzR".
    virtual std::string generateTemporaryPassword() const = 0;
};

} // namespace uarms
