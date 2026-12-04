#pragma once
// The error types the app throws on purpose.
// Services throw them. Menus catch UarmsException and print e.what().
// Owner: Inez. Everyone may throw these from their own services.

#include <stdexcept>
#include <string>

namespace uarms {

// Base class for every error the app throws on purpose.
class UarmsException : public std::runtime_error {
  public:
    explicit UarmsException(const std::string& message)
        : std::runtime_error(message) {}
};

// Bad input, e.g. an empty name or a date in the wrong format.
class ValidationError : public UarmsException {
  public:
    using UarmsException::UarmsException;
};

// A record that should exist does not, e.g. no student with that id.
class NotFoundError : public UarmsException {
  public:
    using UarmsException::UarmsException;
};

// The logged-in role is not allowed to do this.
class AccessDeniedError : public UarmsException {
  public:
    using UarmsException::UarmsException;
};

// Login failed, account locked, or wrong current password.
class AuthError : public UarmsException {
  public:
    using UarmsException::UarmsException;
};

// MySQL refused or could not be reached. Keeps the MySQL error number.
class DatabaseError : public UarmsException {
  public:
    explicit DatabaseError(const std::string& message, int code = 0)
        : UarmsException(message), code_(code) {}
    int code() const { return code_; }

  private:
    int code_;
};

} // namespace uarms
