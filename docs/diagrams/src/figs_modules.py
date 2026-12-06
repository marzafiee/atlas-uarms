from cd import Diagram

# ---------------- Academics (Suzie) ----------------
def academics():
    d = Diagram("fig09_academics", rankdir="TB", nodesep=0.5, ranksep=0.8)
    d.cls("Department", "academics", ["- departmentId_: int", "- code_: string", "- name_: string", "- isActive_: bool"],
          ["+ validate(): void"])
    d.cls("Programme", "academics", ["_+ kDefaultCreditsRequired: double = 33.5", "_+ kDefaultDurationYears: int = 4",
                                     "- programmeId_: int", "- code_: string", "- name_: string",
                                     "- departmentId_: int", "- durationYears_: int", "- creditsRequired_: double",
                                     "- isActive_: bool"], ["+ validate(): void"])
    d.cls("Course", "academics", ["- courseId_: int", "- code_: string", "- title_: string", "- credits_: double",
                                  "- departmentId_: int", "- isActive_: bool"], ["+ validate(): void"])
    d.cls("Semester", "academics", ["- semesterId_: int", "- name_: string", "- startDate_: Date", "- endDate_: Date",
                                    "- isCurrent_: bool", "- isActive_: bool"],
          ["+ contains(date): bool", "+ validate(): void"])
    d.cls("CourseOffering", "academics", ["- offeringId_: int", "- courseId_: int", "- semesterId_: int",
                                          "- lecturerId_: optional<int>", "- capacity_: int", "- isActive_: bool"],
          ["+ hasLecturer(): bool", "+ assignLecturer(lecturerId): void", "+ removeLecturer(): void",
           "+ isTaughtBy(personId): bool", "+ isFull(enrolled): bool", "+ seatsLeft(enrolled): int",
           "+ validate(): void"])
    d.cls("Enrollment", "academics", ["- enrollmentId_: int", "- studentId_: int", "- offeringId_: int",
                                      "- status_: EnrollmentStatus", "- enrolledAt_: string"],
          ["+ isEnrolled(): bool", "+ drop(): void", "+ reEnroll(): void", "+ validate(): void"])
    d.enum("EnrollmentStatus", "academics", ["Enrolled", "Dropped"])
    d.cls("Student", "people", [], [], stub=True, note="see Figure 5")
    d.cls("Faculty", "people", [], [], stub=True, note="see Figure 5")
    d.cluster("acad", "UARMSCore / academics  (Suzie)", "academics",
              ["Department", "Programme", "Course", "Semester", "CourseOffering", "Enrollment", "EnrollmentStatus"])
    d.assoc("Department", "Programme", "offers", "1", "*")
    d.assoc("Department", "Course", "owns", "1", "*")
    d.assoc("Course", "CourseOffering", "is run as", "1", "*")
    d.assoc("Semester", "CourseOffering", "runs", "1", "*")
    d.assoc("CourseOffering", "Enrollment", "has", "1", "*")
    d.assoc("Faculty", "CourseOffering", "teaches", "0..1", "*")
    d.assoc("Student", "Enrollment", "makes", "1", "*")
    d.assoc("Programme", "Student", "has students", "0..1", "*")
    d.assoc("Department", "Faculty", "employs", "0..1", "*")
    d.dep("Enrollment", "EnrollmentStatus")
    return d

def academics_services():
    d = Diagram("fig10_academics_services", rankdir="LR", nodesep=0.25, ranksep=1.0)
    d.cls("AcademicService", "academics",
          ["- departments_: IDepartmentRepository&", "- programmes_: IProgrammeRepository&",
           "- courses_: ICourseRepository&", "- semesters_: ISemesterRepository&",
           "- offerings_: IOfferingRepository&", "- enrollments_: IEnrollmentRepository&",
           "- faculty_: IFacultyRepository&", "- audit_: IAuditLog&"],
          ["+ listDepartments(session): vector<Department>", "+ addDepartment(session, department): Department",
           "+ listProgrammes(session): vector<Programme>", "+ addProgramme(session, programme): Programme",
           "+ listCourses(session, includeInactive): vector<Course>", "+ addCourse(session, course): Course",
           "+ updateCourse(session, course): void", "+ setCourseActive(session, code, active): void",
           "+ listSemesters(session): vector<Semester>", "+ currentSemester(session): Semester",
           "+ addSemester(session, semester): Semester", "+ setCurrentSemester(session, name): void",
           "+ createOffering(session, courseCode, semesterName, capacity): OfferingInfo",
           "+ assignLecturer(session, courseCode, semesterName, staffNumber): void",
           "+ setCapacity(session, courseCode, semesterName, capacity): void",
           "+ cancelOffering(session, courseCode, semesterName): void",
           "+ offeringsIn(session, semesterName): vector<OfferingInfo>", "+ myTeaching(session): vector<OfferingInfo>",
           "...", "- describe(offering, semesterName): OfferingInfo"],
          note="get...(session, code) and require...() left out")
    d.cls("RegistrationService", "academics",
          ["- semesters_: ISemesterRepository&", "- offerings_: IOfferingRepository&",
           "- enrollments_: IEnrollmentRepository&", "- courses_: ICourseRepository&",
           "- students_: IStudentRepository&", "- faculty_: IFacultyRepository&", "- audit_: IAuditLog&",
           "- rules_: RegistrationRules"],
          ["+ registerForCourse(session, studentId, courseCode): Enrollment",
           "+ dropCourse(session, studentId, courseCode): Enrollment",
           "+ coursesOf(session, studentId, currentOnly): vector<RegisteredCourse>",
           "+ classList(session, courseCode): vector<ClassListEntry>",
           "+ currentCredits(session, studentId): double",
           "- requireRegistrationRights(session, studentId): void", "- requireActiveStudent(studentId): Student",
           "- currentOffering(courseCode): CourseOffering"])
    d.cls("OfferingInfo", "academics", ["+ offering: CourseOffering", "+ course: Course", "+ semesterName: string",
                                        "+ lecturerName: string", "+ lecturerStaffNumber: string", "+ enrolled: int"],
          ["+ seatsLeft(): int"], st="struct")
    d.cls("RegisteredCourse", "academics", ["+ enrollment: Enrollment", "+ course: Course", "+ semesterName: string",
                                            "+ lecturerName: string"], [], st="struct")
    d.cls("ClassListEntry", "academics", ["+ student: Student", "+ enrollment: Enrollment"], [], st="struct")
    d.cls("RegistrationRules", "academics", ["- semesters_: ISemesterRepository&", "- offerings_: IOfferingRepository&",
                                             "- enrollments_: IEnrollmentRepository&"],
          ["+ registerStudent(studentId, offeringId): Enrollment", "+ dropCourse(studentId, offeringId): Enrollment",
           "+ classList(offeringId): vector<Enrollment>", "- requireOpenOffering(offeringId): CourseOffering"])
    I = {
        "IDepartmentRepository": ["+ findById(departmentId): optional<Department>", "+ findByCode(code): optional<Department>",
                                  "+ findAll(activeOnly): vector<Department>", "+ add(department): int", "+ update(department): void"],
        "IProgrammeRepository": ["+ findById(programmeId): optional<Programme>", "+ findByCode(code): optional<Programme>",
                                 "+ findAll(activeOnly): vector<Programme>", "+ forDepartment(departmentId): vector<Programme>",
                                 "+ add(programme): int", "+ update(programme): void"],
        "ICourseRepository": ["+ findById(courseId): optional<Course>", "+ findByCode(code): optional<Course>",
                              "+ findAll(activeOnly): vector<Course>", "+ forDepartment(departmentId): vector<Course>",
                              "+ add(course): int", "+ update(course): void"],
        "ISemesterRepository": ["+ findById(semesterId): optional<Semester>", "+ findCurrent(): optional<Semester>",
                                "+ findAll(activeOnly): vector<Semester>", "+ add(semester): int",
                                "+ update(semester): void", "+ setCurrent(semesterId): void"],
        "IOfferingRepository": ["+ findById(offeringId): optional<CourseOffering>",
                                "+ find(courseId, semesterId): optional<CourseOffering>",
                                "+ forSemester(semesterId): vector<CourseOffering>",
                                "+ forLecturer(lecturerId, semesterId): vector<CourseOffering>",
                                "+ add(offering): int", "+ update(offering): void"],
        "IEnrollmentRepository": ["+ findById(enrollmentId): optional<Enrollment>",
                                  "+ find(studentId, offeringId): optional<Enrollment>",
                                  "+ forStudent(studentId): vector<Enrollment>", "+ forOffering(offeringId): vector<Enrollment>",
                                  "+ countFor(offeringId): int", "+ add(enrollment): int", "+ update(enrollment): void"],
    }
    for n, ops in I.items():
        d.cls(n, "academics", [], ops, st="interface")
    impls = [("MySqlDepartmentRepository", "IDepartmentRepository", "Department"),
             ("MySqlProgrammeRepository", "IProgrammeRepository", "Programme"),
             ("MySqlCourseRepository", "ICourseRepository", "Course"),
             ("MySqlSemesterRepository", "ISemesterRepository", "Semester"),
             ("MySqlOfferingRepository", "IOfferingRepository", "CourseOffering"),
             ("MySqlEnrollmentRepository", "IEnrollmentRepository", "Enrollment")]
    for m, i, t in impls:
        d.cls(m, "data", [], [f"# mapRow(row): {t}"])
    d.cls("Repository<T>", "data", [], [], stub=True, note="see Figure 7")
    d.cls("IAuditLog", "people", [], [], stub=True, st="interface", note="see Figure 6")
    d.cls("AccessControl", "common", [], [], stub=True, note="see Figure 4")
    d.cls("IStudentRepository", "people", [], [], stub=True, st="interface", note="see Figure 6")
    d.cls("IFacultyRepository", "people", [], [], stub=True, st="interface", note="see Figure 6")
    for i in ["IDepartmentRepository", "IProgrammeRepository", "ICourseRepository", "ISemesterRepository",
              "IOfferingRepository", "IEnrollmentRepository", "IFacultyRepository"]:
        d.assoc("AcademicService", i, None, None, "1", nav=True)
    for i in ["ISemesterRepository", "IOfferingRepository", "IEnrollmentRepository", "ICourseRepository",
              "IStudentRepository", "IFacultyRepository"]:
        d.assoc("RegistrationService", i, None, None, "1", nav=True)
    d.dep("AcademicService", "OfferingInfo", "create")
    d.dep("RegistrationService", "RegisteredCourse", "create")
    d.dep("RegistrationService", "ClassListEntry", "create")
    d.raw.append('{rank=same; ' + d.key("AcademicService") + ' ' + d.key("RegistrationService") + '}')
    d.raw.append('{rank=same; ' + d.key("IStudentRepository") + ' ' + d.key("IFacultyRepository") + ' ' + d.key("IAuditLog") + ' ' + d.key("AccessControl") + ' ' + d.key("OfferingInfo") + ' ' + d.key("RegisteredCourse") + ' ' + d.key("ClassListEntry") + '}')
    d.compose("RegistrationService", "RegistrationRules", "1")
    for i in ["ISemesterRepository", "IOfferingRepository", "IEnrollmentRepository"]:
        d.assoc("RegistrationRules", i, None, None, "1", nav=True)
    for m, i, t in impls:
        d.realize(m, i)
        d.edges.append((d.key(m), d.key("Repository<T>"), dict(arrowhead="onormal", arrowsize="1.3")))
    d.assoc("AcademicService", "IAuditLog", None, None, "1", nav=True)
    d.assoc("RegistrationService", "IAuditLog", None, None, "1", nav=True)
    d.dep("AcademicService", "AccessControl", "use")
    d.dep("RegistrationService", "AccessControl", "use")
    d.raw.append('{rank=same; ' + " ".join(d.key(m) for m, i, t in impls) + '}')
    return d

# ---------------- Records (Favour) ----------------
def records():
    d = Diagram("fig11_records", rankdir="TB", nodesep=0.45, ranksep=0.75)
    d.cls("GradeScale", "records", ["- letter_: string", "- minScore_: double", "- maxScore_: double",
                                    "- gradePoints_: double"],
          ["+ contains(score): bool"])
    d.cls("Grade", "records", ["- enrollmentId_: int", "- score_: double", "- letter_: string",
                               "- gradePoints_: double", "- enteredBy_: int", "- courseCode_: string",
                               "- courseTitle_: string", "- credits_: double", "- semesterName_: string"],
          ["_+ isValidScore(score): bool", "+ validate(): void"])
    d.cls("DegreeClass", "records", ["- name_: string", "- minGpa_: double"], None)
    d.cls("FeeCharge", "records", ["_+ kMaxAmount: double = 99999999.99 {readOnly}", "- chargeId_: int",
                                   "- studentId_: int", "- semesterId_: int", "- semesterName_: string",
                                   "- description_: string", "- amount_: double", "- createdAt_: string"],
          ["+ validate(): void"])
    d.cls("Payment", "records", ["- paymentId_: int", "- studentId_: int", "- amount_: double", "- paidOn_: Date",
                                 "- method_: PaymentMethod", "- recordedBy_: int"], ["+ validate(today): void"])
    d.enum("PaymentMethod", "records", ["Cash", "MobileMoney", "Bank", "Card"])
    d.cls("Transcript", "records", ["- student_: Student", "- programmeName_: string", "- grades_: vector<Grade>",
                                    "- degreeClasses_: vector<DegreeClass>"],
          ["+ gpa(): double", "+ creditsAttempted(): double", "+ creditsEarned(): double",
           "+ degreeClass(): string", "+ print(): string",
           "+ &#171;friend&#187; operator&lt;&lt;(out, transcript): ostream&amp;".replace("&#171;", "\u00ab").replace("&#187;", "\u00bb").replace("&lt;", "<").replace("&amp;", "&")])
    d.cls("GradeSheet", "records", ["+ courseCode: string", "+ courseTitle: string", "+ semesterName: string",
                                    "+ rows: vector<GradeSheetRow>"], [], st="struct")
    d.cls("GradeSheetRow", "records", ["+ student: Student", "+ enrollment: Enrollment", "+ grade: optional<Grade>"],
          [], st="struct")
    d.cls("GraduateRow", "records", ["+ studentId: int", "+ indexNumber: string", "+ firstName: string",
                                     "+ lastName: string", "+ programmeCode: string", "+ creditsEarned: double",
                                     "+ creditsRequired: double", "+ gpa: double", "+ degreeClass: string",
                                     "+ balance: double"], [], st="struct")
    d.cls("FeeStatement", "records", ["+ student: Student", "+ charges: vector<FeeCharge>",
                                      "+ payments: vector<Payment>", "+ totalCharged: double", "+ totalPaid: double",
                                      "+ balance: double"], [], st="struct")
    d.cls("Enrollment", "academics", [], [], stub=True, note="see Figure 9")
    d.cls("Semester", "academics", [], [], stub=True, note="see Figure 9")
    d.cls("Student", "people", [], [], stub=True, note="see Figure 5")
    d.cls("Faculty", "people", [], [], stub=True, note="see Figure 5")
    d.cls("AdminStaff", "people", [], [], stub=True, note="see Figure 5")
    d.assoc("Enrollment", "Grade", "gets", "1", "0..1")
    d.assoc("Faculty", "Grade", "enters", "1", "*")
    d.dep("Grade", "GradeScale", "letter found by score range")
    d.assoc("Student", "FeeCharge", "owes", "1", "*")
    d.assoc("Semester", "FeeCharge", "billed in", "1", "*")
    d.assoc("Student", "Payment", "pays", "1", "*")
    d.assoc("AdminStaff", "Payment", "records", "1", "*")
    d.dep("Payment", "PaymentMethod")
    d.assoc("Transcript", "Student", "for", "*", "1", nav=True, constraint="false")
    d.compose("Transcript", "Grade", "*", "built from")
    d.compose("Transcript", "DegreeClass", "*", "classifies with")
    d.compose("GradeSheet", "GradeSheetRow", "*")
    d.compose("GradeSheetRow", "Grade", "0..1")
    d.compose("FeeStatement", "FeeCharge", "*")
    d.compose("FeeStatement", "Payment", "*")
    d.dep("GraduateRow", "DegreeClass", "classified by")
    k = d.key
    rows = [["Student", "Enrollment", "Faculty", "AdminStaff", "Semester"],
            ["FeeStatement", "Transcript", "GradeSheet", "GraduateRow"],
            ["FeeCharge", "Payment", "GradeSheetRow"],
            ["PaymentMethod", "Grade", "DegreeClass"],
            ["GradeScale"]]
    for r in rows:
        d.raw.append('{rank=same; ' + " ".join(k(x) for x in r) + '}')
        if len(r) > 1:
            d.raw.append(" -> ".join(k(x) for x in r) + ' [style=invis];')
    for x, y in [("Student", "FeeStatement"), ("FeeStatement", "FeeCharge"), ("FeeCharge", "PaymentMethod"),
                 ("Grade", "GradeScale")]:
        d.raw.append(f'{k(x)} -> {k(y)} [style=invis];')
    return d

def records_services():
    d = Diagram("fig12_records_services", rankdir="LR", nodesep=0.3, ranksep=1.0)
    d.cls("GradingService", "records", ["- grades_: IGradeRepository&", "- enrollments_: IEnrollmentRepository&",
                                        "- offerings_: IOfferingRepository&", "- courses_: ICourseRepository&",
                                        "- semesters_: ISemesterRepository&", "- students_: IStudentRepository&",
                                        "- audit_: IAuditLog&"],
          ["+ enterGrade(session, enrollmentId, score): void",
           "+ enterGrade(session, courseCode, indexNumber, score, semesterName): Grade",
           "+ gradeSheet(session, courseCode, semesterName): GradeSheet", "+ letterFor(score): string",
           "- findOffering(courseCode, semesterName): OfferingRef", "_- requireTeaches(session, offering): void"])
    d.cls("FeeService", "records", ["- fees_: IFeeRepository&", "- students_: IStudentRepository&",
                                    "- semesters_: ISemesterRepository&", "- audit_: IAuditLog&"],
          ["+ recordCharge(session, charge): void", "+ recordPayment(session, payment): void",
           "+ recordCharge(session, indexNumber, semesterName, description, amount): FeeCharge",
           "+ recordPayment(session, indexNumber, amount, paidOn, method): Payment",
           "+ balance(session, studentId): double", "+ statement(session, studentId): FeeStatement",
           "- requireStudent(studentId): Student", "- requireStudentByIndex(indexNumber): Student",
           "- requireViewRights(session, studentId): void"])
    d.cls("TranscriptService", "records", ["- grades_: IGradeRepository&", "- students_: IStudentRepository&",
                                           "- programmes_: IProgrammeRepository&"],
          ["+ build(session, studentId): Transcript"])
    d.cls("GraduationService", "records", ["- grades_: IGradeRepository&"],
          ["+ graduatingList(session): vector<GraduateRow>"])
    d.cls("IGradeRepository", "records", [], ["+ forStudent(studentId): vector<Grade>", "+ save(grade): void",
          "+ forEnrollment(enrollmentId): optional<Grade>", "+ gradeScale(): vector<GradeScale>",
          "+ degreeClasses(): vector<DegreeClass>", "+ graduatingList(): vector<GraduateRow>"], st="interface")
    d.cls("IFeeRepository", "records", [], ["+ chargesFor(studentId): vector<FeeCharge>",
          "+ paymentsFor(studentId): vector<Payment>", "+ addCharge(charge): int", "+ addPayment(payment): int",
          "+ balanceFor(studentId): double"], st="interface")
    d.cls("MySqlGradeRepository", "data", [], ["# mapRow(row): Grade"])
    d.cls("MySqlFeeRepository", "data", [], ["# mapRow(row): FeeCharge", "- mapPayment(row): Payment"])
    d.cls("Repository<T>", "data", [], [], stub=True, note="see Figure 7")
    for n, f in [("IEnrollmentRepository", "10"), ("IOfferingRepository", "10"), ("ICourseRepository", "10"),
                 ("ISemesterRepository", "10"), ("IProgrammeRepository", "10")]:
        d.cls(n, "academics", [], [], stub=True, st="interface", note=f"see Figure {f}")
    d.cls("IStudentRepository", "people", [], [], stub=True, st="interface", note="see Figure 6")
    d.cls("IAuditLog", "people", [], [], stub=True, st="interface", note="see Figure 6")
    d.cls("AccessControl", "common", [], [], stub=True, note="see Figure 4")
    for n in ["Transcript", "GradeSheet", "FeeStatement", "GraduateRow"]:
        d.cls(n, "records", [], [], stub=True, note="see Figure 11")
    for i in ["IGradeRepository", "IEnrollmentRepository", "IOfferingRepository", "ICourseRepository",
              "ISemesterRepository", "IStudentRepository", "IAuditLog"]:
        d.assoc("GradingService", i, None, None, "1", nav=True)
    for i in ["IFeeRepository", "IStudentRepository", "ISemesterRepository", "IAuditLog"]:
        d.assoc("FeeService", i, None, None, "1", nav=True)
    for i in ["IGradeRepository", "IStudentRepository", "IProgrammeRepository"]:
        d.assoc("TranscriptService", i, None, None, "1", nav=True)
    d.assoc("GraduationService", "IGradeRepository", None, None, "1", nav=True)
    d.dep("TranscriptService", "Transcript", "create")
    d.dep("GradingService", "GradeSheet", "create")
    d.dep("FeeService", "FeeStatement", "create")
    d.dep("GraduationService", "GraduateRow", "use")
    for s_ in ["GradingService", "FeeService", "TranscriptService", "GraduationService"]:
        d.dep(s_, "AccessControl", "use")
    d.realize("MySqlGradeRepository", "IGradeRepository")
    d.realize("MySqlFeeRepository", "IFeeRepository")
    for m in ["MySqlGradeRepository", "MySqlFeeRepository"]:
        d.edges.append((d.key(m), d.key("Repository<T>"), dict(arrowhead="onormal", arrowsize="1.3")))
    k = d.key
    d.raw.append('{rank=same; ' + " ".join(k(x) for x in ["GradingService", "FeeService", "TranscriptService",
                                                          "GraduationService"]) + '}')
    return d

if __name__ == "__main__":
    import sys
    for f in [academics, academics_services, records, records_services]:
        f().render(sys.argv[1])
