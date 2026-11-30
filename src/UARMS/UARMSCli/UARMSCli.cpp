#include <iostream>
#include "core/Version.h"
#include "db/DriverInfo.h"

int main() {
    std::cout << "Atlas UARMS " << uarms::version() << "\n";
    std::cout << "Driver: " << uarms::data::driverInfo() << "\n";
    return 0;
}