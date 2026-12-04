#include "PersonRows.h"

#include "../db/SqlHelpers.h"
#include "common/Exceptions.h"
#include "people/Username.h"

#include <memory>

namespace uarms {
namespace data {

const char* const kPersonColumns =
    "p.person_id, p.first_name, p.middle_name, p.last_name, "
    "p.preferred_name, p.username, p.school_email, p.phone, p.is_active";

void readPerson(sql::ResultSet& row, Person& person) {
    person.setPersonId(getInt(row, "person_id"));
    person.setFirstName(getString(row, "first_name"));
    person.setMiddleName(getString(row, "middle_name"));
    person.setLastName(getString(row, "last_name"));
    person.setPreferredName(getString(row, "preferred_name"));
    person.setUsername(getString(row, "username"));
    person.setSchoolEmail(getString(row, "school_email"));
    person.setPhone(getString(row, "phone"));
    person.setActive(getBool(row, "is_active"));
}

int takeNextNumber(sql::Connection& connection,
                   const std::string& counterName) {
    std::unique_ptr<sql::PreparedStatement> select(connection.prepareStatement(
        "SELECT next_value FROM id_counters WHERE counter_name = ? "
        "FOR UPDATE"));
    select->setString(1, counterName);
    std::unique_ptr<sql::ResultSet> rs(select->executeQuery());
    if (!rs->next()) {
        throw DatabaseError("id_counters has no row for " + counterName +
                            ". Run 01_people_schema.sql again.");
    }
    int number = rs->getInt("next_value");

    std::unique_ptr<sql::PreparedStatement> update(connection.prepareStatement(
        "UPDATE id_counters SET next_value = next_value + 1 "
        "WHERE counter_name = ?"));
    update->setString(1, counterName);
    update->executeUpdate();
    return number;
}

namespace {

bool usernameTaken(sql::Connection& connection, const std::string& name) {
    std::unique_ptr<sql::PreparedStatement> select(connection.prepareStatement(
        "SELECT COUNT(*) AS n FROM persons WHERE username = ?"));
    select->setString(1, name);
    std::unique_ptr<sql::ResultSet> rs(select->executeQuery());
    return rs->next() && rs->getInt64("n") > 0;
}

std::string freeUsername(sql::Connection& connection,
                         const std::string& base) {
    for (int number = 1; number < 1000; ++number) {
        std::string candidate = numberedUsername(base, number);
        if (!usernameTaken(connection, candidate)) {
            return candidate;
        }
    }
    throw ValidationError("No free username left for " + base + ".");
}

} // namespace

int insertPerson(sql::Connection& connection, Person& person) {
    std::string username = freeUsername(
        connection, baseUsername(person.preferredName(), person.lastName()));

    std::unique_ptr<sql::PreparedStatement> insert(connection.prepareStatement(
        "INSERT INTO persons (person_type, first_name, middle_name, "
        "last_name, preferred_name, username, phone, is_active) "
        "VALUES (?, ?, ?, ?, ?, ?, ?, ?)"));
    insert->setString(1, toString(person.personType()));
    insert->setString(2, person.firstName());
    setOptionalString(*insert, 3, person.middleName());
    insert->setString(4, person.lastName());
    insert->setString(5, person.preferredName());
    insert->setString(6, username);
    setOptionalString(*insert, 7, person.phone());
    insert->setBoolean(8, person.isActive());
    insert->executeUpdate();

    std::unique_ptr<sql::Statement> statement(connection.createStatement());
    std::unique_ptr<sql::ResultSet> rs(
        statement->executeQuery("SELECT LAST_INSERT_ID() AS id"));
    rs->next();
    int personId = static_cast<int>(rs->getInt64("id"));

    person.setPersonId(personId);
    person.setUsername(username);
    person.setSchoolEmail(username + "@ashesi.edu.gh"); // same as MySQL makes
    return personId;
}

void updatePerson(sql::Connection& connection, const Person& person) {
    std::unique_ptr<sql::PreparedStatement> update(connection.prepareStatement(
        "UPDATE persons SET first_name = ?, middle_name = ?, last_name = ?, "
        "preferred_name = ?, phone = ?, is_active = ? WHERE person_id = ?"));
    update->setString(1, person.firstName());
    setOptionalString(*update, 2, person.middleName());
    update->setString(3, person.lastName());
    update->setString(4, person.preferredName());
    setOptionalString(*update, 5, person.phone());
    update->setBoolean(6, person.isActive());
    update->setInt(7, person.personId());
    update->executeUpdate();
}

std::string likePattern(const std::string& text) {
    std::string escaped;
    for (char c : text) {
        if (c == '%' || c == '_' || c == '\\') {
            escaped += '\\';
        }
        escaped += c;
    }
    return "%" + escaped + "%";
}

} // namespace data
} // namespace uarms
