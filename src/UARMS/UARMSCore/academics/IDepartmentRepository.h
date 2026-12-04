#pragma once
#include <optional>
#include <string>
#include <vector>
#include "Department.h"

namespace uarms {

// Reads and saves Department rows (table departments). UARMSData implements it
// for MySQL; tests can use a fake. There is no remove(): rows are
// switched off, never deleted.
class IDepartmentRepository {
public:
    virtual ~IDepartmentRepository() = default;

    virtual std::optional<Department> findById(int departmentId) = 0;
    virtual std::optional<Department> findByCode(const std::string& code) = 0;
    // activeOnly = false also returns switched-off rows.
    virtual std::vector<Department> findAll(bool activeOnly = true) = 0;
    // Saves a new row and fills in its id (department_id). Returns the id.
    virtual int add(Department& department) = 0;
    virtual void update(const Department& department) = 0;
};

} // namespace uarms
