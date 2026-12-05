#pragma once
// Accounts: everyone in one list, found by name, number or username (no
// database ids anywhere). The buttons switch on and off for the selected
// person: no login, locked, has login.

#include "../common/CrudFormBase.h"
#include "CreatedForm.h"

namespace Forms {

using namespace System;
using namespace System::Windows::Forms;

// What the screen knows about one person's login.
ref class AccountRow {
public:
    int PersonId;
    String ^ Number;
    String ^ Name;
    String ^ Role;
    String ^ Username;
    bool HasLogin;
    bool Locked;
    bool MustChange;
    bool IsMe;
    int AccountId;
    String ^ LoginText() {
        if (!HasLogin) {
            return "No login";
        }
        if (Locked) {
            return "Locked for 15 min";
        }
        if (MustChange) {
            return "Must change password";
        }
        return IsMe ? "Has login (you)" : "Has login";
    }
};

ref class AccountsForm : CrudFormBase {
public:
    // selectPersonId: a person to select straight away (from the dashboard).
    AccountsForm(uarms::data::AppServices* app, uarms::Session* session, int selectPersonId)
        : CrudFormBase(
              app, session, "Accounts", "Accounts", "Logins",
              "Create logins, unlock accounts and reset passwords. Find anyone by name, number or "
              "username.",
              "Search by name, index or staff number, username", false) {
        rows_ = gcnew Collections::Generic::Dictionary<int, AccountRow ^>();
        Ui::Columns(grid_,
                    gcnew array<String ^>{"Number", "Name", "Role", "Username", "Login"},
                    gcnew array<int>{12, 28, 14, 20, 20});
        reset_ = PagerButton("Reset password", gcnew EventHandler(this, &AccountsForm::Reset));
        unlock_ = PagerButton("Unlock", gcnew EventHandler(this, &AccountsForm::Unlock));
        create_ = PagerButton("Create login", gcnew EventHandler(this, &AccountsForm::CreateLogin));
        Reload();
        select_ = selectPersonId;
        Shown += gcnew EventHandler(this, &AccountsForm::SelectFirst);
    }

protected:
    virtual int LoadRows(String ^ query, int, int) override {
        rows_->Clear();
        std::string q = Ui::N(query);
        uarms::PeopleService& people = app_->people();
        for (const uarms::Student& s : people.searchStudents(*session_, q, 500, 0)) {
            Add(s.personId(), Ui::S(s.indexNumber()), Ui::S(s.fullName()), "Student",
                Ui::S(s.username()));
        }
        for (const uarms::Faculty& f : people.searchFaculty(*session_, q, 500, 0)) {
            Add(f.personId(), Ui::S(f.staffNumber()),
                Ui::S(f.title().empty() ? f.fullName() : f.title() + " " + f.fullName()),
                "Lecturer", Ui::S(f.username()));
        }
        for (const uarms::AdminStaff& a : people.searchAdminStaff(*session_, q, 500, 0)) {
            Add(a.personId(), Ui::S(a.staffNumber()), Ui::S(a.fullName()), "Admin staff",
                Ui::S(a.username()));
        }
        return rows_->Count;
    }
    virtual void SelectionChanged() override {
        AccountRow ^ p = Selected();
        create_->Enabled = p != nullptr && !p->HasLogin;
        unlock_->Enabled = p != nullptr && p->Locked;
        reset_->Enabled = p != nullptr && p->HasLogin && !p->IsMe;
    }
    virtual String ^ Hint() override {
        AccountRow ^ p = Selected();
        return p == nullptr ? "Select a person to see what you can do."
                            : p->Name + ": " + p->LoginText()->ToLower() + ".";
    }

private:
    void Add(int personId, String ^ number, String ^ name, String ^ role,
             String ^ username) {
        AccountRow ^ r = gcnew AccountRow();
        r->PersonId = personId;
        r->Number = number;
        r->Name = name;
        r->Role = role;
        r->Username = username;
        uarms::LoginInfo info = app_->people().loginInfo(*session_, personId);
        r->HasLogin = info.hasLogin;
        r->Locked = info.locked;
        r->MustChange = info.mustChangePassword;
        r->AccountId = info.accountId;
        r->IsMe = info.hasLogin && info.accountId == session_->accountId;
        rows_[personId] = r;
        DataGridViewRow ^ row = AddRow(personId, number, name, role, username, r->LoginText());
        Ui::MuteCell(row, 3);
        if (!r->HasLogin) {
            Ui::MuteCell(row, 4);
        }
        if (r->Locked) {
            row->Cells[4]->Style->ForeColor = Ui::Error();
        }
    }
    AccountRow ^ Selected() {
        int id = SelectedId();
        AccountRow ^ r;
        return id != 0 && rows_->TryGetValue(id, r) ? r : nullptr;
    }
    void SelectFirst(Object ^, EventArgs ^) {
        if (select_ == 0) {
            return;
        }
        for each (DataGridViewRow ^ row in grid_->Rows) {
            if (safe_cast<int>(row->Tag) == select_) {
                row->Selected = true;
                grid_->CurrentCell = row->Cells[0];
            }
        }
    }
    void ShowLogin(String ^ kicker, AccountRow ^ p, String ^ password) {
        (gcnew CreatedForm(kicker, p->Name,
                           gcnew array<String ^>{"Username", p->Username, "Role", p->Role,
                                                      "Number", p->Number},
                           password))
            ->ShowDialog(this);
    }
    void CreateLogin(Object ^, EventArgs ^) {
        AccountRow ^ p = Selected();
        if (p == nullptr) {
            return;
        }
        UI_TRY {
            String ^ password = Ui::S(app_->people().createLogin(*session_, p->PersonId));
            ShowLogin("Login created", p, password);
            Reload();
        }
        UI_CATCH(this)
    }
    void Unlock(Object ^, EventArgs ^) {
        AccountRow ^ p = Selected();
        if (p == nullptr) {
            return;
        }
        UI_TRY {
            app_->auth().unlockAccount(*session_, p->AccountId);
            Reload();
            Ui::Toast(this, p->Username + " can sign in again.");
        }
        UI_CATCH(this)
    }
    void Reset(Object ^, EventArgs ^) {
        AccountRow ^ p = Selected();
        if (p == nullptr ||
            !Ui::Ask(this, "Reset the password for " + p->Username +
                               "?\n\nTheir old password stops working straight away.")) {
            return;
        }
        UI_TRY {
            String ^ password = Ui::S(app_->auth().resetPassword(*session_, p->AccountId));
            ShowLogin("Password reset", p, password);
            Reload();
        }
        UI_CATCH(this)
    }

    Collections::Generic::Dictionary<int, AccountRow ^> ^ rows_;
    Ui::RoundButton ^ create_;
    Ui::RoundButton ^ unlock_;
    Ui::RoundButton ^ reset_;
    int select_;
};

} // namespace Forms
