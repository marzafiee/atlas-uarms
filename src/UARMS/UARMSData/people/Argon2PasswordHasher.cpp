#include "Argon2PasswordHasher.h"

#include "common/Exceptions.h"

#include <sodium.h>

namespace uarms {
namespace data {

Argon2PasswordHasher::Argon2PasswordHasher() {
    // Returns 0 the first time, 1 if already started, -1 on failure.
    if (sodium_init() < 0) {
        throw UarmsException("libsodium could not start.");
    }
}

std::string Argon2PasswordHasher::hash(const std::string& password) const {
    char out[crypto_pwhash_STRBYTES];
    // INTERACTIVE limits: about 64 MB of memory and a fraction of a
    // second, which libsodium recommends for logins.
    if (crypto_pwhash_str(out, password.c_str(), password.size(),
                          crypto_pwhash_OPSLIMIT_INTERACTIVE,
                          crypto_pwhash_MEMLIMIT_INTERACTIVE) != 0) {
        throw UarmsException("Not enough memory to hash the password.");
    }
    return std::string(out);
}

bool Argon2PasswordHasher::verify(const std::string& password,
                                  const std::string& storedHash) const {
    if (storedHash.empty()) {
        return false;
    }
    return crypto_pwhash_str_verify(storedHash.c_str(), password.c_str(),
                                    password.size()) == 0;
}

std::string Argon2PasswordHasher::generateTemporaryPassword() const {
    // No 0/O, 1/l/I, so it is easy to read out loud.
    static const std::string alphabet =
        "ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnpqrstuvwxyz23456789";
    const std::size_t length = 12;
    while (true) {
        std::string password;
        bool hasLetter = false;
        bool hasDigit = false;
        for (std::size_t i = 0; i < length; ++i) {
            char c = alphabet[randombytes_uniform(
                static_cast<uint32_t>(alphabet.size()))];
            if (c >= '2' && c <= '9') {
                hasDigit = true;
            } else {
                hasLetter = true;
            }
            password += c;
        }
        if (hasLetter && hasDigit) {
            return password; // meets the password policy
        }
    }
}

std::string Argon2PasswordHasher::libraryVersion() {
    return sodium_version_string();
}

} // namespace data
} // namespace uarms
