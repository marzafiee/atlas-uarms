#pragma once
// Sign in. A wrong username and a wrong password give the same message,
// so nobody can find out which usernames exist. Enter signs in, Esc quits.
// Two helpers that do not weaken that: a Caps Lock warning (Nielsen 5,
// error prevention: a good password typed in capitals would count towards
// the lockout) and Show / Hide for the password.

#include "Ui.h"

namespace Forms {

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

ref class LoginForm : Ui::AppForm {
public:
    // On OK, *result holds the new session.
    LoginForm(uarms::data::AppServices* app, uarms::Session* result, String ^ username)
        : Ui::AppForm(app, result, "Atlas UARMS: sign in", 440, 420, false) {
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
        show_ = gcnew Ui::LinkButton("Show");
        show_->Location = Point(36 + 368 - show_->PreferredWidth, password_->Top - 21);
        show_->Click += gcnew EventHandler(this, &LoginForm::ShowClick);
        Controls->Add(show_);
        caps_ = gcnew Label();
        caps_->Text = "Caps Lock is on";
        caps_->Font = Ui::B(9);
        caps_->ForeColor = Ui::Rgb(0x7A4E0E); // amber text, 7:1 on the background
        caps_->AutoSize = true;
        caps_->Location = Point(36, col.Y + 2);
        caps_->Visible = false;
        Controls->Add(caps_);
        col.Gap(20);
        error_ = col.ErrorLine();

        Ui::RoundButton ^ signIn = gcnew Ui::RoundButton("Sign in", Ui::Kind::Wide);
        signIn->Location = Point(36, 310);
        signIn->Width = 368;
        signIn->Click += gcnew EventHandler(this, &LoginForm::SignIn);
        Controls->Add(signIn);
        AcceptButton = signIn;

        Ui::LinkButton ^ quit = gcnew Ui::LinkButton("Quit");
        quit->Location = Point((ClientSize.Width - quit->PreferredWidth) / 2, 370);
        quit->Click += gcnew EventHandler(this, &LoginForm::Quit);
        Controls->Add(quit);

        Shown += gcnew EventHandler(this, &LoginForm::Focus);
    }

    property String ^ Username {
        String ^ get() { return user_->Text->Trim()->ToLower(); }
    }

protected:
    // Caps Lock can change at any key, so check after every key.
    virtual void OnKeyUp(KeyEventArgs ^ e) override {
        UpdateCaps();
        Ui::AppForm::OnKeyUp(e);
    }
    virtual void OnActivated(EventArgs ^ e) override {
        UpdateCaps();
        Ui::AppForm::OnActivated(e);
    }

private:
    void UpdateCaps() { caps_->Visible = Control::IsKeyLocked(Keys::CapsLock); }
    void ShowClick(Object ^, EventArgs ^) {
        bool hidden = password_->UseSystemPasswordChar;
        password_->UseSystemPasswordChar = !hidden;
        show_->Text = hidden ? "Hide" : "Show";
        show_->Left = 36 + 368 - show_->PreferredWidth;
        password_->Focus();
        password_->SelectionStart = password_->Text->Length;
    }
    void Focus(Object ^, EventArgs ^) {
        UpdateCaps();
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
    Label ^ caps_;
    Ui::LinkButton ^ show_;
};

} // namespace Forms
