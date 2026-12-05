#include "PeopleService.h"

#include "../common/AccessControl.h"
#include "../common/DateTime.h"
#include "../common/Exceptions.h"
#include "../common/Validation.h"
#include "AuthService.h"

namespace uarms {

PeopleService::PeopleService(IStudentRepository& students,
                             IFacultyRepository& faculty,
                             IAdminStaffRepository& adminStaff,
                             IUserAccountRepository& accounts,
                             IPasswordHasher& hasher, IAuditLog& audit)
    : students_(students), faculty_(faculty), adminStaff_(adminStaff),
      accounts_(accounts), hasher_(hasher), audit_(audit) {}

bool PeopleService::needsFirstAdmin() { return accounts_.count() == 0; }

AdminStaff PeopleService::createFirstAdmin(AdminStaff admin,
                                           const std::string& password) {
    if (!needsFirstAdmin()) {
        throw AccessDeniedError("Setup is already done. Ask an admin to "
                                "create your account.");
    }
    AuthService::checkPasswordPolicy(password);
    fillDefaults(admin);
    admin.validate();
    adminStaff_.add(admin);

    UserAccount account;
    account.setPersonId(admin.personId());
    account.setRole(Role::Admin);
    account.setPasswordHash(hasher_.hash(password));
    account.setMustChangePassword(false);
    accounts_.add(account);

    audit_.record(account.accountId(), "FIRST_ADMIN", "admin_staff",
                  admin.personId(), admin.username());
    return admin;
}

Created<Student> PeopleService::createStudent(const Session& session,
                                              Student student) {
    AccessControl::require(session, Permission::ManagePeople);
    fillDefaults(student);
    student.setIndexNumber(""); // the repository makes it
    student.setStatus(StudentStatus::Active);
    if (student.admissionYear() == 0) {
        student.setAdmissionYear(currentYear());
    }
    student.validate();

    students_.add(student);
    std::string temporary = makeAccount(student.personId(), Role::Student);
    audit_.record(session.accountId, "CREATE", "student", student.personId(),
                  "index " + student.indexNumber());
    return {student, temporary};
}

Created<Faculty> PeopleService::createFaculty(const Session& session,
                                              Faculty faculty) {
    AccessControl::require(session, Permission::ManagePeople);
    fillDefaults(faculty);
    faculty.setStaffNumber("");
    faculty.validate();

    faculty_.add(faculty);
    std::string temporary = makeAccount(faculty.personId(), Role::Faculty);
    audit_.record(session.accountId, "CREATE", "faculty", faculty.personId(),
                  faculty.staffNumber());
    return {faculty, temporary};
}

Created<AdminStaff> PeopleService::createAdminStaff(const Session& session,
                                                    AdminStaff staff) {
    AccessControl::require(session, Permission::ManagePeople);
    fillDefaults(staff);
    staff.setStaffNumber("");
    staff.validate();

    adminStaff_.add(staff);
    std::string temporary = makeAccount(staff.personId(), Role::Admin);
    audit_.record(session.accountId, "CREATE", "admin_staff",
                  staff.personId(), staff.staffNumber());
    return {staff, temporary};
}

std::string PeopleService::createLogin(const Session& session,
                                       int personId) {
    AccessControl::require(session, Permission::ManageAccounts);
    if (accounts_.findByPersonId(personId)) {
        throw ValidationError("This person already has a login. Use "
                              "'Reset a password' instead.");
    }

    Role role = Role::Student;
    if (students_.findById(personId)) {
        role = Role::Student;
    } else if (faculty_.findById(personId)) {
        role = Role::Faculty;
    } else if (adminStaff_.findById(personId)) {
        role = Role::Admin;
    } else {
        throw NotFoundError("No person with id " + std::to_string(personId) +
                            ".");
    }

    std::string temporary = makeAccount(personId, role);
    audit_.record(session.accountId, "CREATE_LOGIN", "person", personId,
                  toString(role));
    return temporary;
}

Student PeopleService::getStudent(const Session& session, int personId) {
    AccessControl::requireSelfOr(session, personId, Permission::ManagePeople);
    std::optional<Student> student = students_.findById(personId);
    if (!student) {
        throw NotFoundError("No student with id " + std::to_string(personId) +
                            ".");
    }
    return *student;
}

Student PeopleService::getStudentByIndex(const Session& session,
                                         const std::string& indexNumber) {
    AccessControl::require(session, Permission::ManagePeople);
    std::optional<Student> student =
        students_.findByIndexNumber(validation::trim(indexNumber));
    if (!student) {
        throw NotFoundError("No student with index number " + indexNumber +
                            ".");
    }
    return *student;
}

Faculty PeopleService::getFaculty(const Session& session, int personId) {
    AccessControl::requireSelfOr(session, personId, Permission::ManagePeople);
    std::optional<Faculty> faculty = faculty_.findById(personId);
    if (!faculty) {
        throw NotFoundError("No lecturer with id " + std::to_string(personId) +
                            ".");
    }
    return *faculty;
}

AdminStaff PeopleService::getAdminStaff(const Session& session,
                                        int personId) {
    AccessControl::requireSelfOr(session, personId, Permission::ManagePeople);
    std::optional<AdminStaff> staff = adminStaff_.findById(personId);
    if (!staff) {
        throw NotFoundError("No admin staff with id " +
                            std::to_string(personId) + ".");
    }
    return *staff;
}

std::vector<Student> PeopleService::searchStudents(const Session& session,
                                                   const std::string& text,
                                                   int limit, int offset) {
    AccessControl::require(session, Permission::ManagePeople);
    return students_.search(validation::trim(text), limit, offset);
}

std::vector<Faculty> PeopleService::searchFaculty(const Session& session,
                                                  const std::string& text,
                                                  int limit, int offset) {
    AccessControl::require(session, Permission::ManagePeople);
    return faculty_.search(validation::trim(text), limit, offset);
}

std::vector<AdminStaff>
PeopleService::searchAdminStaff(const Session& session, const std::string& text,
                                int limit, int offset) {
    AccessControl::require(session, Permission::ManagePeople);
    return adminStaff_.search(validation::trim(text), limit, offset);
}

Faculty PeopleService::getFacultyByStaffNumber(const Session& session,
                                               const std::string& staffNumber) {
    AccessControl::require(session, Permission::ManagePeople);
    std::string number = validation::toUpper(validation::trim(staffNumber));
    std::optional<Faculty> faculty = faculty_.findByStaffNumber(number);
    if (!faculty) {
        throw NotFoundError("No lecturer with staff number " + number + ".");
    }
    return *faculty;
}

AdminStaff
PeopleService::getAdminStaffByStaffNumber(const Session& session,
                                          const std::string& staffNumber) {
    AccessControl::require(session, Permission::ManagePeople);
    std::string number = validation::toUpper(validation::trim(staffNumber));
    std::optional<AdminStaff> staff = adminStaff_.findByStaffNumber(number);
    if (!staff) {
        throw NotFoundError("No admin staff with staff number " + number +
                            ".");
    }
    return *staff;
}

std::unique_ptr<Person> PeopleService::findByNumber(const Session& session,
                                                    const std::string& number) {
    AccessControl::require(session, Permission::ManagePeople);
    std::string text = validation::trim(number);
    if (validation::isDigits(text, 8)) {
        return std::make_unique<Student>(getStudentByIndex(session, text));
    }
    if (validation::isStaffNumber(text, "FAC")) {
        return std::make_unique<Faculty>(getFacultyByStaffNumber(session, text));
    }
    if (validation::isStaffNumber(text, "ADM")) {
        return std::make_unique<AdminStaff>(
            getAdminStaffByStaffNumber(session, text));
    }
    throw ValidationError("Type an index number (8 digits, e.g. 47152026) or "
                          "a staff number (e.g. FAC0001 or ADM0001).");
}

void PeopleService::updateStudent(const Session& session,
                                  const Student& student) {
    AccessControl::require(session, Permission::ManagePeople);
    getStudent(session, student.personId()); // throws if it does not exist
    student.validate();
    students_.update(student);
    audit_.record(session.accountId, "UPDATE", "student", student.personId(),
                  "");
}

void PeopleService::updateFaculty(const Session& session,
                                  const Faculty& faculty) {
    AccessControl::require(session, Permission::ManagePeople);
    getFaculty(session, faculty.personId());
    faculty.validate();
    faculty_.update(faculty);
    audit_.record(session.accountId, "UPDATE", "faculty", faculty.personId(),
                  "");
}

void PeopleService::updateAdminStaff(const Session& session,
                                     const AdminStaff& staff) {
    AccessControl::require(session, Permission::ManagePeople);
    getAdminStaff(session, staff.personId());
    staff.validate();
    adminStaff_.update(staff);
    audit_.record(session.accountId, "UPDATE", "admin_staff", staff.personId(),
                  "");
}

void PeopleService::updateMyContact(const Session& session,
                                    const ContactDetails& details) {
    AccessControl::require(session, Permission::EditOwnContact);

    if (session.role == Role::Student) {
        Student me = getStudent(session, session.personId);
        me.setPhone(validation::trim(details.phone));
        me.setAddress(validation::trim(details.address));
        me.setPersonalEmail(validation::trim(details.personalEmail));
        me.validate();
        students_.update(me);
    } else if (session.role == Role::Faculty) {
        Faculty me = getFaculty(session, session.personId);
        me.setPhone(validation::trim(details.phone));
        me.validate();
        faculty_.update(me);
    } else {
        AdminStaff me = getAdminStaff(session, session.personId);
        me.setPhone(validation::trim(details.phone));
        me.validate();
        adminStaff_.update(me);
    }
    audit_.record(session.accountId, "UPDATE_CONTACT", "person",
                  session.personId, "");
}

void PeopleService::deactivatePerson(const Session& session, int personId) {
    AccessControl::require(session, Permission::ManagePeople);
    if (personId == session.personId) {
        throw ValidationError("You cannot deactivate yourself.");
    }

    if (std::optional<Student> student = students_.findById(personId)) {
        student->setActive(false);
        students_.update(*student);
    } else if (std::optional<Faculty> faculty = faculty_.findById(personId)) {
        faculty->setActive(false);
        faculty_.update(*faculty);
    } else if (std::optional<AdminStaff> staff =
                   adminStaff_.findById(personId)) {
        staff->setActive(false);
        adminStaff_.update(*staff);
    } else {
        throw NotFoundError("No person with id " + std::to_string(personId) +
                            ".");
    }
    audit_.record(session.accountId, "DEACTIVATE", "person", personId, "");
}

LoginInfo PeopleService::loginInfo(const Session& session, int personId) {
    AccessControl::require(session, Permission::ManageAccounts);
    LoginInfo info;
    std::optional<UserAccount> account = accounts_.findByPersonId(personId);
    if (!account) {
        return info;
    }
    info.hasLogin = true;
    info.accountId = account->accountId();
    info.locked = account->isLocked(nowSeconds());
    info.mustChangePassword = account->mustChangePassword();
    info.active = account->isActive();
    return info;
}

void PeopleService::fillDefaults(Person& person) {
    person.setFirstName(validation::trim(person.firstName()));
    person.setMiddleName(validation::trim(person.middleName()));
    person.setLastName(validation::trim(person.lastName()));
    person.setPreferredName(validation::trim(person.preferredName()));
    if (person.preferredName().empty()) {
        person.setPreferredName(person.firstName());
    }
    person.setActive(true);
}

std::string PeopleService::makeAccount(int personId, Role role) {
    std::string temporary = hasher_.generateTemporaryPassword();
    UserAccount account;
    account.setPersonId(personId);
    account.setRole(role);
    account.setPasswordHash(hasher_.hash(temporary));
    account.setMustChangePassword(true);
    accounts_.add(account);
    return temporary;
}

} // namespace uarms
