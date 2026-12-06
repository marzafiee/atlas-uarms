// Atlas UARMS tests for the People module. No MySQL needed: the
// services are tested with small in-memory fakes of the interfaces.
// Run it: it prints PASS or FAIL for each check and a total.
// Owner: Inez. Suzie and Favour: add your own test functions below and
// call them from main().

#include "common/AccessControl.h"
#include "common/Exceptions.h"
#include "common/Validation.h"
#include "people/ActivityService.h"
#include "people/Argon2PasswordHasher.h"
#include "people/AuthService.h"
#include "people/PeopleService.h"
#include "people/Student.h"
#include "people/UserAccount.h"
#include "people/Username.h"

#include <iostream>
#include <map>
#include <string>

using namespace uarms;

namespace {

int passed = 0;
int failed = 0;

void check(bool condition, const std::string& name) {
    if (condition) {
        ++passed;
        std::cout << "PASS  " << name << "\n";
    } else {
        ++failed;
        std::cout << "FAIL  " << name << "\n";
    }
}

// Runs code that SHOULD throw ExceptionType.
template <typename ExceptionType, typename Code>
void checkThrows(Code code, const std::string& name) {
    try {
        code();
        check(false, name);
    } catch (const ExceptionType&) {
        check(true, name);
    } catch (...) {
        check(false, name + " (wrong exception type)");
    }
}

// ---- In-memory fakes --------------------------------------------------

class FakeAccounts : public IUserAccountRepository {
  public:
    std::map<int, UserAccount> rows;

    std::optional<UserAccount> findByUsername(const std::string& name) override {
        for (auto& pair : rows) {
            if (pair.second.username() == name) {
                return pair.second;
            }
        }
        return std::nullopt;
    }
    std::optional<UserAccount> findById(int id) override {
        auto it = rows.find(id);
        if (it == rows.end()) {
            return std::nullopt;
        }
        return it->second;
    }
    std::optional<UserAccount> findByPersonId(int personId) override {
        for (auto& pair : rows) {
            if (pair.second.personId() == personId) {
                return pair.second;
            }
        }
        return std::nullopt;
    }
    int add(UserAccount& account) override {
        int id = static_cast<int>(rows.size()) + 1;
        account.setAccountId(id);
        rows[id] = account;
        return id;
    }
    void update(const UserAccount& account) override {
        rows[account.accountId()] = account;
    }
    int count() override { return static_cast<int>(rows.size()); }
};

// Not secure, only for tests: fast and predictable.
class FakeHasher : public IPasswordHasher {
  public:
    std::string hash(const std::string& password) const override {
        return "hashed:" + password;
    }
    bool verify(const std::string& password,
                const std::string& storedHash) const override {
        return storedHash == "hashed:" + password;
    }
    std::string generateTemporaryPassword() const override {
        return "Temp1234";
    }
};

class FakeAudit : public IAuditLog {
  public:
    std::map<std::string, int> actions; // action -> how many times
    std::string lastEntity;             // record type of the last row

    void record(int, const std::string& action, const std::string& entity,
                int, const std::string&) override {
        ++actions[action];
        lastEntity = entity;
    }
};

// PeopleService needs all three people repositories. The admin staff
// tests only use admin staff, so students and faculty are empty.
class FakeStudents : public IStudentRepository {
  public:
    std::optional<Student> findById(int) override { return std::nullopt; }
    std::optional<Student> findByIndexNumber(const std::string&) override {
        return std::nullopt;
    }
    std::vector<Student> search(const std::string&, int, int) override {
        return {};
    }
    int add(Student&) override { return 0; }
    void update(const Student&) override {}
};

class FakeFaculty : public IFacultyRepository {
  public:
    std::optional<Faculty> findById(int) override { return std::nullopt; }
    std::optional<Faculty> findByStaffNumber(const std::string&) override {
        return std::nullopt;
    }
    std::vector<Faculty> search(const std::string&, int, int) override {
        return {};
    }
    int add(Faculty&) override { return 0; }
    void update(const Faculty&) override {}
};

class FakeAdminStaff : public IAdminStaffRepository {
  public:
    std::map<int, AdminStaff> rows; // person id -> row

    std::optional<AdminStaff> findById(int id) override {
        auto it = rows.find(id);
        if (it == rows.end()) {
            return std::nullopt;
        }
        return it->second;
    }
    std::optional<AdminStaff> findByStaffNumber(const std::string&) override {
        return std::nullopt;
    }
    std::vector<AdminStaff> search(const std::string&, int, int) override {
        return {};
    }
    int add(AdminStaff&) override { return 0; }
    void update(const AdminStaff& staff) override {
        rows[staff.personId()] = staff;
    }
};

// Keeps audit rows in a list, oldest first. It does not override
// search(), so the tests also cover the simple search() in IAuditReader.
class FakeAuditReader : public IAuditReader {
  public:
    std::vector<AuditEntry> rows;

    std::vector<AuditEntry> latest(int limit) override {
        std::vector<AuditEntry> newest(rows.rbegin(), rows.rend());
        if (static_cast<int>(newest.size()) > limit) {
            newest.resize(limit);
        }
        return newest;
    }
    std::vector<AuditEntry> signInsFor(int, int) override { return {}; }
};

UserAccount makeAccount(int personId, Role role, const std::string& username,
                        const std::string& password) {
    UserAccount account;
    account.setPersonId(personId);
    account.setRole(role);
    account.setPasswordHash("hashed:" + password);
    account.setMustChangePassword(false);
    account.setPersonInfo(username, "Test User", true);
    return account;
}

Student validStudent() {
    Student s;
    s.setFirstName("Ama");
    s.setLastName("Mensah");
    s.setPreferredName("Ama");
    s.setDateOfBirth("2007-05-14");
    s.setGender(Gender::Female);
    s.setNationality("Ghanaian");
    s.setAdmissionYear(2026);
    return s;
}

// ---- Tests ------------------------------------------------------------

void testAccessControl() {
    check(AccessControl::can(Role::Admin, Permission::ManagePeople),
          "admin can manage people");
    check(!AccessControl::can(Role::Student, Permission::ManagePeople),
          "student cannot manage people");
    check(!AccessControl::can(Role::Faculty, Permission::ManageAccounts),
          "faculty cannot manage accounts");
    check(AccessControl::can(Role::Faculty, Permission::EnterGrades),
          "faculty can enter grades");
    check(AccessControl::can(Role::Student, Permission::RegisterSelf),
          "student can register self");

    Session student;
    student.personId = 3;
    student.role = Role::Student;
    checkThrows<AccessDeniedError>(
        [&] { AccessControl::require(student, Permission::ManageFees); },
        "require() blocks a student from managing fees");
    checkThrows<AccessDeniedError>(
        [&] {
            AccessControl::requireSelfOr(student, 4, Permission::ManagePeople);
        },
        "a student cannot open another student's record");
    AccessControl::requireSelfOr(student, 3, Permission::ManagePeople);
    check(true, "a student can open their own record");

    Session nobody; // personId 0 = not logged in
    checkThrows<AccessDeniedError>(
        [&] { AccessControl::require(nobody, Permission::ViewCatalogue); },
        "not logged in is blocked");
}

void testUserAccountLockout() {
    UserAccount account;
    DateTime now = 1000000;
    for (int i = 1; i <= 4; ++i) {
        check(!account.recordFailedLogin(now), "failed login " +
                                                  std::to_string(i) +
                                                  " does not lock");
    }
    check(account.recordFailedLogin(now), "5th failed login locks");
    check(account.isLocked(now + 60), "still locked after 1 minute");
    check(!account.isLocked(now + UserAccount::kLockSeconds + 1),
          "unlocked after 15 minutes");
    account.unlock();
    check(!account.isLocked(now) && account.failedAttempts() == 0,
          "unlock() clears the lock");
}

void testValidation() {
    check(validation::isDate("2024-02-29"), "2024-02-29 is a date (leap)");
    check(!validation::isDate("2023-02-29"), "2023-02-29 is not a date");
    check(!validation::isDate("14/05/2007"), "14/05/2007 is rejected");
    check(validation::isEmail("ama@gmail.com"), "valid email accepted");
    check(!validation::isEmail("ama.gmail.com"), "email without @ rejected");
    check(validation::isPhone("+233 24 123 4567"), "Ghana phone accepted");
    check(!validation::isPhone("12ab"), "bad phone rejected");
    check(validation::trim("  Ama \n") == "Ama", "trim()");
    check(validation::isStaffNumber("FAC0001", "FAC"), "FAC0001 is a staff number");
    check(validation::isStaffNumber("adm0012", "ADM"), "adm0012 accepted (any case)");
    check(!validation::isStaffNumber("FAC01", "FAC"), "FAC01 rejected (4 digits)");
    check(!validation::isStaffNumber("ADM0001", "FAC"), "ADM0001 is not a FAC number");
    check(validation::toUpper("fac0001") == "FAC0001", "toUpper()");
}

void testUsername() {
    check(baseUsername("Ama", "Mensah") == "ama.mensah",
          "username ama.mensah");
    check(baseUsername("Kofi", "Owusu-Ansah") == "kofi.owusuansah",
          "username drops the dash");
    check(numberedUsername("ama.mensah", 2) == "ama.mensah2",
          "second Ama Mensah gets ama.mensah2");
}

void testStudent() {
    Student s = validStudent();
    s.validate();
    check(true, "a valid student passes validate()");
    check(s.graduationYear() == 2030, "admitted 2026 graduates 2030");

    Student badDate = validStudent();
    badDate.setDateOfBirth("2007-13-01");
    checkThrows<ValidationError>([&] { badDate.validate(); },
                                 "month 13 is rejected");

    Student noName = validStudent();
    noName.setFirstName("   ");
    checkThrows<ValidationError>([&] { noName.validate(); },
                                 "empty first name is rejected");

    Student badEmail = validStudent();
    badEmail.setPersonalEmail("not-an-email");
    checkThrows<ValidationError>([&] { badEmail.validate(); },
                                 "bad personal email is rejected");
}

void testPasswordPolicy() {
    AuthService::checkPasswordPolicy("atlas2026");
    check(true, "atlas2026 meets the policy");
    checkThrows<ValidationError>(
        [] { AuthService::checkPasswordPolicy("short1"); },
        "6 characters is too short");
    checkThrows<ValidationError>(
        [] { AuthService::checkPasswordPolicy("lettersonly"); },
        "a password needs a number");
}

void testArgon2() {
    data::Argon2PasswordHasher hasher;
    std::string hash = hasher.hash("Secret123");
    check(hash.rfind("$argon2id$", 0) == 0, "hash is Argon2id");
    check(hash != "Secret123", "hash is not the password");
    check(hasher.verify("Secret123", hash), "right password verifies");
    check(!hasher.verify("Secret124", hash), "wrong password fails");
    check(hasher.hash("Secret123") != hash, "same password, new salt");
    std::string temporary = hasher.generateTemporaryPassword();
    check(temporary.size() == 12, "temporary password has 12 characters");
}

void testAuthService() {
    FakeAccounts accounts;
    FakeHasher hasher;
    FakeAudit audit;
    UserAccount ama = makeAccount(1, Role::Student, "ama.mensah", "Atlas2026");
    accounts.add(ama);
    AuthService auth(accounts, hasher, audit);

    Session session = auth.login("ama.mensah", "Atlas2026");
    check(session.personId == 1 && session.role == Role::Student,
          "login returns the right session");
    check(audit.actions["LOGIN_OK"] == 1, "successful login is audited");

    std::string unknownMessage;
    std::string wrongMessage;
    try {
        auth.login("nobody", "Atlas2026");
    } catch (const AuthError& e) {
        unknownMessage = e.what();
    }
    try {
        auth.login("ama.mensah", "wrong1234");
    } catch (const AuthError& e) {
        wrongMessage = e.what();
    }
    check(!unknownMessage.empty() && unknownMessage == wrongMessage,
          "unknown user and wrong password give the same message");

    for (int i = 0; i < 4; ++i) { // 1 wrong already, 4 more = 5
        try {
            auth.login("ama.mensah", "wrong1234");
        } catch (const AuthError&) {
        }
    }
    check(audit.actions["LOCKOUT"] == 1, "5 wrong passwords lock the account");
    checkThrows<AuthError>([&] { auth.login("ama.mensah", "Atlas2026"); },
                           "even the right password fails while locked");

    // An admin unlocks the account.
    UserAccount admin = makeAccount(9, Role::Admin, "admin.user", "Admin2026");
    accounts.add(admin);
    Session adminSession = auth.login("admin.user", "Admin2026");
    auth.unlockAccount(adminSession, 1);
    check(auth.login("ama.mensah", "Atlas2026").personId == 1,
          "login works again after unlock");

    checkThrows<AccessDeniedError>([&] { auth.unlockAccount(session, 1); },
                                   "a student cannot unlock accounts");

    std::string temporary = auth.resetPassword(adminSession, 1);
    Session afterReset = auth.login("ama.mensah", temporary);
    check(afterReset.mustChangePassword,
          "after a reset the user must change their password");
    auth.changePassword(afterReset, temporary, "NewPass2026");
    check(!afterReset.mustChangePassword &&
              auth.login("ama.mensah", "NewPass2026").personId == 1,
          "changePassword() works and clears the flag");

    UserAccount gone = makeAccount(5, Role::Student, "yaw.boateng", "Yaw12345");
    gone.setPersonInfo("yaw.boateng", "Yaw Boateng", false); // deactivated
    accounts.add(gone);
    checkThrows<AuthError>([&] { auth.login("yaw.boateng", "Yaw12345"); },
                           "a deactivated person cannot log in");
}

void testEditAdminStaff() {
    FakeStudents students;
    FakeFaculty faculty;
    FakeAdminStaff adminStaff;
    FakeAccounts accounts;
    FakeHasher hasher;
    FakeAudit audit;
    PeopleService people(students, faculty, adminStaff, accounts, hasher,
                         audit);

    Session admin;
    admin.personId = 1;
    admin.accountId = 1;
    admin.role = Role::Admin;
    Session student;
    student.personId = 2;
    student.accountId = 2;
    student.role = Role::Student;

    AdminStaff kofi;
    kofi.setPersonId(8);
    kofi.setFirstName("Kofi");
    kofi.setLastName("Boateng");
    kofi.setPreferredName("Kofi");
    kofi.setStaffNumber("ADM0001");
    kofi.setJobTitle("Registrar");
    kofi.setUnit("Registry");
    adminStaff.rows[8] = kofi;

    AdminStaff changed = kofi;
    changed.setJobTitle("Senior Registrar");
    changed.setOffice("Room 12");
    people.updateAdminStaff(admin, changed);
    check(adminStaff.rows[8].jobTitle() == "Senior Registrar" &&
              adminStaff.rows[8].office() == "Room 12",
          "admin can edit an admin staff member");
    check(audit.actions["UPDATE"] == 1 && audit.lastEntity == "admin_staff",
          "editing admin staff is written to the audit log");

    checkThrows<AccessDeniedError>(
        [&] { people.updateAdminStaff(student, changed); },
        "a student cannot edit admin staff");

    AdminStaff noTitle = kofi;
    noTitle.setJobTitle("");
    checkThrows<ValidationError>(
        [&] { people.updateAdminStaff(admin, noTitle); },
        "admin staff without a job title is rejected");

    AdminStaff nobody = kofi;
    nobody.setPersonId(99);
    checkThrows<NotFoundError>(
        [&] { people.updateAdminStaff(admin, nobody); },
        "editing someone who does not exist fails");
}

void testAuditLogScreen() {
    FakeAuditReader reader;
    ActivityService activity(reader);

    // 30 sign-ins: every third one failed, so 10 failures.
    for (int i = 1; i <= 30; ++i) {
        AuditEntry entry;
        entry.logId = i;
        entry.action = (i % 3 == 0) ? "LOGIN_FAIL" : "LOGIN_OK";
        entry.actorName = "Ama Mensah";
        reader.rows.push_back(entry);
    }

    Session admin;
    admin.personId = 1;
    admin.accountId = 1;
    admin.role = Role::Admin;
    Session student;
    student.personId = 2;
    student.accountId = 2;
    student.role = Role::Student;

    std::vector<AuditEntry> page1 = activity.history(admin, "", 25, 0);
    check(page1.size() == 25 && page1[0].logId == 30,
          "audit log: page 1 has 25 rows, newest first");

    std::vector<AuditEntry> page2 = activity.history(admin, "", 25, 25);
    check(page2.size() == 5 && page2[0].logId == 5,
          "audit log: page 2 has the last 5 rows");

    std::vector<AuditEntry> fails =
        activity.history(admin, "  LOGIN_FAIL ", 25, 0);
    check(fails.size() == 10 && fails[0].logId == 30,
          "audit log: search finds only failed sign-ins");

    checkThrows<AccessDeniedError>(
        [&] { activity.history(student, "", 25, 0); },
        "a student cannot open the audit log");
}

} // namespace

// Suzie's tests, in AcademicsTests.cpp. They add to passed and failed.
void testAcademics(int& passed, int& failed);
void testRecords(int& passed, int& failed);
// Inez: tests for the C++ features from the course, in FeatureTests.cpp.
void testLanguageFeatures(int& passed, int& failed);

int main() {
    std::cout << "Atlas UARMS tests\n\n";
    testAccessControl();
    testUserAccountLockout();
    testValidation();
    testUsername();
    testStudent();
    testPasswordPolicy();
    testArgon2();
    testAuthService();
    testEditAdminStaff();
    testAuditLogScreen();
    testAcademics(passed, failed); // Suzie: AcademicsTests.cpp
    testRecords(passed, failed);   // Favour: RecordsTests.cpp
    testLanguageFeatures(passed, failed); // Inez: FeatureTests.cpp

    std::cout << "\n" << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
