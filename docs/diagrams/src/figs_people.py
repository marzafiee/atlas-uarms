from cd import Diagram

def common():
    d = Diagram("fig04_common", rankdir="TB", nodesep=0.5, ranksep=0.7)
    d.cls("Session", "common", ["+ personId: int", "+ accountId: int", "+ displayName: string",
                                 "+ role: Role", "+ mustChangePassword: bool"], [], st="struct")
    d.cls("AccessControl", "common", [], ["_+ can(role, permission): bool",
                                          "_+ require(session, permission): void",
                                          "_+ requireSelfOr(session, personId, permission): void"])
    d.enum("Role", "common", ["Student", "Faculty", "Admin"])
    d.enum("Permission", "common", ["ManagePeople", "ManageAccounts", "ViewOwnProfile", "EditOwnContact",
                                     "ChangeOwnPassword", "ViewAuditLog", "ViewCatalogue", "ManageAcademics",
                                     "RegisterSelf", "ManageRegistrations", "ViewClassList", "EnterGrades",
                                     "ManageFees", "ViewOwnFees", "ViewOwnTranscript", "ViewAnyTranscript",
                                     "ViewGraduatingList"])
    d.cls("validation", "common", [], ["+ trim(text): string", "+ toLower(text): string", "+ toUpper(text): string",
                                       "+ required(text, field, maxLength): void",
                                       "+ optional(text, field, maxLength): void",
                                       "+ isDate(text): bool", "+ isEmail(text): bool", "+ isPhone(text): bool",
                                       "+ isDigits(text, count): bool", "+ isStaffNumber(text, prefix): bool"],
          st="utility")
    d.cls("DateTime", "common", ["+ DateTime = std::time_t", "+ Date = std::string"],
          ["+ nowSeconds(): DateTime", "+ currentYear(): int"], st="utility")
    d.cls("std::runtime_error", "ext", [], [], stub=True, note="C++ standard library")
    d.cls("UarmsException", "common", [], ["+ UarmsException(message)", "+ what(): string"])
    for n in ["ValidationError", "NotFoundError", "AccessDeniedError", "AuthError"]:
        d.cls(n, "common", [], [])
    d.cls("DatabaseError", "common", ["- code_: int"], ["+ DatabaseError(message, code)", "+ code(): int"])

    d.cluster("common", "UARMSCore / common  (Inez)", "common",
              ["Session", "AccessControl", "Role", "Permission", "validation", "DateTime", "UarmsException",
               "ValidationError", "NotFoundError", "AccessDeniedError", "AuthError", "DatabaseError"])
    d.inherit("UarmsException", "std::runtime_error")
    for n in ["ValidationError", "NotFoundError", "AccessDeniedError", "AuthError", "DatabaseError"]:
        d.inherit(n, "UarmsException")
    d.dep("AccessControl", "Session", "use")
    d.dep("AccessControl", "Permission", "use")
    d.dep("AccessControl", "Role", "use")
    d.dep("Session", "Role")
    d.dep("AccessControl", "AccessDeniedError", "throws")
    d.dep("validation", "ValidationError", "throws")
    return d

def people():
    d = Diagram("fig05_people", rankdir="TB", nodesep=0.75, ranksep=0.75)
    d.cls("Person", "people",
          ["- personId_: int", "- firstName_: string", "- middleName_: string", "- lastName_: string",
           "- preferredName_: string", "- username_: string", "- schoolEmail_: string", "- phone_: string",
           "- active_: bool"],
          ["/+ personType(): PersonType", "+ validate(): void", "+ fullName(): string", "+ displayName(): string"],
          abstract=True, st="abstract")
    d.cls("Student", "people",
          ["_+ kProgrammeYears: int = 4", "- indexNumber_: string", "- dateOfBirth_: Date", "- gender_: Gender",
           "- nationality_: string", "- address_: string", "- personalEmail_: string", "- guardianName_: string",
           "- guardianPhone_: string", "- previousSchool_: string", "- entryQualification_: string",
           "- programmeId_: int", "- admissionYear_: int", "- status_: StudentStatus"],
          ["+ personType(): PersonType", "+ validate(): void", "+ graduationYear(): int"])
    d.cls("Faculty", "people",
          ["- staffNumber_: string", "- title_: string", "- academicRank_: string", "- departmentId_: int",
           "- specialization_: string", "- office_: string"],
          ["+ personType(): PersonType", "+ validate(): void"])
    d.cls("AdminStaff", "people",
          ["- staffNumber_: string", "- jobTitle_: string", "- unit_: string", "- hireDate_: Date",
           "- office_: string"],
          ["+ personType(): PersonType", "+ validate(): void"])
    d.cls("UserAccount", "people",
          ["_+ kMaxFailedAttempts: int = 5", "_+ kLockSeconds: DateTime = 900",
           "- accountId_: int", "- personId_: int", "- role_: Role", "- passwordHash_: string",
           "- mustChangePassword_: bool", "- failedAttempts_: int", "- lockedUntil_: DateTime",
           "- lastLoginAt_: DateTime", "- active_: bool", "- username_: string", "- displayName_: string",
           "- personActive_: bool"],
          ["+ isLocked(now): bool", "+ recordFailedLogin(now): bool", "+ recordSuccessfulLogin(now): void",
           "+ unlock(): void", "+ setPersonInfo(username, displayName, personActive): void"])
    d.enum("PersonType", "people", ["Student", "Faculty", "Admin"])
    d.enum("StudentStatus", "people", ["Active", "Suspended", "Withdrawn", "Graduated"])
    d.enum("Gender", "people", ["Male", "Female"])
    d.cls("Role", "common", [], [], stub=True, note="see Figure 4")
    d.cls("Programme", "academics", [], [], stub=True, note="see Figure 9")
    d.cls("Department", "academics", [], [], stub=True, note="see Figure 9")
    d.cluster("people", "UARMSCore / people  (Inez)", "people",
              ["Person", "Student", "Faculty", "AdminStaff", "UserAccount", "PersonType", "StudentStatus", "Gender"])
    for c in ["Student", "Faculty", "AdminStaff"]:
        d.inherit(c, "Person")
    d.assoc("Person", "UserAccount", "logs in with", "1", "0..1", constraint="false", labelangle="-35", labeldistance="1.6")
    d.dep("Person", "PersonType")
    d.dep("Student", "StudentStatus")
    d.dep("Student", "Gender")
    d.dep("UserAccount", "Role")
    d.assoc("Student", "Programme", "studies in", "*", "0..1")
    d.assoc("Faculty", "Department", "works in", "*", "0..1")
    return d

def services():
    d = Diagram("fig06_people_services", rankdir="LR", nodesep=0.3, ranksep=1.1)
    d.cls("AuthService", "people",
          ["- accounts_: IUserAccountRepository&", "- hasher_: IPasswordHasher&", "- audit_: IAuditLog&",
           "_+ kGenericLoginError: string"],
          ["+ AuthService(accounts, hasher, audit)", "+ login(username, password): Session",
           "+ logout(session): void", "+ changePassword(session, oldPassword, newPassword): void",
           "+ unlockAccount(session, accountId): void", "+ resetPassword(session, accountId): string",
           "+ accountIdFor(session, username): int", "_+ checkPasswordPolicy(password): void",
           "- loadAccount(accountId): UserAccount"])
    d.cls("PeopleService", "people",
          ["- students_: IStudentRepository&", "- faculty_: IFacultyRepository&",
           "- adminStaff_: IAdminStaffRepository&", "- accounts_: IUserAccountRepository&",
           "- hasher_: IPasswordHasher&", "- audit_: IAuditLog&"],
          ["+ needsFirstAdmin(): bool", "+ createFirstAdmin(admin, password): AdminStaff",
           "+ createStudent(session, student): Created&lt;Student&gt;".replace("&lt;", "<").replace("&gt;", ">"),
           "+ createFaculty(session, faculty): Created<Faculty>",
           "+ createAdminStaff(session, staff): Created<AdminStaff>",
           "+ createLogin(session, personId): string",
           "+ getStudent(session, personId): Student", "+ getStudentByIndex(session, indexNumber): Student",
           "+ getFaculty(session, personId): Faculty", "+ getAdminStaff(session, personId): AdminStaff",
           "+ getFacultyByStaffNumber(session, staffNumber): Faculty",
           "+ getAdminStaffByStaffNumber(session, staffNumber): AdminStaff",
           "+ findByNumber(session, number): unique_ptr<Person>",
           "+ searchStudents(session, text, limit, offset): vector<Student>",
           "+ searchFaculty(session, text, limit, offset): vector<Faculty>",
           "+ searchAdminStaff(session, text, limit, offset): vector<AdminStaff>",
           "+ updateStudent(session, student): void", "+ updateFaculty(session, faculty): void",
           "+ updateMyContact(session, details): void", "+ deactivatePerson(session, personId): void",
           "_- fillDefaults(person): void", "- makeAccount(personId, role): string"])
    d.cls("Created<T>", "people", ["+ person: T", "+ temporaryPassword: string"], [], st="struct")
    d.cls("ContactDetails", "people", ["+ phone: string", "+ address: string", "+ personalEmail: string"], [], st="struct")
    d.cls("Username", "people", [], ["+ baseUsername(preferredName, lastName): string",
                                     "+ numberedUsername(base, number): string"], st="utility")
    d.cls("IStudentRepository", "people", [], ["+ findById(personId): optional<Student>",
          "+ findByIndexNumber(indexNumber): optional<Student>", "+ search(text, limit, offset): vector<Student>",
          "+ add(student): int", "+ update(student): void"], st="interface")
    d.cls("IFacultyRepository", "people", [], ["+ findById(personId): optional<Faculty>",
          "+ findByStaffNumber(staffNumber): optional<Faculty>", "+ search(text, limit, offset): vector<Faculty>",
          "+ add(faculty): int", "+ update(faculty): void"], st="interface")
    d.cls("IAdminStaffRepository", "people", [], ["+ findById(personId): optional<AdminStaff>",
          "+ findByStaffNumber(staffNumber): optional<AdminStaff>",
          "+ search(text, limit, offset): vector<AdminStaff>", "+ add(staff): int", "+ update(staff): void"],
          st="interface")
    d.cls("IUserAccountRepository", "people", [], ["+ findByUsername(username): optional<UserAccount>",
          "+ findById(accountId): optional<UserAccount>", "+ findByPersonId(personId): optional<UserAccount>",
          "+ add(account): int", "+ update(account): void", "+ count(): int"], st="interface")
    d.cls("IPasswordHasher", "people", [], ["+ hash(password): string", "+ verify(password, storedHash): bool",
          "+ generateTemporaryPassword(): string"], st="interface")
    d.cls("IAuditLog", "people", [], ["+ record(accountId, action, entityType, entityId, details): void"],
          st="interface")
    d.cls("Session", "common", [], [], stub=True, note="see Figure 4")
    d.cls("AccessControl", "common", [], [], stub=True, note="see Figure 4")
    d.cluster("people", "UARMSCore / people  (Inez)", "people",
              ["AuthService", "PeopleService", "Created<T>", "ContactDetails", "Username",
               "IStudentRepository", "IFacultyRepository", "IAdminStaffRepository", "IUserAccountRepository",
               "IPasswordHasher", "IAuditLog"])
    for i in ["IUserAccountRepository", "IPasswordHasher", "IAuditLog"]:
        d.assoc("AuthService", i, None, None, "1", nav=True)
    for i in ["IStudentRepository", "IFacultyRepository", "IAdminStaffRepository", "IUserAccountRepository",
              "IPasswordHasher", "IAuditLog"]:
        d.assoc("PeopleService", i, None, None, "1", nav=True)
    d.dep("AuthService", "Session", "create")
    d.dep("AuthService", "AccessControl", "use")
    d.dep("PeopleService", "AccessControl", "use")
    d.dep("PeopleService", "Created<T>", "create")
    d.dep("PeopleService", "ContactDetails", "use")
    d.dep("PeopleService", "Username", "use")
    return d

if __name__ == "__main__":
    import sys
    for f in [common, people, services]:
        f().render(sys.argv[1])
