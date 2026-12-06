#pragma once
// The student's menu. Owner: Inez.
// Suzie (catalogue, register) and Favour (fees, transcript): add your
// lines in show().

#include "RoleMenu.h"

namespace uarms {
namespace cli {

class StudentMenu : public RoleMenu {
  public:
    using RoleMenu::RoleMenu;
    void show() override;
};

} // namespace cli
} // namespace uarms
