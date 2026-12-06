#pragma once
// AppServices: the one object the UI talks to. It creates the database
// connection, every repository and every service, and wires them
// together. The CLI (and later the GUI) only includes this file.
// Owner: Inez. Suzie and Favour: add your service in the 3 marked places
// (here twice, and in AppServices.cpp).

#include "academics/AcademicService.h"
#include "academics/RegistrationService.h"
#include "db/Config.h"
#include "db/Database.h"
#include "people/ActivityService.h"
#include "people/AuthService.h"
#include "people/PeopleService.h"
#include "records/FeeService.h"
#include "records/GradingService.h"
#include "records/GraduationService.h"
#include "records/TranscriptService.h"

#include <memory>

namespace uarms {
namespace data {

class AppServices {
  public:
    explicit AppServices(Config config);
    ~AppServices();

    AppServices(const AppServices&) = delete;
    AppServices& operator=(const AppServices&) = delete;

    AuthService& auth() { return *auth_; }
    PeopleService& people() { return *people_; }
    ActivityService& activity() { return *activity_; }
    Database& database() { return db_; }

    // [1] Suzie
    AcademicService& academics() { return *academics_; }
    RegistrationService& registration() { return *registration_; }
    // [1] Favour
    GradingService& grading() { return *grading_; }
    FeeService& fees() { return *fees_; }
    TranscriptService& transcripts() { return *transcripts_; }
    GraduationService& graduation() { return *graduation_; }

  private:
    // Order matters: things are built top to bottom and destroyed bottom
    // to top, so the database outlives the repositories and services.
    Database db_;

    std::unique_ptr<IStudentRepository> students_;
    std::unique_ptr<IFacultyRepository> faculty_;
    std::unique_ptr<IAdminStaffRepository> adminStaff_;
    std::unique_ptr<IUserAccountRepository> accounts_;
    std::unique_ptr<IPasswordHasher> hasher_;
    std::unique_ptr<IAuditLog> audit_;
    std::unique_ptr<IAuditReader> auditReader_;
    // [2] Suzie and Favour: your repositories go here, e.g.
    //     std::unique_ptr<ICourseRepository> courses_;
    std::unique_ptr<IDepartmentRepository> departments_;
    std::unique_ptr<IProgrammeRepository> programmes_;
    std::unique_ptr<ICourseRepository> courses_;
    std::unique_ptr<ISemesterRepository> semesters_;
    std::unique_ptr<IOfferingRepository> offerings_;
    std::unique_ptr<IEnrollmentRepository> enrollments_;
    std::unique_ptr<IGradeRepository> grades_;
    std::unique_ptr<IFeeRepository> feeRecords_;

    std::unique_ptr<AuthService> auth_;
    std::unique_ptr<PeopleService> people_;
    std::unique_ptr<ActivityService> activity_;
    // [2] Suzie and Favour: your services go here, e.g.
    //     std::unique_ptr<AcademicService> academics_;
    std::unique_ptr<AcademicService> academics_;
    std::unique_ptr<RegistrationService> registration_;
    std::unique_ptr<GradingService> grading_;
    std::unique_ptr<FeeService> fees_;
    std::unique_ptr<TranscriptService> transcripts_;
    std::unique_ptr<GraduationService> graduation_;
};

} // namespace data
} // namespace uarms
