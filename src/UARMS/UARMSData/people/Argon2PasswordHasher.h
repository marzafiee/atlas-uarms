#pragma once
// IPasswordHasher using libsodium's Argon2id (crypto_pwhash_str).
// The stored string holds the algorithm, settings and a random salt,
// so there is no separate salt column. Owner: Inez.
// sodium.h is only included in the .cpp file.

#include "people/IPasswordHasher.h"

#include <string>

namespace uarms {
namespace data {

class Argon2PasswordHasher : public IPasswordHasher {
  public:
    // Starts libsodium. Throws UarmsException if it cannot start.
    Argon2PasswordHasher();

    std::string hash(const std::string& password) const override;
    bool verify(const std::string& password,
                const std::string& storedHash) const override;
    std::string generateTemporaryPassword() const override;

    // e.g. "1.0.20", for the System info screen.
    static std::string libraryVersion();
};

} // namespace data
} // namespace uarms
