// Atlas UARMS console app: the entry point.
// Reads db.ini, builds AppServices, and runs the menus.
// Owner: Inez.

#include "AppServices.h"
#include "common/Exceptions.h"
#include "ui/CliApp.h"

#include <iostream>

int main() {
    try {
        uarms::data::Config config = uarms::data::Config::loadDefault();
        uarms::data::AppServices services(config);
        uarms::cli::CliApp app(services);
        app.run();
        return 0;
    } catch (const uarms::UarmsException& e) {
        std::cerr << "\n[!] " << e.what() << "\n";
    } catch (const std::exception& e) {
        std::cerr << "\n[!] Unexpected error: " << e.what() << "\n";
    }
    std::cerr << "Press Enter to close.";
    std::cin.get();
    return 1;
}
