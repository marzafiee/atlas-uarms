#include "Config.h"

#include "common/Exceptions.h"
#include "common/Validation.h"

#include <filesystem>
#include <fstream>

namespace uarms {
namespace data {

Config Config::load(const std::string& path) {
    std::ifstream file(path);
    if (!file) {
        throw DatabaseError("Cannot open " + path);
    }

    Config config;
    std::string line;
    while (std::getline(file, line)) {
        line = validation::trim(line);
        if (line.empty() || line[0] == '#' || line[0] == ';' ||
            line[0] == '[') {
            continue; // comment or [section]
        }
        std::size_t equals = line.find('=');
        if (equals == std::string::npos) {
            continue;
        }
        std::string key =
            validation::toLower(validation::trim(line.substr(0, equals)));
        std::string value = validation::trim(line.substr(equals + 1));

        if (key == "host") {
            config.host = value;
        } else if (key == "port") {
            try {
                config.port = std::stoi(value);
            } catch (const std::exception&) {
                throw DatabaseError("db.ini: port must be a number.");
            }
        } else if (key == "user" || key == "username") {
            config.user = value;
        } else if (key == "password") {
            config.password = value;
        } else if (key == "schema" || key == "database") {
            config.schema = value;
        }
    }
    return config;
}

Config Config::loadDefault() {
    namespace fs = std::filesystem;
    fs::path folder = fs::current_path();
    for (int level = 0; level <= 4; ++level) {
        fs::path candidate = folder / "db.ini";
        if (fs::exists(candidate)) {
            return load(candidate.string());
        }
        if (!folder.has_parent_path() || folder.parent_path() == folder) {
            break;
        }
        folder = folder.parent_path();
    }
    throw DatabaseError("db.ini not found. Copy src/UARMS/db.example.ini to "
                        "src/UARMS/db.ini and put your MySQL password in it.");
}

std::string Config::url() const {
    return "tcp://" + host + ":" + std::to_string(port);
}

} // namespace data
} // namespace uarms
