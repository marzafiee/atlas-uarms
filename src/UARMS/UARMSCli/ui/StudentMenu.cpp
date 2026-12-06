#include "StudentMenu.h"

#include "AcademicsMenu.h"
#include "Console.h"
#include "RecordsMenu.h"

#include <iostream>

namespace uarms {
namespace cli {

void StudentMenu::show() {
    while (true) {
        Console::printHeader("Student menu: " + session_.displayName);
        std::cout << "   1. My profile\n"
                  << "   2. Update my contact details\n"
                  << "   3. Change my password\n"
                  << "   4. Course catalogue\n"
                  << "   5. Register or drop courses\n"
                  << "   6. My fees\n"
                  << "   7. My transcript\n"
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
            attempt([this] { AcademicsMenu(services_, session_).showCatalogue(); });
            break;
        case 5:
            AcademicsMenu(services_, session_).studentRegistration();
            break;
        case 6:
            attempt([this] { RecordsMenu(services_, session_).myFees(); });
            break;
        case 7:
            attempt([this] { RecordsMenu(services_, session_).myTranscript(); });
            break;
        default:
            Console::printError("Not a menu option.");
        }
    }
}

} // namespace cli
} // namespace uarms
