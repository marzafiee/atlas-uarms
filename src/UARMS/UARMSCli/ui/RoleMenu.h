#pragma once
// Base class for the three role menus. Holds what they share: the
// session, the services, and the "my profile / my password" actions.
// Owner: Inez.

#include "AppServices.h"
#include "common/Session.h"

#include <functional>
#include <string>

namespace uarms {
namespace cli {

class RoleMenu {
  public:
    RoleMenu(data::AppServices& services, const Session& session)
        : services_(services), session_(session) {}
    virtual ~RoleMenu() = default;

    // Shows the menu until the user logs out.
    virtual void show() = 0;

  protected:
    // Runs one menu action. If it throws one of our errors, prints the
    // message and goes back to the menu instead of crashing.
    void attempt(const std::function<void()>& action);

    void showMyProfile();
    void updateMyContact();
    void changeMyPassword();

    static void printStudent(const Student& student);
    static void printFaculty(const Faculty& faculty);
    static void printAdminStaff(const AdminStaff& staff);

    data::AppServices& services_;
    Session session_;
};

} // namespace cli
} // namespace uarms
