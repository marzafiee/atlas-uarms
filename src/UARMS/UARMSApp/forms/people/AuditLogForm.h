#pragma once
// Audit log: every sign-in, lockout and change, newest first, 25 rows a
// page. Read only: triggers in MySQL stop anyone from editing or deleting
// audit rows, so this screen has no Edit or Delete. Admin only
// (ViewAuditLog, checked in ActivityService). Owner: Inez.

#include "../common/CrudFormBase.h"

namespace Forms {

using namespace System;
using namespace System::Windows::Forms;

ref class AuditLogForm : CrudFormBase {
public:
    AuditLogForm(uarms::data::AppServices* app, uarms::Session* session)
        : CrudFormBase(app, session, "Audit log", "Security", "Audit log",
                       "Every sign-in, lockout and change, newest first. Rows are only ever added.",
                       "Search by name, action (e.g. LOGIN_FAIL) or details", true) {
        Ui::Columns(grid_,
                    gcnew array<String ^>{"When", "Who", "Action", "Record", "Details"},
                    gcnew array<int>{14, 20, 16, 16, 34});
        Reload();
    }

protected:
    virtual int LoadRows(String ^ query, int offset, int limit) override {
        int count = 0;
        for (const uarms::AuditEntry& e :
             app_->activity().history(*session_, Ui::N(query), limit, offset)) {
            // Who did it. No name means the username was unknown (a failed
            // sign-in with a wrong username).
            String ^ who = Ui::S(e.actorName);
            if (e.actorName.empty()) {
                who = "-";
                if (e.actorAccountId == 0) {
                    who = "Unknown user";
                }
            }
            // What it was done to, e.g. "student 12".
            String ^ record = Ui::S(e.entityType)->Replace(L'_', L' ');
            if (record->Length == 0) {
                record = "-";
            } else if (e.entityId > 0) {
                record += " " + Convert::ToString(e.entityId);
            }
            DataGridViewRow ^ row = AddRow(e.logId, Ui::S(e.when), who, Ui::S(e.action), record,
                                           Ui::OrDash(e.details));
            Ui::MuteCell(row, 3);
            // Security events stand out in red.
            if (e.action == "LOGIN_FAIL" || e.action == "LOCKOUT" ||
                e.action == "LOGIN_LOCKED") {
                row->Cells[2]->Style->ForeColor = Ui::Error();
            }
            ++count;
        }
        return count;
    }
    virtual String ^ Hint() override {
        return "Read only. Nobody can edit or delete these rows, not even an admin.";
    }
};

} // namespace Forms
