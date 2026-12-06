#include "FacultyMenu.h"

#include "AcademicsMenu.h"
#include "Console.h"
#include "RecordsMenu.h"

#include <iostream>

namespace uarms {
namespace cli {

void FacultyMenu::show() {
    while (true) {
        Console::printHeader("Lecturer menu: " + session_.displayName);
        std::cout << "   1. My profile\n"
                  << "   2. Update my phone\n"
                  << "   3. Change my password\n"
                  << "   4. My class lists\n"
                  << "   5. Enter grades\n"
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
        case 4:
            attempt([this] { AcademicsMenu(services_, session_).myClassLists(); });
            break;
        case 5:
            attempt([this] { RecordsMenu(services_, session_).enterGrades(); });
            break;
        default:
            Console::printError("Not a menu option.");
        }
    }
}

} // namespace cli
} // namespace uarms
