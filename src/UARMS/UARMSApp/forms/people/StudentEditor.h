#pragma once
// Add or edit a student. In edit mode the index number and username are
// shown but never change. "Delete (keeps history)" deactivates: the record
// stays, the person can no longer sign in.

#include "../common/InputDialog.h"
#include "CreatedForm.h"

namespace Forms {

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

ref class StudentEditor : Ui::AppForm {
public:
    // personId 0 = a new student.
    StudentEditor(uarms::data::AppServices* app, uarms::Session* session, int personId)
        : Ui::AppForm(app, session, personId == 0 ? "Add a student" : "Edit student", 760, 620,
                      false),
          personId_(personId) {
        student_ = new uarms::Student();
        if (personId != 0) {
            *student_ = app->people().getStudent(*session, personId);
        }
        programmeIds_ = gcnew Collections::Generic::List<int>();
        Build();
    }
    ~StudentEditor() { this->!StudentEditor(); }
    !StudentEditor() {
        delete student_;
        student_ = nullptr;
    }

private:
    bool IsEdit() { return personId_ != 0; }

    void Build() {
        // Fields scroll; the buttons stay at the bottom.
        Panel ^ body = gcnew Panel();
        body->AutoScroll = true;
        body->Location = Point(0, 0);
        body->Size = Drawing::Size(ClientSize.Width, ClientSize.Height - 72);
        Controls->Add(body);

        const uarms::Student& s = *student_;
        Ui::Column col(body, 30, 26, 680);
        col.Kicker(IsEdit() ? "Edit student, " + Ui::S(s.indexNumber()) : "New student");
        col.SmallTitle(IsEdit() ? Ui::S(s.fullName()) : "Add a student");
        col.Lead(IsEdit() ? "Index number " + Ui::S(s.indexNumber()) + ", username " +
                                Ui::S(s.username()) + ". These never change."
                          : "The index number, username and school email are made by the system.");
        const int L = 30, R = 30 + 332 + 16, W = 332;

        Section(% col, "Name");
        first_ = col.FieldAt("First name", nullptr, Ui::S(s.firstName()), L, W, false);
        last_ = col.FieldAt("Last name", nullptr, Ui::S(s.lastName()), R, W, true);
        middle_ = col.FieldAt("Middle name", "(optional)", Ui::S(s.middleName()), L, W, false);
        preferred_ =
            col.FieldAt("Preferred name", "(optional)", Ui::S(s.preferredName()), R, W, true);

        Section(% col, "Personal");
        birth_ = col.FieldAt("Date of birth", nullptr, Ui::S(s.dateOfBirth()), L, W, false);
        Ui::SetCue(birth_, "yyyy-mm-dd");
        gender_ = col.ChoiceAt("Gender", nullptr, gcnew array<String ^>{"Male", "Female"}, R,
                               W, true);
        if (IsEdit() && s.gender() == uarms::Gender::Female) {
            gender_->SelectedIndex = 1;
        }
        nationality_ = col.FieldAt("Nationality", nullptr,
                                   IsEdit() ? Ui::S(s.nationality()) : "Ghanaian", L, W, true);

        Section(% col, "Contact");
        phone_ = col.FieldAt("Phone", "(optional)", Ui::S(s.phone()), L, W, false);
        email_ = col.FieldAt("Personal email", "(optional)", Ui::S(s.personalEmail()), R, W, true);
        address_ = col.FieldAt("Address", "(optional)", Ui::S(s.address()), L, 680, true);

        Section(% col, "Guardian");
        guardian_ =
            col.FieldAt("Guardian name", "(optional)", Ui::S(s.guardianName()), L, W, false);
        guardianPhone_ =
            col.FieldAt("Guardian phone", "(optional)", Ui::S(s.guardianPhone()), R, W, true);

        Section(% col, "Admission");
        programme_ = col.ChoiceAt("Programme", nullptr, nullptr, L, W, false);
        programme_->Items->Add("(not chosen yet)");
        programmeIds_->Add(0);
        int chosen = 0;
        for (const uarms::Programme& p : app_->academics().listProgrammes(*session_)) {
            programme_->Items->Add(Ui::S(p.name()));
            programmeIds_->Add(p.programmeId());
            if (p.programmeId() == s.programmeId() || (!IsEdit() && chosen == 0)) {
                chosen = programmeIds_->Count - 1;
            }
        }
        programme_->SelectedIndex = chosen;
        year_ =
            col.FieldAt("Admission year", nullptr,
                        (IsEdit() ? s.admissionYear() : DateTime::Now.Year).ToString(), R, W, true);
        school_ =
            col.FieldAt("Previous school", "(optional)", Ui::S(s.previousSchool()), L, W, false);
        qualification_ = col.ChoiceAt(
            "Entry qualification", "(optional)",
            gcnew array<String ^>{"", "WASSCE", "IB Diploma", "A Levels", "Other"}, R, W,
            true);
        if (IsEdit()) {
            int at = qualification_->Items->IndexOf(Ui::S(s.entryQualification()));
            qualification_->SelectedIndex = at < 0 ? 0 : at;
        }
        error_ = col.ErrorLine();

        int right = BarRight();
        Ui::RoundButton ^ save = BarButton("Save", Ui::Kind::Primary, right,
                                                gcnew EventHandler(this, &StudentEditor::Save));
        BarButton("Cancel", Ui::Kind::Secondary, right,
                  gcnew EventHandler(this, &StudentEditor::Cancel));
        AcceptButton = save;
        if (IsEdit()) {
            Ui::RoundButton ^ del =
                gcnew Ui::RoundButton("Delete (keeps history)", Ui::Kind::Danger);
            del->Location = Point(30, ClientSize.Height - 20 - del->Height);
            del->Click += gcnew EventHandler(this, &StudentEditor::Deactivate);
            del->Enabled = s.isActive();
            Controls->Add(del);
        }
    }
    static void Section(Ui::Column ^ col, String ^ title) {
        col->Gap(16);
        col->Text(title->ToUpper(), Ui::B(8.25f), Ui::Muted(), 6);
    }

    // Copies the boxes into student_. Returns false (with a message) if
    // something cannot even be read.
    void ReadFields() {
        uarms::Student& s = *student_;
        s.setFirstName(Ui::N(first_->Text->Trim()));
        s.setLastName(Ui::N(last_->Text->Trim()));
        s.setMiddleName(Ui::N(middle_->Text->Trim()));
        s.setPreferredName(Ui::N(preferred_->Text->Trim()));
        s.setDateOfBirth(Ui::N(birth_->Text->Trim()));
        s.setGender(gender_->SelectedIndex == 1 ? uarms::Gender::Female : uarms::Gender::Male);
        s.setNationality(Ui::N(nationality_->Text->Trim()));
        s.setPhone(Ui::N(phone_->Text->Trim()));
        s.setPersonalEmail(Ui::N(email_->Text->Trim()));
        s.setAddress(Ui::N(address_->Text->Trim()));
        s.setGuardianName(Ui::N(guardian_->Text->Trim()));
        s.setGuardianPhone(Ui::N(guardianPhone_->Text->Trim()));
        s.setProgrammeId(programmeIds_[programme_->SelectedIndex]);
        s.setAdmissionYear(ReadWhole(year_, "Admission year"));
        s.setPreviousSchool(Ui::N(school_->Text->Trim()));
        s.setEntryQualification(Ui::N(safe_cast<String ^>(qualification_->SelectedItem)));
    }

    void Save(Object ^, EventArgs ^) {
        error_->Text = "";
        try {
            ReadFields();
            if (IsEdit()) {
                app_->people().updateStudent(*session_, *student_);
                Ui::ToastUnder(this, "Student saved.");
            } else {
                uarms::Created<uarms::Student> created =
                    app_->people().createStudent(*session_, *student_);
                const uarms::Student& c = created.person;
                CreatedForm ^ box = gcnew CreatedForm(
                    "Student saved", Ui::S(c.fullName()),
                    gcnew array<String ^>{"Index number", Ui::S(c.indexNumber()), "Username",
                                               Ui::S(c.username()), "School email",
                                               Ui::S(c.schoolEmail())},
                    Ui::S(created.temporaryPassword));
                box->ShowDialog(this);
            }
            DialogResult = Windows::Forms::DialogResult::OK;
            Close();
        } catch (const uarms::UarmsException& e) {
            error_->Text = Ui::S(e.what());
        }
    }
    void Deactivate(Object ^, EventArgs ^) {
        String ^ name = Ui::S(student_->fullName());
        if (!Ui::Ask(
                this,
                "Delete " + name +
                    "?\n\nTheir record and history are kept,\nbut they can no longer sign in.")) {
            return;
        }
        UI_TRY {
            app_->people().deactivatePerson(*session_, personId_);
            Ui::ToastUnder(this, "Status is now Deactivated. Nothing was removed.");
            DialogResult = Windows::Forms::DialogResult::OK;
            Close();
        }
        UI_CATCH(this)
    }
    void Cancel(Object ^, EventArgs ^) {
        DialogResult = Windows::Forms::DialogResult::Cancel;
        Close();
    }

    int personId_;
    uarms::Student* student_;
    Collections::Generic::List<int> ^ programmeIds_;
    TextBox ^ first_;
    TextBox ^ last_;
    TextBox ^ middle_;
    TextBox ^ preferred_;
    TextBox ^ birth_;
    ComboBox ^ gender_;
    TextBox ^ nationality_;
    TextBox ^ phone_;
    TextBox ^ email_;
    TextBox ^ address_;
    TextBox ^ guardian_;
    TextBox ^ guardianPhone_;
    ComboBox ^ programme_;
    TextBox ^ year_;
    TextBox ^ school_;
    ComboBox ^ qualification_;
    Label ^ error_;
};

} // namespace Forms
