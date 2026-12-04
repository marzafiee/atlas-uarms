#include "CliApp.h"

#include "AdminMenu.h"
#include "Console.h"
#include "FacultyMenu.h"
#include "LoginMenu.h"
#include "StudentMenu.h"
#include "common/Exceptions.h"
#include "common/Version.h"

#include <iostream>

namespace uarms {
namespace cli {

void CliApp::run() {
    Console::printHeader(std::string("Atlas UARMS ") + version());

    if (services_.people().needsFirstAdmin()) {
        firstRunSetup();
    }

    LoginMenu login(services_.auth());
    while (true) {
        std::optional<Session> session = login.show();
        if (!session) {
            std::cout << "Goodbye.\n";
            return;
        }
        if (session->mustChangePassword && !forcePasswordChange(*session)) {
            continue; // back to login
        }
        menuFor(*session)->show();
        try {
            services_.auth().logout(*session);
        } catch (const UarmsException&) {
            // Logging out still works if the audit row cannot be saved.
        }
        std::cout << "Logged out.\n";
    }
}

void CliApp::firstRunSetup() {
    Console::printHeader("First-time setup");
    std::cout << "There are no user accounts yet. Create the first admin.\n";

    while (true) {
        try {
            AdminStaff admin;
            admin.setFirstName(Console::readRequired("First name: "));
            admin.setLastName(Console::readRequired("Last name: "));
            admin.setPreferredName(
                Console::readLine("Preferred name (Enter = first name): "));
            std::string title =
                Console::readLine("Job title (Enter = Registrar): ");
            admin.setJobTitle(title.empty() ? "Registrar" : title);
            std::string unit = Console::readLine("Unit (Enter = Registry): ");
            admin.setUnit(unit.empty() ? "Registry" : unit);

            std::string password = Console::readPassword(
                "Password (8+ chars, a letter and a number): ");
            if (password != Console::readPassword("Password again: ")) {
                throw ValidationError("The two passwords are different.");
            }

            AdminStaff saved =
                services_.people().createFirstAdmin(admin, password);
            Console::printSuccess("Admin created. Your username is " +
                                  saved.username() + ".");
            return;
        } catch (const UarmsException& e) {
            Console::printError(e.what());
            std::cout << "Let's try again.\n";
        }
    }
}

bool CliApp::forcePasswordChange(Session& session) {
    Console::printHeader("Choose a new password");
    std::cout << "You are using a temporary password. Please choose your "
                 "own now.\n";
    for (int tries = 0; tries < 3; ++tries) {
        try {
            std::string current = Console::readPassword(
                "Current password (the temporary one): ");
            std::string next = Console::readPassword(
                "New password (8+ chars, a letter and a number): ");
            if (next != Console::readPassword("New password again: ")) {
                throw ValidationError("The two new passwords are different.");
            }
            services_.auth().changePassword(session, current, next);
            Console::printSuccess("Password changed.");
            return true;
        } catch (const UarmsException& e) {
            Console::printError(e.what());
        }
    }
    Console::printError("Password not changed. Please log in again.");
    return false;
}

std::unique_ptr<RoleMenu> CliApp::menuFor(const Session& session) {
    switch (session.role) {
    case Role::Admin:
        return std::make_unique<AdminMenu>(services_, session);
    case Role::Faculty:
        return std::make_unique<FacultyMenu>(services_, session);
    case Role::Student:
        break;
    }
    return std::make_unique<StudentMenu>(services_, session);
}

} // namespace cli
} // namespace uarms
