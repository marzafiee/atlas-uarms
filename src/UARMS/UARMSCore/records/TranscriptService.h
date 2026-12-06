#pragma once
// Builds transcripts. A student sees their own; an admin sees anyone's.
// Owner: Favour.

#include "../academics/IProgrammeRepository.h"
#include "../common/Session.h"
#include "../people/IStudentRepository.h"
#include "IGradeRepository.h"
#include "Transcript.h"

namespace uarms {

class TranscriptService {
public:
    TranscriptService(IGradeRepository& grades, IStudentRepository& students,
                      IProgrammeRepository& programmes);

    // UML. studentId is students.person_id.
    Transcript build(const Session& session, int studentId);

private:
    IGradeRepository& grades_;
    IStudentRepository& students_;
    IProgrammeRepository& programmes_;
};

} // namespace uarms
