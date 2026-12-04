#pragma once
// Reading input and printing messages in the console, the same way
// everywhere. Owner: Inez. Everyone can use these in their menus.

#include <string>

namespace uarms {
namespace cli {

class Console {
  public:
    // One line, trimmed. May be empty.
    static std::string readLine(const std::string& prompt);

    // Asks again until something is typed.
    static std::string readRequired(const std::string& prompt);

    // Asks again until a whole number between min and max is typed.
    static int readInt(const std::string& prompt, int min, int max);

    // Shows the current value. Enter keeps it, anything else replaces it.
    static std::string readOrKeep(const std::string& prompt,
                                  const std::string& current);

    // Asks again until a real date YYYY-MM-DD is typed (or Enter if
    // optional is true, which returns "").
    static std::string readDate(const std::string& prompt, bool optional);

    // Shows * for each character instead of the password.
    static std::string readPassword(const std::string& prompt);

    // y or n.
    static bool confirm(const std::string& question);

    static void printHeader(const std::string& title);
    static void printError(const std::string& message);
    static void printSuccess(const std::string& message);
    static void pause();
};

} // namespace cli
} // namespace uarms
