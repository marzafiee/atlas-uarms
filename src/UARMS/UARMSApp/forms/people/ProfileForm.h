#pragma once
// My profile. One form, different rows for each role. Students change
// phone, address and personal email; staff change only their phone.

#include "../common/Ui.h"

namespace Forms {

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

ref class ProfileForm : Ui::AppForm {
public:
    ProfileForm(uarms::data::AppServices* app, uarms::Session* session)
        : Ui::AppForm(app, session, "My profile", 680, 520, false) {
        rows_ = gcnew Collections::Generic::List<String ^>();
        uarms::PeopleService& people = app->people();
        String ^ title;
        String ^ lead;
        if (session->role == uarms::Role::Student) {
            uarms::Student s = people.getStudent(*session, session->personId);
            title = Ui::S(s.fullName());
            lead = "Student, index number " + Ui::S(s.indexNumber()) + ", username " +
                   Ui::S(s.username());
            Row("Preferred name", Ui::S(s.preferredName()));
            Row("School email", Ui::S(s.schoolEmail()));
            Row("Date of birth", Ui::OrDash(s.dateOfBirth()));
            Row("Gender", s.gender() == uarms::Gender::Male ? "Male" : "Female");
            Row("Nationality", Ui::OrDash(s.nationality()));
            Row("Status", StatusText(s));
            Row("Programme", ProgrammeName(s.programmeId()));
            Row("Admission year",
                String::Format("{0} (graduates {1})", s.admissionYear(), s.graduationYear()));
            Row("Guardian", Ui::OrDash(s.guardianName()));
            Row("Previous school", Ui::OrDash(s.previousSchool()));
            phone_ = Ui::S(s.phone());
            address_ = Ui::S(s.address());
            email_ = Ui::S(s.personalEmail());
        } else if (session->role == uarms::Role::Faculty) {
            uarms::Faculty f = people.getFaculty(*session, session->personId);
            title = Ui::S(f.title().empty() ? f.fullName() : f.title() + " " + f.fullName());
            lead = "Lecturer, staff number " + Ui::S(f.staffNumber()) + ", username " +
                   Ui::S(f.username());
            Row("Preferred name", Ui::S(f.preferredName()));
            Row("School email", Ui::S(f.schoolEmail()));
            Row("Title", Ui::OrDash(f.title()));
            Row("Academic rank", Ui::OrDash(f.academicRank()));
            Row("Department", DepartmentCode(f.departmentId()));
            Row("Specialization", Ui::OrDash(f.specialization()));
            Row("Office", Ui::OrDash(f.office()));
            Row("Status", f.isActive() ? "Active" : "Deactivated");
            phone_ = Ui::S(f.phone());
        } else {
            uarms::AdminStaff a = people.getAdminStaff(*session, session->personId);
            title = Ui::S(a.fullName());
            lead = "Admin staff, staff number " + Ui::S(a.staffNumber()) + ", username " +
                   Ui::S(a.username());
            Row("Preferred name", Ui::S(a.preferredName()));
            Row("School email", Ui::S(a.schoolEmail()));
            Row("Job title", Ui::OrDash(a.jobTitle()));
            Row("Unit", Ui::OrDash(a.unit()));
            Row("Hire date", Ui::OrDash(a.hireDate()));
            Row("Office", Ui::OrDash(a.office()));
            phone_ = Ui::S(a.phone());
        }

        Ui::Column col(this, 30, 26, 620);
        col.Kicker("My profile");
        col.Title(title);
        col.Lead(lead);

        // From the registry: label / value pairs in two columns.
        Ui::Card ^ registry = gcnew Ui::Card();
        int lines = (rows_->Count / 2 + 1) / 2;
        registry->Location = Point(30, col.Y + 10);
        registry->Size = Drawing::Size(620, 40 + lines * 24);
        Label ^ heading = Heading("From the registry");
        registry->Controls->Add(heading);
        for (int i = 0; i + 1 < rows_->Count; i += 2) {
            int pair = i / 2;
            int x = pair % 2 == 0 ? 16 : 316;
            int y = 34 + pair / 2 * 24;
            Pair(registry, rows_[i], rows_[i + 1], x, y);
        }
        Controls->Add(registry);

        // Contact details.
        Ui::Card ^ contact = gcnew Ui::Card();
        contact->Location = Point(30, registry->Bottom + 12);
        contact->Size = Drawing::Size(620, 96);
        contact->Controls->Add(Heading("Contact details: you can change these"));
        Ui::Column inner(contact, 16, 16, 588);
        bool student = session->role == uarms::Role::Student;
        int w = student ? 184 : 290;
        phoneBox_ = inner.FieldAt("Phone", nullptr, phone_, 16, w, false);
        if (student) {
            addressBox_ = inner.FieldAt("Address", nullptr, address_, 16 + w + 16, w, false);
            emailBox_ =
                inner.FieldAt("Personal email", nullptr, email_, 16 + 2 * (w + 16), w, false);
        }
        Controls->Add(contact);

        ClientSize = Drawing::Size(680, contact->Bottom + 76);
        Label ^ note = gcnew Label();
        note->Text = "Ask the registry to change anything else.";
        note->ForeColor = Ui::Muted();
        note->AutoSize = true;
        note->Location = Point(30, ClientSize.Height - 46);
        Controls->Add(note);
        int right = BarRight();
        Ui::RoundButton ^ save = BarButton("Save contact details", Ui::Kind::Primary, right,
                                                gcnew EventHandler(this, &ProfileForm::Save));
        BarButton("Close", Ui::Kind::Secondary, right,
                  gcnew EventHandler(this, &ProfileForm::CloseClick));
        AcceptButton = save;
    }

private:
    void Row(String ^ key, String ^ value) {
        rows_->Add(key);
        rows_->Add(value);
    }
    static String ^ StatusText(const uarms::Student& s) {
        if (!s.isActive()) {
            return "Deactivated";
        }
        String ^ status = Ui::S(uarms::toString(s.status())); // ACTIVE
        return status->Substring(0, 1) + status->Substring(1)->ToLower();
    }
    String ^ ProgrammeName(int programmeId) {
        if (programmeId == 0) {
            return "-";
        }
        for (const uarms::Programme& p : app_->academics().listProgrammes(*session_)) {
            if (p.programmeId() == programmeId) {
                return Ui::S(p.name());
            }
        }
        return "-";
    }
    String ^ DepartmentCode(int departmentId) {
        if (departmentId == 0) {
            return "-";
        }
        for (const uarms::Department& d : app_->academics().listDepartments(*session_)) {
            if (d.departmentId() == departmentId) {
                return Ui::S(d.code());
            }
        }
        return "-";
    }
    static Label ^ Heading(String ^ text) {
        Label ^ l = gcnew Label();
        l->Text = text->ToUpper();
        l->Font = Ui::B(8.25f);
        l->ForeColor = Ui::Muted();
        l->AutoSize = true;
        l->Location = Point(16, 12);
        return l;
    }
    static void Pair(Control ^ parent, String ^ key, String ^ value, int x, int y) {
        Label ^ k = gcnew Label();
        k->Text = key;
        k->ForeColor = Ui::Muted();
        k->Location = Point(x, y);
        k->Size = Drawing::Size(120, 20);
        Label ^ v = gcnew Label();
        v->Text = value;
        v->Location = Point(x + 124, y);
        v->Size = Drawing::Size(168, 20);
        v->AutoEllipsis = true;
        parent->Controls->Add(k);
        parent->Controls->Add(v);
        Ui::FitText(v, 168);
    }
    void Save(Object ^, EventArgs ^) {
        UI_TRY {
            uarms::ContactDetails details;
            details.phone = Ui::N(phoneBox_->Text->Trim());
            if (addressBox_ != nullptr) {
                details.address = Ui::N(addressBox_->Text->Trim());
                details.personalEmail = Ui::N(emailBox_->Text->Trim());
            }
            app_->people().updateMyContact(*session_, details);
            Ui::Toast(this, "Contact details saved.");
        }
        UI_CATCH(this)
    }
    void CloseClick(Object ^, EventArgs ^) { Close(); }

    Collections::Generic::List<String ^> ^ rows_;
    String ^ phone_;
    String ^ address_;
    String ^ email_;
    TextBox ^ phoneBox_;
    TextBox ^ addressBox_;
    TextBox ^ emailBox_;
};

} // namespace Forms
