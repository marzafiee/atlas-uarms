#include "MySqlDepartmentRepository.h"

#include "../db/SqlHelpers.h"

namespace uarms {
namespace data {

namespace {
const char* const kSelect = "SELECT department_id, code, name, is_active FROM departments ";
} // namespace

Department MySqlDepartmentRepository::mapRow(sql::ResultSet& row) const {
    return Department(getInt(row, "department_id"), getString(row, "code"), getString(row, "name"),
                      getBool(row, "is_active"));
}

std::optional<Department> MySqlDepartmentRepository::findById(int departmentId) {
    try {
        auto statement = prepare(db_, std::string(kSelect) + "WHERE department_id = ?");
        statement->setInt(1, departmentId);
        auto rs = runQuery(*statement);
        if (!rs->next()) {
            return std::nullopt;
        }
        return mapRow(*rs);
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Loading the department");
    }
}

std::optional<Department> MySqlDepartmentRepository::findByCode(const std::string& code) {
    try {
        auto statement = prepare(db_, std::string(kSelect) + "WHERE code = ?");
        statement->setString(1, code);
        auto rs = runQuery(*statement);
        if (!rs->next()) {
            return std::nullopt;
        }
        return mapRow(*rs);
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Loading the department");
    }
}

std::vector<Department> MySqlDepartmentRepository::findAll(bool activeOnly) {
    try {
        auto statement =
            prepare(db_, std::string(kSelect) + (activeOnly ? "WHERE is_active = TRUE " : "") +
                             "ORDER BY code");
        std::vector<Department> departments;
        auto rs = runQuery(*statement);
        while (rs->next()) {
            departments.push_back(mapRow(*rs));
        }
        return departments;
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Listing departments");
    }
}

int MySqlDepartmentRepository::add(Department& department) {
    try {
        auto insert =
            prepare(db_, "INSERT INTO departments (code, name, is_active) VALUES (?, ?, ?)");
        insert->setString(1, department.code());
        insert->setString(2, department.name());
        insert->setBoolean(3, department.isActive());
        insert->executeUpdate();
        department.setDepartmentId(lastInsertId(db_));
        return department.departmentId();
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Saving the department");
    }
}

void MySqlDepartmentRepository::update(const Department& department) {
    try {
        auto update = prepare(
            db_,
            "UPDATE departments SET code = ?, name = ?, is_active = ? WHERE department_id = ?");
        update->setString(1, department.code());
        update->setString(2, department.name());
        update->setBoolean(3, department.isActive());
        update->setInt(4, department.departmentId());
        update->executeUpdate();
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Updating the department");
    }
}

} // namespace data
} // namespace uarms
