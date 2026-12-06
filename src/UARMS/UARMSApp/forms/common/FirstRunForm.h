#pragma once
// First-time setup: shown once, before Sign in, while there are no
// accounts. The first admin picks their own password, so the app has no
// default password.

#include "Ui.h"

namespace Forms {

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

ref class FirstRunForm : Ui::AppForm {
public:
    FirstRunForm(uarms::data::AppServices* app)
        : Ui::AppForm(app, nullptr, "Atlas UARMS: first-time setup", 600, 500, false) {
        StartPosition = FormStartPosition::CenterScreen;
        ShowInTaskbar = true;

        Ui::Column col(this, 30, 26, 540);
        col.Kicker("First-time setup");
        col.Title("Create the first admin");
        col.Lead("There are no user accounts yet. The first admin picks their own password, so "
                 "the app has no default password.");
        const int half = 262, right = 30 + half + 16;
        first_ = col.FieldAt("First name", nullptr, "", 30, half, false);
        last_ = col.FieldAt("Last name", nullptr, "", right, half, true);
        preferred_ = col.FieldAt("Preferred name", "(optional)", "", 30, half, false);
        job_ = col.FieldAt("Job title", nullptr, "Registrar", right, half, true);
        unit_ = col.FieldAt("Unit", nullptr, "Registry", 30, half, true);
        password_ = col.FieldAt("Password", nullptr, "", 30, half, false);
        again_ = col.FieldAt("Password again", nullptr, "", right, half, true);
        password_->UseSystemPasswordChar = true;
        again_->UseSystemPasswordChar = true;
        rules_ = gcnew Ui::PasswordRules(password_, again_);
        rules_->Location = Point(30, col.Y + 10);
        Controls->Add(rules_);
        col.Gap(26);
        error_ = col.ErrorLine();

        int r = BarRight();
        Ui::RoundButton ^ create = BarButton("Create admin", Ui::Kind::Primary, r,
                                                  gcnew EventHandler(this, &FirstRunForm::Create));
        BarButton("Cancel", Ui::Kind::Secondary, r,
                  gcnew EventHandler(this, &FirstRunForm::Cancel));
        AcceptButton = create;
    }

    property String ^ CreatedUsername {
        String ^ get() { return username_; }
    }

private:
    void Cancel(Object ^, EventArgs ^) {
        DialogResult = Windows::Forms::DialogResult::Cancel;
        Close();
    }
    void Create(Object ^, EventArgs ^) {
        String ^ problem = rules_->Problem();
        if (problem != nullptr) {
            error_->Text = problem;
            return;
        }
        try {
            uarms::AdminStaff admin;
            admin.setFirstName(Ui::N(first_->Text->Trim()));
            admin.setLastName(Ui::N(last_->Text->Trim()));
            admin.setPreferredName(Ui::N(preferred_->Text->Trim()));
            admin.setJobTitle(Ui::N(job_->Text->Trim()));
            admin.setUnit(Ui::N(unit_->Text->Trim()));
            uarms::AdminStaff saved =
                app_->people().createFirstAdmin(admin, Ui::N(password_->Text));
            username_ = Ui::S(saved.username());
            Ui::Info(this, "Admin created. Your username is " + username_ +
                               ".\nUse it to sign in on the next screen.");
            DialogResult = Windows::Forms::DialogResult::OK;
            Close();
        } catch (const uarms::UarmsException& e) {
            error_->Text = Ui::S(e.what());
        }
    }

    TextBox ^ first_;
    TextBox ^ last_;
    TextBox ^ preferred_;
    TextBox ^ job_;
    TextBox ^ unit_;
    TextBox ^ password_;
    TextBox ^ again_;
    Ui::PasswordRules ^ rules_;
    Label ^ error_;
    String ^ username_;
};

} // namespace Forms
