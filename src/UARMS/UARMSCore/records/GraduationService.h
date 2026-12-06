#pragma once
// The graduating list (admin only). The rules are in the view
// v_graduating_list, from the Ashesi Academic Catalog, section 1.5:
// enough units for the programme, CGPA 2.00 or more, all fees paid, and
// an active student. Owner: Favour.

#include "../common/Session.h"
#include "IGradeRepository.h"

#include <vector>

namespace uarms {

class GraduationService {
public:
    explicit GraduationService(IGradeRepository& grades) : grades_(grades) {}

    // UML. Sorted by surname.
    std::vector<GraduateRow> graduatingList(const Session& session);

private:
    IGradeRepository& grades_;
};

} // namespace uarms
