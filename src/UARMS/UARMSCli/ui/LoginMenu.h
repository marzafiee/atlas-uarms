#pragma once
// Asks for username and password until login works or the user quits.
// Owner: Inez.

#include "common/Session.h"
#include "people/AuthService.h"

#include <optional>

namespace uarms {
namespace cli {

class LoginMenu {
  public:
    explicit LoginMenu(AuthService& auth) : auth_(auth) {}

    // The new Session, or empty if the user typed 0 to quit.
    std::optional<Session> show();

  private:
    AuthService& auth_;
};

} // namespace cli
} // namespace uarms
