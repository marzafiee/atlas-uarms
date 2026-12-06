#include "AppServices.h"

#include "academics/MySqlCourseRepository.h"
#include "academics/MySqlDepartmentRepository.h"
#include "academics/MySqlEnrollmentRepository.h"
#include "academics/MySqlOfferingRepository.h"
#include "academics/MySqlProgrammeRepository.h"
#include "academics/MySqlSemesterRepository.h"
#include "people/Argon2PasswordHasher.h"
#include "people/MySqlAdminStaffRepository.h"
#include "people/MySqlAuditLog.h"
#include "people/MySqlAuditReader.h"
#include "people/MySqlFacultyRepository.h"
#include "people/MySqlStudentRepository.h"
#include "people/MySqlUserAccountRepository.h"
#include "records/MySqlFeeRepository.h"
#include "records/MySqlGradeRepository.h"

namespace uarms {
namespace data {

AppServices::AppServices(Config config) : db_(std::move(config)) {
    students_ = std::make_unique<MySqlStudentRepository>(db_);
    faculty_ = std::make_unique<MySqlFacultyRepository>(db_);
    adminStaff_ = std::make_unique<MySqlAdminStaffRepository>(db_);
    accounts_ = std::make_unique<MySqlUserAccountRepository>(db_);
    hasher_ = std::make_unique<Argon2PasswordHasher>();
    audit_ = std::make_unique<MySqlAuditLog>(db_);
    auditReader_ = std::make_unique<MySqlAuditReader>(db_);
    // [3] Suzie and Favour: create your repositories here, e.g.
    //     courses_ = std::make_unique<MySqlCourseRepository>(db_);
    departments_ = std::make_unique<MySqlDepartmentRepository>(db_);
    programmes_ = std::make_unique<MySqlProgrammeRepository>(db_);
    courses_ = std::make_unique<MySqlCourseRepository>(db_);
    semesters_ = std::make_unique<MySqlSemesterRepository>(db_);
    offerings_ = std::make_unique<MySqlOfferingRepository>(db_);
    enrollments_ = std::make_unique<MySqlEnrollmentRepository>(db_);
    grades_ = std::make_unique<MySqlGradeRepository>(db_);
    feeRecords_ = std::make_unique<MySqlFeeRepository>(db_);

    auth_ = std::make_unique<AuthService>(*accounts_, *hasher_, *audit_);
    people_ = std::make_unique<PeopleService>(
        *students_, *faculty_, *adminStaff_, *accounts_, *hasher_, *audit_);
    activity_ = std::make_unique<ActivityService>(*auditReader_);
    // [3] Suzie and Favour: create your services here, e.g.
    //     academics_ = std::make_unique<AcademicService>(*courses_, *audit_);
    academics_ = std::make_unique<AcademicService>(*departments_, *programmes_, *courses_,
                                                   *semesters_, *offerings_, *enrollments_,
                                                   *faculty_, *audit_);
    registration_ = std::make_unique<RegistrationService>(*semesters_, *offerings_,
                                                          *enrollments_, *courses_, *students_,
                                                          *faculty_, *audit_);
    grading_ = std::make_unique<GradingService>(*grades_, *enrollments_, *offerings_, *courses_,
                                                *semesters_, *students_, *audit_);
    fees_ = std::make_unique<FeeService>(*feeRecords_, *students_, *semesters_, *audit_);
    transcripts_ = std::make_unique<TranscriptService>(*grades_, *students_, *programmes_);
    graduation_ = std::make_unique<GraduationService>(*grades_);
}

AppServices::~AppServices() = default;

} // namespace data
} // namespace uarms
