#include "DriverInfo.h"
#include <mysql/jdbc.h>

namespace uarms::data {

    std::string driverInfo() {
        sql::mysql::MySQL_Driver* driver = sql::mysql::get_mysql_driver_instance();
        return driver->getName().asStdString() + " "
            + std::to_string(driver->getMajorVersion()) + "."
            + std::to_string(driver->getMinorVersion()) + "."
            + std::to_string(driver->getPatchVersion());
    }

}