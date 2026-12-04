#pragma once
#include <optional>
#include <string>
#include <vector>
#include "Programme.h"

namespace uarms {

// Reads and saves Programme rows (table programmes). UARMSData implements it
// for MySQL; tests can use a fake. There is no remove(): rows are
// switched off, never deleted.
class IProgrammeRepository {
public:
    virtual ~IProgrammeRepository() = default;

    virtual std::optional<Programme> findById(int programmeId) = 0;
    virtual std::optional<Programme> findByCode(const std::string& code) = 0;
    virtual std::vector<Programme> findAll(bool activeOnly = true) = 0;
    virtual std::vector<Programme> forDepartment(int departmentId) = 0;
    // Saves a new row and fills in its id (programme_id). Returns the id.
    virtual int add(Programme& programme) = 0;
    virtual void update(const Programme& programme) = 0;
};

} // namespace uarms
