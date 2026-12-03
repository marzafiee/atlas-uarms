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
    // Returns the new programme_id.
    virtual int add(const Programme& programme) = 0;
    virtual void update(const Programme& programme) = 0;
};

} // namespace uarms
