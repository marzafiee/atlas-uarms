#pragma once
#include <optional>
#include <vector>
#include "Semester.h"

namespace uarms {

// Reads and saves Semester rows (table semesters). UARMSData implements it
// for MySQL; tests can use a fake. There is no remove(): rows are
// switched off, never deleted.
class ISemesterRepository {
public:
    virtual ~ISemesterRepository() = default;

    virtual std::optional<Semester> findById(int semesterId) = 0;
    // Names are unique, e.g. "Fall 2026".
    virtual std::optional<Semester> findByName(const std::string& name) = 0;
    // The one semester with is_current = TRUE, if any.
    virtual std::optional<Semester> findCurrent() = 0;
    virtual std::vector<Semester> findAll(bool activeOnly = true) = 0;
    // Saves a new row and fills in its id (semester_id). Returns the id.
    virtual int add(Semester& semester) = 0;
    virtual void update(const Semester& semester) = 0;
    // Makes this semester the current one and clears the old one, in one
    // transaction (MySQL allows only one current semester).
    virtual void setCurrent(int semesterId) = 0;
};

} // namespace uarms
