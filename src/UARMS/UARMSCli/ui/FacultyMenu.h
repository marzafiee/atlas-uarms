#pragma once
// The lecturer's menu. Owner: Inez.
// Suzie (class list) and Favour (enter grades): add one line each.

#include "RoleMenu.h"

namespace uarms {
namespace cli {

class FacultyMenu : public RoleMenu {
  public:
    using RoleMenu::RoleMenu;
    void show() override;
};

} // namespace cli
} // namespace uarms
