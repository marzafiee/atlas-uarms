#include "MySqlUserAccountRepository.h"

#include "../db/SqlHelpers.h"

namespace uarms {
namespace data {

namespace {

// UNIX_TIMESTAMP turns a DATETIME into seconds (our DateTime type).
// FROM_UNIXTIME in update() turns it back. NULL stays NULL.
const char* const kSelectAccounts =
    "SELECT ua.account_id, ua.person_id, ua.role, ua.password_hash, "
    "ua.must_change_password, ua.failed_attempts, "
    "CAST(UNIX_TIMESTAMP(ua.locked_until) AS SIGNED) AS locked_until, "
    "CAST(UNIX_TIMESTAMP(ua.last_login_at) AS SIGNED) AS last_login_at, "
    "ua.is_active, p.username, p.preferred_name, p.last_name, "
    "p.is_active AS person_active "
    "FROM user_accounts ua JOIN persons p ON p.person_id = ua.person_id ";

// 0 means "no time": store NULL.
void setOptionalTime(sql::PreparedStatement& statement, unsigned int index,
                     DateTime value) {
    if (value == 0) {
        statement.setNull(index, sql::DataType::BIGINT);
    } else {
        statement.setInt64(index, static_cast<std::int64_t>(value));
    }
}

} // namespace

UserAccount MySqlUserAccountRepository::mapRow(sql::ResultSet& row) const {
    UserAccount account;
    account.setAccountId(getInt(row, "account_id"));
    account.setPersonId(getInt(row, "person_id"));
    account.setRole(roleFromString(getString(row, "role")));
    account.setPasswordHash(getString(row, "password_hash"));
    account.setMustChangePassword(getBool(row, "must_change_password"));
    account.setFailedAttempts(getInt(row, "failed_attempts"));
    account.setLockedUntil(static_cast<DateTime>(getInt64(row, "locked_until")));
    account.setLastLoginAt(
        static_cast<DateTime>(getInt64(row, "last_login_at")));
    account.setActive(getBool(row, "is_active"));
    account.setPersonInfo(getString(row, "username"),
                          getString(row, "preferred_name") + " " +
                              getString(row, "last_name"),
                          getBool(row, "person_active"));
    return account;
}

std::optional<UserAccount>
MySqlUserAccountRepository::findOne(const std::string& where,
                                    const std::string& value) {
    try {
        auto statement = prepare(db_, std::string(kSelectAccounts) + where);
        statement->setString(1, value);
        auto rs = runQuery(*statement);
        if (!rs->next()) {
            return std::nullopt;
        }
        return mapRow(*rs);
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Loading the account");
    }
}

std::optional<UserAccount>
MySqlUserAccountRepository::findByUsername(const std::string& username) {
    return findOne("WHERE p.username = ?", username);
}

std::optional<UserAccount>
MySqlUserAccountRepository::findById(int accountId) {
    return findOne("WHERE ua.account_id = ?", std::to_string(accountId));
}

std::optional<UserAccount>
MySqlUserAccountRepository::findByPersonId(int personId) {
    return findOne("WHERE ua.person_id = ?", std::to_string(personId));
}

int MySqlUserAccountRepository::add(UserAccount& account) {
    try {
        auto insert = prepare(
            db_, "INSERT INTO user_accounts (person_id, role, password_hash, "
                 "must_change_password, failed_attempts, locked_until, "
                 "is_active) VALUES (?, ?, ?, ?, 0, NULL, ?)");
        insert->setInt(1, account.personId());
        insert->setString(2, toString(account.role()));
        insert->setString(3, account.passwordHash());
        insert->setBoolean(4, account.mustChangePassword());
        insert->setBoolean(5, account.isActive());
        insert->executeUpdate();

        int accountId = lastInsertId(db_);
        account.setAccountId(accountId);
        return accountId;
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Creating the login");
    }
}

void MySqlUserAccountRepository::update(const UserAccount& account) {
    try {
        auto update = prepare(
            db_, "UPDATE user_accounts SET role = ?, password_hash = ?, "
                 "must_change_password = ?, failed_attempts = ?, "
                 "locked_until = FROM_UNIXTIME(?), "
                 "last_login_at = FROM_UNIXTIME(?), is_active = ? "
                 "WHERE account_id = ?");
        update->setString(1, toString(account.role()));
        update->setString(2, account.passwordHash());
        update->setBoolean(3, account.mustChangePassword());
        update->setInt(4, account.failedAttempts());
        setOptionalTime(*update, 5, account.lockedUntil());
        setOptionalTime(*update, 6, account.lastLoginAt());
        update->setBoolean(7, account.isActive());
        update->setInt(8, account.accountId());
        update->executeUpdate();
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Saving the account");
    }
}

int MySqlUserAccountRepository::count() {
    try {
        auto statement =
            prepare(db_, "SELECT COUNT(*) AS n FROM user_accounts");
        auto rs = runQuery(*statement);
        return rs->next() ? static_cast<int>(rs->getInt64("n")) : 0;
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Counting accounts");
    }
}

} // namespace data
} // namespace uarms
