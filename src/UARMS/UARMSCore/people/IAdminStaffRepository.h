#pragma once
// Same shape as IStudentRepository, for admin staff.
// MySqlAdminStaffRepository (UARMSData) fills it in. Owner: Inez.

#include "AdminStaff.h"

#include <optional>
#include <string>
#include <vector>

namespace uarms {

class IAdminStaffRepository {
  public:
    virtual ~IAdminStaffRepository() = default;

    virtual std::optional<AdminStaff> findById(int personId) = 0;
    // staffNumber like "ADM0001".
    virtual std::optional<AdminStaff>
    findByStaffNumber(const std::string& staffNumber) = 0;
    virtual std::vector<AdminStaff> search(const std::string& text,
                                           int limit, int offset) = 0;
    // Fills in personId, username, schoolEmail and staffNumber.
    virtual int add(AdminStaff& staff) = 0;
    virtual void update(const AdminStaff& staff) = 0;
};

} // namespace uarms
