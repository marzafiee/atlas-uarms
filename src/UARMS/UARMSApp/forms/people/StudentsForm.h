#pragma once
// Students: find, add and edit. Records are never removed, only
// deactivated. Double-click a row to edit it.

#include "../common/CrudFormBase.h"
#include "StudentEditor.h"

namespace Forms {

using namespace System;
using namespace System::Windows::Forms;

ref class StudentsForm : CrudFormBase {
public:
    StudentsForm(uarms::data::AppServices* app, uarms::Session* session)
        : CrudFormBase(app, session, "Students", "People", "Students",
                       "Find, add and edit students. Records are never removed, only deactivated.",
                       "Search by name, username or index number", true) {
        Ui::Columns(grid_,
                    gcnew array<String ^>{"Index", "Name", "Username", "Programme",
                                               "Admission", "Status"},
                    gcnew array<int>{12, 24, 18, 24, 10, 12});
        AddAction("Add student", Ui::Kind::Primary, gcnew EventHandler(this, &StudentsForm::Add));
        edit_ =
            AddAction("Edit", Ui::Kind::Secondary, gcnew EventHandler(this, &StudentsForm::Edit));
        programmes_ = gcnew Collections::Generic::Dictionary<int, String ^>();
        UI_TRY {
            for (const uarms::Programme& p : app->academics().listProgrammes(*session)) {
                programmes_[p.programmeId()] = Ui::S(p.name());
            }
        }
        UI_CATCH(this)
        Reload();
    }

protected:
    virtual int LoadRows(String ^ query, int offset, int limit) override {
        int count = 0;
        for (const uarms::Student& s :
             app_->people().searchStudents(*session_, Ui::N(query), limit, offset)) {
            String ^ programme = "-";
            if (!programmes_->TryGetValue(s.programmeId(), programme)) {
                programme = "-";
            }
            String ^ status = Ui::S(uarms::toString(s.status()));
            status = !s.isActive() ? "Deactivated"
                                   : status->Substring(0, 1) + status->Substring(1)->ToLower();
            DataGridViewRow ^ row =
                AddRow(s.personId(), Ui::S(s.indexNumber()), Ui::S(s.fullName()),
                       Ui::S(s.username()), programme, s.admissionYear().ToString(), status);
            Ui::MuteCell(row, 2);
            if (!s.isActive()) {
                Ui::MuteCell(row, 5);
            }
            ++count;
        }
        return count;
    }
    virtual void SelectionChanged() override { edit_->Enabled = SelectedTag() != nullptr; }
    virtual void OpenRow() override { Edit(nullptr, nullptr); }
    virtual String ^ Hint() override { return "Double-click a row to edit it."; }

private:
    void Add(Object ^, EventArgs ^) {
        UI_TRY {
            if ((gcnew StudentEditor(app_, session_, 0))->ShowDialog(this) ==
                Windows::Forms::DialogResult::OK) {
                Reload();
            }
        }
        UI_CATCH(this)
    }
    void Edit(Object ^, EventArgs ^) {
        int id = SelectedId();
        if (id == 0) {
            return;
        }
        UI_TRY {
            if ((gcnew StudentEditor(app_, session_, id))->ShowDialog(this) ==
                Windows::Forms::DialogResult::OK) {
                Reload();
            }
        }
        UI_CATCH(this)
    }

    Ui::RoundButton ^ edit_;
    Collections::Generic::Dictionary<int, String ^> ^ programmes_;
};

} // namespace Forms
