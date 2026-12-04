#pragma once
// IUserAccountRepository for MySQL. Table: user_accounts, joined with
// persons for the username and name. Owner: Inez.

#include "../db/Repository.h"
#include "people/IUserAccountRepository.h"

namespace uarms {
namespace data {

class MySqlUserAccountRepository : public Repository<UserAccount>,
                                   public IUserAccountRepository {
  public:
    explicit MySqlUserAccountRepository(Database& db)
        : Repository<UserAccount>(db) {}

    std::optional<UserAccount> findByUsername(
        const std::string& username) override;
    std::optional<UserAccount> findById(int accountId) override;
    std::optional<UserAccount> findByPersonId(int personId) override;
    int add(UserAccount& account) override;
    void update(const UserAccount& account) override;
    int count() override;

  protected:
    UserAccount mapRow(sql::ResultSet& row) const override;

  private:
    std::optional<UserAccount> findOne(const std::string& where,
                                       const std::string& value);
};

} // namespace data
} // namespace uarms
