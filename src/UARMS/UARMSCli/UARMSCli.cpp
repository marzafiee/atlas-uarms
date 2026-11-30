#include <iostream>
#include "core/Version.h"
#include "db/DriverInfo.h"
#include <sodium.h>

int main() {
    std::cout << "Atlas UARMS " << uarms::version() << "\n";
    std::cout << "Driver: " << uarms::data::driverInfo() << "\n";
    std::cout << "libsodium: " << sodium_version_string() << "\n";
    return 0;
}