#pragma once
// Runs the console app: first-time setup, login, then the menu for the
// user's role, until they quit. Owner: Inez.

#include "AppServices.h"
#include "RoleMenu.h"

#include <memory>

namespace uarms {
namespace cli {

class CliApp {
  public:
    explicit CliApp(data::AppServices& services) : services_(services) {}
    void run();

  private:
    void firstRunSetup();
    bool forcePasswordChange(Session& session);
    std::unique_ptr<RoleMenu> menuFor(const Session& session);

    data::AppServices& services_;
};

} // namespace cli
} // namespace uarms
