#include "Console.h"

#include "common/Validation.h"

#include <cstdlib>
#include <iostream>

#ifdef _WIN32
#include <conio.h> // _getch, to hide the password while typing
#endif

namespace uarms {
namespace cli {

std::string Console::readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        std::cout << "\nInput closed. Goodbye.\n";
        std::exit(0);
    }
    return validation::trim(line);
}

std::string Console::readRequired(const std::string& prompt) {
    while (true) {
        std::string value = readLine(prompt);
        if (!value.empty()) {
            return value;
        }
        printError("This is required.");
    }
}

int Console::readInt(const std::string& prompt, int min, int max) {
    while (true) {
        std::string text = readLine(prompt);
        try {
            std::size_t used = 0;
            int value = std::stoi(text, &used);
            if (used == text.size() && value >= min && value <= max) {
                return value;
            }
        } catch (const std::exception&) {
            // not a number: ask again
        }
        printError("Please type a number from " + std::to_string(min) +
                   " to " + std::to_string(max) + ".");
    }
}

std::string Console::readOrKeep(const std::string& prompt,
                                const std::string& current) {
    std::string value = readLine(prompt + " [" + current + "]: ");
    return value.empty() ? current : value;
}

std::string Console::readDate(const std::string& prompt, bool optional) {
    while (true) {
        std::string value = readLine(prompt);
        if (value.empty() && optional) {
            return "";
        }
        if (validation::isDate(value)) {
            return value;
        }
        printError("Please type a real date as YYYY-MM-DD, e.g. 2007-05-14.");
    }
}

std::string Console::readPassword(const std::string& prompt) {
    std::cout << prompt;
#ifdef _WIN32
    std::string password;
    while (true) {
        int c = _getch();
        if (c == '\r' || c == '\n') {
            break;
        }
        if (c == 3) { // Ctrl+C
            std::exit(0);
        }
        if (c == 0 || c == 224) { // arrow and function keys: skip
            _getch();
            continue;
        }
        if (c == '\b') {
            if (!password.empty()) {
                password.pop_back();
                std::cout << "\b \b";
            }
            continue;
        }
        password += static_cast<char>(c);
        std::cout << '*';
    }
    std::cout << '\n';
    return password;
#else
    std::string password;
    if (!std::getline(std::cin, password)) {
        std::exit(0);
    }
    return password;
#endif
}

bool Console::confirm(const std::string& question) {
    while (true) {
        std::string answer =
            validation::toLower(readLine(question + " (y/n): "));
        if (answer == "y" || answer == "yes") {
            return true;
        }
        if (answer == "n" || answer == "no") {
            return false;
        }
    }
}

void Console::printHeader(const std::string& title) {
    std::cout << "\n==== " << title << " ====\n";
}

void Console::printError(const std::string& message) {
    std::cout << "[!] " << message << "\n";
}

void Console::printSuccess(const std::string& message) {
    std::cout << "[OK] " << message << "\n";
}

void Console::pause() { readLine("Press Enter to continue..."); }

} // namespace cli
} // namespace uarms
