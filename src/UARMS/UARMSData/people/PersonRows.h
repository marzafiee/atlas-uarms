#pragma once
// Shared SQL for the persons table, used by the student, faculty and
// admin repositories so the same code is not written three times.
// Only include this in .cpp files inside UARMSData. Owner: Inez.

#include "people/Person.h"

#include <mysql/jdbc.h>

#include <string>

namespace uarms {
namespace data {

// The persons columns every person SELECT starts with (alias p).
extern const char* const kPersonColumns;

// Copies the persons columns of the current row into person.
void readPerson(sql::ResultSet& row, Person& person);

// Reserves the next number from id_counters ('STUDENT', 'FAC', 'ADM').
// Must run inside a Transaction. SELECT ... FOR UPDATE locks the row,
// so two admins saving at the same moment never get the same number.
int takeNextNumber(sql::Connection& connection,
                   const std::string& counterName);

// INSERT INTO persons. Picks a free username (ama.mensah, ama.mensah2...)
// and fills in personId, username and schoolEmail. Returns personId.
int insertPerson(sql::Connection& connection, Person& person);

// UPDATE persons (names, phone, is_active). Username never changes.
void updatePerson(sql::Connection& connection, const Person& person);

// "%text%" for LIKE, with % and _ typed by the user made harmless.
std::string likePattern(const std::string& text);

} // namespace data
} // namespace uarms
