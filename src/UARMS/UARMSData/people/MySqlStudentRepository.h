#pragma once
// IStudentRepository for MySQL. Tables: persons + students.
// Also the example to copy for your own repositories. Owner: Inez.

#include "../db/Repository.h"
#include "people/IStudentRepository.h"

namespace uarms {
namespace data {

class MySqlStudentRepository : public Repository<Student>,
                               public IStudentRepository {
  public:
    explicit MySqlStudentRepository(Database& db) : Repository<Student>(db) {}

    std::optional<Student> findById(int personId) override;
    std::optional<Student> findByIndexNumber(
        const std::string& indexNumber) override;
    std::vector<Student> search(const std::string& text, int limit,
                                int offset) override;
    int add(Student& student) override;
    void update(const Student& student) override;

  protected:
    Student mapRow(sql::ResultSet& row) const override;

  private:
    std::optional<Student> findOne(const std::string& where,
                                   const std::string& value);
};

} // namespace data
} // namespace uarms
