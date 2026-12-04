#pragma once
// Same shape as IStudentRepository, for lecturers.
// MySqlFacultyRepository (UARMSData) fills it in. Owner: Inez.

#include "Faculty.h"

#include <optional>
#include <string>
#include <vector>

namespace uarms {

class IFacultyRepository {
  public:
    virtual ~IFacultyRepository() = default;

    virtual std::optional<Faculty> findById(int personId) = 0;
    // staffNumber like "FAC0001".
    virtual std::optional<Faculty>
    findByStaffNumber(const std::string& staffNumber) = 0;
    virtual std::vector<Faculty> search(const std::string& text, int limit,
                                        int offset) = 0;
    // Fills in personId, username, schoolEmail and staffNumber.
    virtual int add(Faculty& faculty) = 0;
    virtual void update(const Faculty& faculty) = 0;
};

} // namespace uarms
