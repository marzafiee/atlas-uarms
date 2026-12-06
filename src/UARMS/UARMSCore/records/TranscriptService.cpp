#include "TranscriptService.h"
#include "../common/AccessControl.h"
#include "../common/Exceptions.h"

namespace uarms {

TranscriptService::TranscriptService(IGradeRepository& grades, IStudentRepository& students,
                                     IProgrammeRepository& programmes)
    : grades_(grades), students_(students), programmes_(programmes) {}

Transcript TranscriptService::build(const Session& session, int studentId) {
    if (session.personId != 0 && session.personId == studentId) {
        AccessControl::require(session, Permission::ViewOwnTranscript);
    } else {
        AccessControl::require(session, Permission::ViewAnyTranscript);
    }

    std::optional<Student> student = students_.findById(studentId);
    if (!student) {
        throw NotFoundError("That student does not exist.");
    }
    std::string programmeName;
    if (student->programmeId() != 0) {
        if (std::optional<Programme> programme = programmes_.findById(student->programmeId())) {
            programmeName = programme->name() + " (" + programme->code() + ")";
        }
    }
    return Transcript(*student, programmeName, grades_.forStudent(studentId),
                      grades_.degreeClasses());
}

} // namespace uarms
