from cd import Diagram

def data_layer():
    d = Diagram("fig07_data", rankdir="TB", nodesep=0.3, ranksep=0.7)
    for i in ["IStudentRepository", "IFacultyRepository", "IAdminStaffRepository", "IUserAccountRepository",
              "IAuditLog", "IPasswordHasher"]:
        d.cls(i, "people", [], [], st="interface", stub=True, note="see Figure 6")
    d.cls("Repository<T>", "data", ["# db_: Database&"], ["+ Repository(db)", "/# mapRow(row): T"],
          abstract=True, st="abstract")
    d.cls("MySqlStudentRepository", "data", [], ["# mapRow(row): Student", "- findOne(where, value): optional<Student>"])
    d.cls("MySqlFacultyRepository", "data", [], ["# mapRow(row): Faculty"])
    d.cls("MySqlAdminStaffRepository", "data", [], ["# mapRow(row): AdminStaff"])
    d.cls("MySqlUserAccountRepository", "data", [], ["# mapRow(row): UserAccount",
                                                      "- findOne(where, value): optional<UserAccount>"])
    d.cls("MySqlAuditLog", "data", ["- db_: Database&"],
          ["+ record(accountId, action, entityType, entityId, details): void"])
    d.cls("Argon2PasswordHasher", "data", [], ["+ hash(password): string", "+ verify(password, storedHash): bool",
                                               "+ generateTemporaryPassword(): string", "_+ libraryVersion(): string"])
    d.cls("Database", "data", ["- config_: Config", "- connection_: unique_ptr<sql::Connection>"],
          ["+ Database(config)", "+ connect(): sql::Connection&", "+ serverVersion(): string", "+ config(): Config"])
    d.cls("Config", "data", ['+ host: string = "127.0.0.1"', "+ port: int = 3306", '+ user: string = "uarms_app"',
                             "+ password: string", '+ schema: string = "uarms"'],
          ["_+ load(path): Config", "_+ loadDefault(): Config", "+ url(): string"], st="struct")
    d.cls("Transaction", "data", ["- connection_: sql::Connection&", "- finished_: bool"],
          ["+ Transaction(db)", "+ ~Transaction()", "+ commit(): void"])
    d.cls("SqlHelpers", "data", [], ["+ prepare(db, query): unique_ptr<PreparedStatement>",
                                     "+ runQuery(statement): unique_ptr<ResultSet>",
                                     "+ getString(row, column): string", "+ getInt(row, column): int",
                                     "+ getInt64(row, column): int64", "+ getBool(row, column): bool",
                                     "+ setOptionalString(statement, index, value): void",
                                     "+ setOptionalInt(statement, index, value): void",
                                     "+ lastInsertId(db): int", "+ rethrowDb(error, context): void"], st="utility")
    d.cls("PersonRows", "data", ["+ kPersonColumns: string"],
          ["+ readPerson(row, person): void", "+ takeNextNumber(connection, counterName): int",
           "+ insertPerson(connection, person): int", "+ updatePerson(connection, person): void",
           "+ likePattern(text): string"], st="utility")
    d.cls("sql::Connection", "ext", [], [], stub=True, note="MySQL Connector/C++")
    d.raw.append('{rank=same; ' + " ".join(d.key(x) for x in ["IAuditLog", "IPasswordHasher", "IStudentRepository",
        "IFacultyRepository", "IAdminStaffRepository", "IUserAccountRepository", "Repository<T>"]) + '}')
    pairs = [("MySqlStudentRepository", "IStudentRepository", "Student"),
             ("MySqlFacultyRepository", "IFacultyRepository", "Faculty"),
             ("MySqlAdminStaffRepository", "IAdminStaffRepository", "AdminStaff"),
             ("MySqlUserAccountRepository", "IUserAccountRepository", "UserAccount")]
    for impl, iface, t in pairs:
        d.realize(impl, iface)
    d.realize("MySqlAuditLog", "IAuditLog")
    d.realize("Argon2PasswordHasher", "IPasswordHasher")
    for impl, iface, t in pairs:
        d.edges.append((d.key("Repository<T>"), d.key(impl),
                        dict(dir="back", arrowtail="onormal", arrowsize="1.3", label=f"T = {t}")))
    d.assoc("Repository<T>", "Database", "uses", None, "1", nav=True)
    d.assoc("MySqlAuditLog", "Database", "uses", None, "1", nav=True)
    d.compose("Database", "Config", "1")
    d.compose("Database", "sql::Connection", "0..1")
    d.dep("Transaction", "Database", "use")
    for r in ["MySqlStudentRepository", "MySqlFacultyRepository", "MySqlAdminStaffRepository"]:
        d.dep(r, "PersonRows", "use")
    d.raw.append('{rank=same; ' + " ".join(d.key(x) for x in ["Database", "Transaction", "SqlHelpers", "PersonRows"]) + '}')
    d.raw.append('{rank=same; ' + " ".join(d.key(x) for x in ["Config", "sql::Connection"]) + '}')
    return d

def app_services():
    d = Diagram("fig08_appservices", rankdir="LR", nodesep=0.22, ranksep=1.3)
    d.cls("AppServices", "data", ["- db_: Database"],
          ["+ AppServices(config)", "+ ~AppServices()", "+ auth(): AuthService&", "+ people(): PeopleService&",
           "+ academics(): AcademicService&", "+ registration(): RegistrationService&",
           "+ grading(): GradingService&", "+ fees(): FeeService&", "+ transcripts(): TranscriptService&",
           "+ graduation(): GraduationService&", "+ database(): Database&"],
          note="composition root: builds and owns everything")
    d.cls("Database", "data", [], [], stub=True, note="see Figure 7")
    svc = [("AuthService", "people", "Figure 6"), ("PeopleService", "people", "Figure 6"),
           ("AcademicService", "academics", "Figure 10"), ("RegistrationService", "academics", "Figure 10"),
           ("GradingService", "records", "Figure 12"), ("FeeService", "records", "Figure 12"),
           ("TranscriptService", "records", "Figure 12"), ("GraduationService", "records", "Figure 12")]
    for n, m, f in svc:
        d.cls(n, m, [], [], stub=True, note="see " + f)
    repos = [("MySqlStudentRepository", "people"), ("MySqlFacultyRepository", "people"),
             ("MySqlAdminStaffRepository", "people"), ("MySqlUserAccountRepository", "people"),
             ("Argon2PasswordHasher", "people"), ("MySqlAuditLog", "people"),
             ("MySqlDepartmentRepository", "academics"), ("MySqlProgrammeRepository", "academics"),
             ("MySqlCourseRepository", "academics"), ("MySqlSemesterRepository", "academics"),
             ("MySqlOfferingRepository", "academics"), ("MySqlEnrollmentRepository", "academics"),
             ("MySqlGradeRepository", "records"), ("MySqlFeeRepository", "records")]
    for n, m in repos:
        d.cls(n, "data", [], [], stub=True)
    d.cluster("svc", "Services (UARMSCore)", "common", [n for n, m, f in svc] )
    d.cluster("rep", "Repositories (UARMSData)", "data", [n for n, m in repos])
    d.compose("AppServices", "Database", "1")
    for n, m, f in svc:
        d.compose("AppServices", n, "1")
    for n, m in repos:
        d.compose("AppServices", n, "1")
    return d

if __name__ == "__main__":
    import sys
    for f in [data_layer, app_services]:
        f().render(sys.argv[1])
