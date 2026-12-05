#pragma once
// Shows a new login's details and its temporary password, once. Used for
// a new student, a new staff member, a new login and a password reset.

#include "../common/Ui.h"

namespace Forms {

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

ref class CreatedForm : Ui::AppForm {
public:
    // rows: label, value, label, value...
    CreatedForm(String ^ kicker, String ^ name, array<String ^> ^ rows,
                String ^ password)
        : Ui::AppForm(nullptr, nullptr, kicker, 500, 440, false), rows_(rows), password_(password),
          name_(name) {
        Ui::Column col(this, 30, 26, 440);
        col.Kicker(kicker);
        col.SmallTitle(name);
        col.Lead(
            "Give these to the person. They choose their own password at their first sign-in.");

        Ui::Card ^ card = gcnew Ui::Card();
        card->Location = Point(30, col.Y + 10);
        card->Size = Drawing::Size(440, 18 + rows->Length / 2 * 24);
        for (int i = 0; i + 1 < rows->Length; i += 2) {
            AddPair(card, rows[i], rows[i + 1], 12 + i / 2 * 24);
        }
        Controls->Add(card);
        col.Y = card->Bottom + 6;

        col.FieldLabel("Temporary password", nullptr, 30);
        col.Gap(30);
        TextBox ^ big = gcnew TextBox();
        big->ReadOnly = true;
        big->BorderStyle = BorderStyle::FixedSingle;
        big->BackColor = Ui::White();
        big->Font = gcnew Drawing::Font("Consolas", 16.5f);
        big->Text = password;
        big->Location = Point(30, col.Y);
        big->Width = 440;
        Controls->Add(big);
        col.Y += big->Height + 8;
        col.Lead("It is shown only once. The app stores only a hash of it.");

        int right = BarRight();
        Ui::RoundButton ^ done = BarButton("Done", Ui::Kind::Primary, right,
                                                gcnew EventHandler(this, &CreatedForm::DoneClick));
        BarButton("Copy details", Ui::Kind::Secondary, right,
                  gcnew EventHandler(this, &CreatedForm::Copy));
        AcceptButton = done;
    }

private:
    static void AddPair(Control ^ parent, String ^ key, String ^ value, int y) {
        Label ^ k = gcnew Label();
        k->Text = key;
        k->ForeColor = Ui::Muted();
        k->Font = Ui::F(9.75f);
        k->Location = Point(16, y);
        k->Size = Drawing::Size(150, 20);
        Label ^ v = gcnew Label();
        v->Text = value;
        v->Font = Ui::F(9.75f);
        v->Location = Point(166, y);
        v->Size = Drawing::Size(260, 20);
        v->AutoEllipsis = true;
        parent->Controls->Add(k);
        parent->Controls->Add(v);
    }
    void Copy(Object ^, EventArgs ^) {
        System::Text::StringBuilder ^ text = gcnew System::Text::StringBuilder();
        text->AppendLine(name_);
        for (int i = 0; i + 1 < rows_->Length; i += 2) {
            text->AppendLine(rows_[i] + ": " + rows_[i + 1]);
        }
        text->AppendLine("Temporary password: " + password_);
        Clipboard::SetText(text->ToString());
        Ui::Toast(this, "Copied to the clipboard.");
    }
    void DoneClick(Object ^, EventArgs ^) {
        DialogResult = Windows::Forms::DialogResult::OK;
        Close();
    }

    array<String ^> ^ rows_;
    String ^ password_;
    String ^ name_;
};

} // namespace Forms
