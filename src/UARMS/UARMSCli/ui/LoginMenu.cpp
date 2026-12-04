#include "LoginMenu.h"

#include "Console.h"
#include "common/Exceptions.h"

#include <iostream>

namespace uarms {
namespace cli {

std::optional<Session> LoginMenu::show() {
    while (true) {
        Console::printHeader("Log in");
        std::string username = Console::readLine("Username (0 to quit): ");
        if (username == "0") {
            return std::nullopt;
        }
        std::string password = Console::readPassword("Password: ");
        try {
            Session session = auth_.login(username, password);
            Console::printSuccess("Welcome, " + session.displayName + " (" +
                                  roleLabel(session.role) + ").");
            return session;
        } catch (const UarmsException& e) {
            Console::printError(e.what());
        }
    }
}

} // namespace cli
} // namespace uarms
