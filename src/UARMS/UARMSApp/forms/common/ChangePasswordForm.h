#pragma once
// Change password. The same form twice: forced (after a temporary
// password, "Temporary password") and from My account ("Current password").

#include "Ui.h"

namespace Forms {

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

ref class ChangePasswordForm : Ui::AppForm {
public:
    ChangePasswordForm(uarms::data::AppServices* app, uarms::Session* session, bool forced)
        : Ui::AppForm(app, session, "Change password", 460, forced ? 420 : 400, false) {
        if (forced) {
            StartPosition = FormStartPosition::CenterScreen;
            ShowInTaskbar = true;
        }
        Ui::Column col(this, 30, 26, 400);
        col.Kicker(forced ? "First sign-in" : "My account");
        col.SmallTitle(forced ? "Choose your own password" : "Change password");
        col.Lead(forced ? "You signed in with a temporary password from the registry. Pick your "
                          "own to continue."
                        : "Signed in as " + Ui::S(session->displayName));
        old_ = col.Field(forced ? "Temporary password" : "Current password", "");
        new_ = col.Field("New password", "");
        again_ = col.Field("New password again", "");
        old_->UseSystemPasswordChar = true;
        new_->UseSystemPasswordChar = true;
        again_->UseSystemPasswordChar = true;
        show_ = gcnew Ui::LinkButton("Show");
        show_->Location = Point(30 + 400 - show_->PreferredWidth, old_->Top - 21);
        show_->Click += gcnew EventHandler(this, &ChangePasswordForm::ShowClick);
        Controls->Add(show_);
        rules_ = gcnew Ui::PasswordRules(new_, again_);
        rules_->Location = Point(30, col.Y + 10);
        Controls->Add(rules_);
        col.Gap(30);
        error_ = col.ErrorLine();

        int right = BarRight();
        Ui::RoundButton ^ save =
            BarButton(forced ? "Save and continue" : "Save", Ui::Kind::Primary, right,
                      gcnew EventHandler(this, &ChangePasswordForm::Save));
        BarButton("Cancel", Ui::Kind::Secondary, right,
                  gcnew EventHandler(this, &ChangePasswordForm::Cancel));
        AcceptButton = save;
    }

private:
    // Show / Hide all three boxes, like Sign in.
    void ShowClick(Object ^, EventArgs ^) {
        bool hidden = old_->UseSystemPasswordChar;
        old_->UseSystemPasswordChar = !hidden;
        new_->UseSystemPasswordChar = !hidden;
        again_->UseSystemPasswordChar = !hidden;
        show_->Text = hidden ? "Hide" : "Show";
        show_->Left = 30 + 400 - show_->PreferredWidth;
    }
    void Cancel(Object ^, EventArgs ^) {
        DialogResult = Windows::Forms::DialogResult::Cancel;
        Close();
    }
    void Save(Object ^, EventArgs ^) {
        String ^ problem = rules_->Problem();
        if (problem != nullptr) {
            error_->Text = problem;
            return;
        }
        try {
            app_->auth().changePassword(*session_, Ui::N(old_->Text), Ui::N(new_->Text));
            Ui::ToastUnder(this, "Password changed.");
            DialogResult = Windows::Forms::DialogResult::OK;
            Close();
        } catch (const uarms::UarmsException& e) {
            error_->Text = Ui::S(e.what());
        }
    }

    TextBox ^ old_;
    TextBox ^ new_;
    TextBox ^ again_;
    Ui::LinkButton ^ show_;
    Ui::PasswordRules ^ rules_;
    Label ^ error_;
};

} // namespace Forms
