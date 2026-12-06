#pragma once
// The MySQL connection settings, read from db.ini.
// db.ini is in .gitignore, so each teammate keeps their own password.
// Copy db.example.ini to db.ini and fill it in. Owner: Inez.

#include <string>

namespace uarms {
namespace data {

struct Config {
    std::string host = "127.0.0.1";
    int port = 3306;
    std::string user = "uarms_app";
    std::string password;
    std::string schema = "uarms";

    // Reads key=value lines. Lines starting with # or ; are comments.
    // Throws DatabaseError if the file cannot be opened.
    static Config load(const std::string& path);

    // Looks for db.ini in the current folder and up to 4 folders above
    // it, so it works from Visual Studio and from x64\Release.
    static Config loadDefault();

    // "tcp://127.0.0.1:3306", the form the MySQL driver wants.
    std::string url() const;
};

} // namespace data
} // namespace uarms
