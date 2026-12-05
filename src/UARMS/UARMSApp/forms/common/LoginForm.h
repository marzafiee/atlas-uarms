#pragma once
// Sign in. A wrong username and a wrong password give the same message,
// so nobody can find out which usernames exist. Enter signs in, Esc quits.

#include "Ui.h"

namespace Forms {

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

ref class LoginForm : Ui::AppForm {
public:
    // On OK, *result holds the new session.
    LoginForm(uarms::data::AppServices* app, uarms::Session* result, String ^ username)
        : Ui::AppForm(app, result, "Atlas UARMS: sign in", 440, 400, false) {
        StartPosition = FormStartPosition::CenterScreen;
        ShowInTaskbar = true;
        MinimizeBox = true;

        Ui::Column col(this, 36, 34, 368);
        col.Kicker("Atlas UARMS");
        col.Title("Sign in");
        col.Lead("University Academic Records Management System");
        user_ = col.Field("Username", username);
        password_ = col.Field("Password", "");
        password_->UseSystemPasswordChar = true;
        error_ = col.ErrorLine();

        Ui::RoundButton ^ signIn = gcnew Ui::RoundButton("Sign in", Ui::Kind::Wide);
        signIn->Location = Point(36, 290);
        signIn->Width = 368;
        signIn->Click += gcnew EventHandler(this, &LoginForm::SignIn);
        Controls->Add(signIn);
        AcceptButton = signIn;

        Ui::LinkButton ^ quit = gcnew Ui::LinkButton("Quit");
        quit->Location = Point((ClientSize.Width - quit->PreferredWidth) / 2, 350);
        quit->Click += gcnew EventHandler(this, &LoginForm::Quit);
        Controls->Add(quit);

        Shown += gcnew EventHandler(this, &LoginForm::Focus);
    }

    property String ^ Username {
        String ^ get() { return user_->Text->Trim()->ToLower(); }
    }

private:
    void Focus(Object ^, EventArgs ^) {
        if (user_->Text->Length > 0) {
            password_->Focus();
        } else {
            user_->Focus();
        }
    }
    void Quit(Object ^, EventArgs ^) {
        DialogResult = Windows::Forms::DialogResult::Cancel;
        Close();
    }
    void SignIn(Object ^, EventArgs ^) {
        String ^ username = Username;
        if (username->Length == 0 || password_->Text->Length == 0) {
            error_->Text = "Type your username and password.";
            return;
        }
        try {
            *session_ = app_->auth().login(Ui::N(username), Ui::N(password_->Text));
            DialogResult = Windows::Forms::DialogResult::OK;
            Close();
        } catch (const uarms::UarmsException& e) {
            error_->Text = Ui::S(e.what());
            password_->Clear();
            password_->Focus();
        }
    }

    TextBox ^ user_;
    TextBox ^ password_;
    Label ^ error_;
};

} // namespace Forms
