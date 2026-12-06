#pragma once
// Creating, finding, editing and deactivating people, and making their
// logins. Every method checks the session first. Owner: Inez.

#include "../common/Session.h"
#include "AdminStaff.h"
#include "Faculty.h"
#include "IAdminStaffRepository.h"
#include "IAuditLog.h"
#include "IFacultyRepository.h"
#include "IPasswordHasher.h"
#include "IStudentRepository.h"
#include "IUserAccountRepository.h"
#include "Student.h"

#include <memory>
#include <string>
#include <vector>

namespace uarms {

// What a create method returns: the saved person (with their new id,
// username and index or staff number) and the temporary password to
// give them. They must change it at their first login.
template <typename T> struct Created {
    T person;
    std::string temporaryPassword;
};

// The fields a person may change about themselves.
// Students: phone, address and personal email. Staff: phone.
struct ContactDetails {
    std::string phone;
    std::string address;
    std::string personalEmail;
};

// A person's login, for the Accounts screen and the admin dashboard.
struct LoginInfo {
    bool hasLogin = false;
    int accountId = 0;
    bool locked = false;             // locked after 5 wrong passwords
    bool mustChangePassword = false; // still on a temporary password
    bool active = true;              // the account is switched on
};

class PeopleService {
  public:
    PeopleService(IStudentRepository& students, IFacultyRepository& faculty,
                  IAdminStaffRepository& adminStaff,
                  IUserAccountRepository& accounts, IPasswordHasher& hasher,
                  IAuditLog& audit);

    // true when there are no accounts yet (first run of the app).
    bool needsFirstAdmin();

    // Only works while needsFirstAdmin() is true. The admin picks their
    // own password here, so there is no temporary password.
    AdminStaff createFirstAdmin(AdminStaff admin, const std::string& password);

    Created<Student> createStudent(const Session& session, Student student);
    Created<Faculty> createFaculty(const Session& session, Faculty faculty);
    Created<AdminStaff> createAdminStaff(const Session& session,
                                         AdminStaff staff);

    // Makes a login for a person who has none yet (e.g. the sample
    // people in 04_seed.sql). Returns the temporary password.
    std::string createLogin(const Session& session, int personId);

    // Own record, or an admin.
    Student getStudent(const Session& session, int personId);
    Student getStudentByIndex(const Session& session,
                              const std::string& indexNumber);
    Faculty getFaculty(const Session& session, int personId);
    AdminStaff getAdminStaff(const Session& session, int personId);
    // Admin only. staffNumber like "FAC0001" / "ADM0001".
    Faculty getFacultyByStaffNumber(const Session& session,
                                    const std::string& staffNumber);
    AdminStaff getAdminStaffByStaffNumber(const Session& session,
                                          const std::string& staffNumber);

    // Admin only. Finds anyone by the number people actually use: an
    // 8-digit index number, or a staff number (FAC0001, ADM0001). The
    // result is a Student, Faculty or AdminStaff behind a Person pointer
    // (polymorphism), so screens never ask for the database person_id.
    std::unique_ptr<Person> findByNumber(const Session& session,
                                         const std::string& number);

    std::vector<Student> searchStudents(const Session& session,
                                        const std::string& text,
                                        int limit = 20, int offset = 0);
    std::vector<Faculty> searchFaculty(const Session& session,
                                       const std::string& text,
                                       int limit = 20, int offset = 0);
    std::vector<AdminStaff> searchAdminStaff(const Session& session,
                                             const std::string& text,
                                             int limit = 20, int offset = 0);

    // Admin only. Whether the person has a login and its state.
    LoginInfo loginInfo(const Session& session, int personId);

    void updateStudent(const Session& session, const Student& student);
    void updateFaculty(const Session& session, const Faculty& faculty);
    void updateAdminStaff(const Session& session, const AdminStaff& staff);

    void updateMyContact(const Session& session,
                         const ContactDetails& details);

    // We never delete people. This sets is_active = FALSE, which also
    // blocks their login.
    void deactivatePerson(const Session& session, int personId);

  private:
    static void fillDefaults(Person& person);
    std::string makeAccount(int personId, Role role);

    IStudentRepository& students_;
    IFacultyRepository& faculty_;
    IAdminStaffRepository& adminStaff_;
    IUserAccountRepository& accounts_;
    IPasswordHasher& hasher_;
    IAuditLog& audit_;
};

} // namespace uarms
