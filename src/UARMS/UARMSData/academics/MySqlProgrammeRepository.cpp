#include "MySqlProgrammeRepository.h"

#include "../db/SqlHelpers.h"

namespace uarms {
namespace data {

namespace {

const char* const kSelect = "SELECT programme_id, code, name, department_id, duration_years, "
                            "credits_required, is_active FROM programmes ";

// Binds code ... is_active (6 values) starting at parameter 1.
void bindColumns(sql::PreparedStatement& s, const Programme& p) {
    s.setString(1, p.code());
    s.setString(2, p.name());
    s.setInt(3, p.departmentId());
    s.setInt(4, p.durationYears());
    s.setDouble(5, p.creditsRequired());
    s.setBoolean(6, p.isActive());
}

} // namespace

Programme MySqlProgrammeRepository::mapRow(sql::ResultSet& row) const {
    return Programme(getInt(row, "programme_id"), getString(row, "code"), getString(row, "name"),
                     getInt(row, "department_id"), getInt(row, "duration_years"),
                     static_cast<double>(row.getDouble("credits_required")),
                     getBool(row, "is_active"));
}

std::optional<Programme> MySqlProgrammeRepository::findById(int programmeId) {
    try {
        auto statement = prepare(db_, std::string(kSelect) + "WHERE programme_id = ?");
        statement->setInt(1, programmeId);
        auto rs = runQuery(*statement);
        if (!rs->next()) {
            return std::nullopt;
        }
        return mapRow(*rs);
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Loading the programme");
    }
}

std::optional<Programme> MySqlProgrammeRepository::findByCode(const std::string& code) {
    try {
        auto statement = prepare(db_, std::string(kSelect) + "WHERE code = ?");
        statement->setString(1, code);
        auto rs = runQuery(*statement);
        if (!rs->next()) {
            return std::nullopt;
        }
        return mapRow(*rs);
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Loading the programme");
    }
}

std::vector<Programme> MySqlProgrammeRepository::findAll(bool activeOnly) {
    try {
        auto statement =
            prepare(db_, std::string(kSelect) + (activeOnly ? "WHERE is_active = TRUE " : "") +
                             "ORDER BY code");
        std::vector<Programme> programmes;
        auto rs = runQuery(*statement);
        while (rs->next()) {
            programmes.push_back(mapRow(*rs));
        }
        return programmes;
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Listing programmes");
    }
}

std::vector<Programme> MySqlProgrammeRepository::forDepartment(int departmentId) {
    try {
        auto statement =
            prepare(db_, std::string(kSelect) + "WHERE department_id = ? ORDER BY code");
        statement->setInt(1, departmentId);
        std::vector<Programme> programmes;
        auto rs = runQuery(*statement);
        while (rs->next()) {
            programmes.push_back(mapRow(*rs));
        }
        return programmes;
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Listing programmes");
    }
}

int MySqlProgrammeRepository::add(Programme& programme) {
    try {
        auto insert = prepare(db_, "INSERT INTO programmes (code, name, department_id, "
                                   "duration_years, credits_required, is_active) "
                                   "VALUES (?, ?, ?, ?, ?, ?)");
        bindColumns(*insert, programme);
        insert->executeUpdate();
        programme.setProgrammeId(lastInsertId(db_));
        return programme.programmeId();
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Saving the programme");
    }
}

void MySqlProgrammeRepository::update(const Programme& programme) {
    try {
        auto update = prepare(db_, "UPDATE programmes SET code = ?, name = ?, department_id = ?, "
                                   "duration_years = ?, credits_required = ?, is_active = ? "
                                   "WHERE programme_id = ?");
        bindColumns(*update, programme);
        update->setInt(7, programme.programmeId());
        update->executeUpdate();
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Updating the programme");
    }
}

} // namespace data
} // namespace uarms
