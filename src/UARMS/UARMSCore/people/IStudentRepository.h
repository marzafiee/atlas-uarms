#pragma once
// What PeopleService needs from storage for students.
// MySqlStudentRepository (UARMSData) fills it in. Owner: Inez.

#include "Student.h"

#include <optional>
#include <string>
#include <vector>

namespace uarms {

class IStudentRepository {
  public:
    virtual ~IStudentRepository() = default;

    // Empty optional if there is no student with that id.
    virtual std::optional<Student> findById(int personId) = 0;
    virtual std::optional<Student> findByIndexNumber(
        const std::string& indexNumber) = 0;

    // Name, username or index number contains text. "" lists everyone.
    virtual std::vector<Student> search(const std::string& text, int limit,
                                        int offset) = 0;

    // Saves persons + students in one transaction. Fills in the new
    // personId, username, schoolEmail and indexNumber. Returns personId.
    virtual int add(Student& student) = 0;

    // Saves every editable field. Index number and username never change.
    virtual void update(const Student& student) = 0;
};

} // namespace uarms
