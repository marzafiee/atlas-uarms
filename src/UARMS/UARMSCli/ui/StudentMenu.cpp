#include "StudentMenu.h"

#include "Console.h"

#include <iostream>

namespace uarms {
namespace cli {

void StudentMenu::show() {
    while (true) {
        Console::printHeader("Student menu: " + session_.displayName);
        std::cout << "   1. My profile\n"
                  << "   2. Update my contact details\n"
                  << "   3. Change my password\n"
                  // Suzie:  << "   4. Course catalogue\n"
                  //         << "   5. Register for a course\n"
                  // Favour: << "   6. My fees\n"
                  //         << "   7. My transcript\n"
                  << "   0. Log out\n";

        int choice = Console::readInt("Choose: ", 0, 9);
        switch (choice) {
        case 0:
            return;
        case 1:
            attempt([this] { showMyProfile(); });
            break;
        case 2:
            attempt([this] { updateMyContact(); });
            break;
        case 3:
            attempt([this] { changeMyPassword(); });
            break;
        // Suzie:  case 4 and 5
        // Favour: case 6 and 7
        default:
            Console::printError("Not a menu option.");
        }
    }
}

} // namespace cli
} // namespace uarms
