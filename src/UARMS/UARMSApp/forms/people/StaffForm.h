#pragma once
// Staff: lecturers and admin staff on one screen, with a switch at the
// top. Add opens the same editor pattern as students.

#include "../common/CrudFormBase.h"
#include "../common/InputDialog.h"
#include "CreatedForm.h"

namespace Forms {

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

ref class StaffForm : CrudFormBase {
public:
    StaffForm(uarms::data::AppServices* app, uarms::Session* session, bool lecturers)
        : CrudFormBase(app, session, "Staff", "People", "Staff",
                       "Lecturers and admin staff. Same pattern as the Students screen.",
                       "Search by name, username or staff number", true),
          lecturers_(lecturers) {
        search_->Width = 280;
        lecturerTab_ = gcnew Ui::RoundButton("Lecturers", Ui::Kind::Small);
        adminTab_ = gcnew Ui::RoundButton("Admin staff", Ui::Kind::Small);
        lecturerTab_->Click += gcnew EventHandler(this, &StaffForm::ShowLecturers);
        adminTab_->Click += gcnew EventHandler(this, &StaffForm::ShowAdmins);
        // The switch sits left of the search box: move the search box over.
        lecturerTab_->Location = Point(30, toolbarY_ + 4);
        adminTab_->Location = Point(30 + lecturerTab_->Width + 4, toolbarY_ + 4);
        Controls->Add(lecturerTab_);
        Controls->Add(adminTab_);
        int shift = adminTab_->Right + 12 - 30;
        for each (Control ^ c in Controls) {
            if (c != lecturerTab_ && c != adminTab_ && c->Top >= toolbarY_ &&
                c->Top <= toolbarY_ + 6 && c->Left < 500) {
                c->Left += shift;
            }
        }
        add_ =
            AddAction("Add lecturer", Ui::Kind::Primary, gcnew EventHandler(this, &StaffForm::Add));
        departments_ = gcnew Collections::Generic::Dictionary<int, String ^>();
        UI_TRY {
            for (const uarms::Department& d : app->academics().listDepartments(*session)) {
                departments_[d.departmentId()] = Ui::S(d.code());
            }
        }
        UI_CATCH(this)
        SwitchTo(lecturers);
    }

protected:
    virtual int LoadRows(String ^ query, int offset, int limit) override {
        int count = 0;
        if (lecturers_) {
            for (const uarms::Faculty& f :
                 app_->people().searchFaculty(*session_, Ui::N(query), limit, offset)) {
                String ^ dept;
                if (!departments_->TryGetValue(f.departmentId(), dept)) {
                    dept = "-";
                }
                String ^ name =
                    Ui::S(f.title().empty() ? f.fullName() : f.title() + " " + f.fullName());
                DataGridViewRow ^ row =
                    AddRow(f.personId(), Ui::S(f.staffNumber()), name, Ui::S(f.username()),
                           Ui::OrDash(f.academicRank()), dept);
                Ui::MuteCell(row, 2);
                if (!f.isActive()) {
                    row->Cells[1]->Value = name + " (deactivated)";
                    Ui::MuteCell(row, 1);
                }
                ++count;
            }
        } else {
            for (const uarms::AdminStaff& a :
                 app_->people().searchAdminStaff(*session_, Ui::N(query), limit, offset)) {
                DataGridViewRow ^ row =
                    AddRow(a.personId(), Ui::S(a.staffNumber()), Ui::S(a.fullName()),
                           Ui::S(a.username()), Ui::OrDash(a.jobTitle()), Ui::OrDash(a.unit()));
                Ui::MuteCell(row, 2);
                if (!a.isActive()) {
                    Ui::MuteCell(row, 1);
                }
                ++count;
            }
        }
        return count;
    }
    virtual void OpenRow() override {
        if (lecturers_) {
            EditLecturer(SelectedId());
        }
    }
    virtual String ^ Hint() override {
        if (!lecturers_) {
            return nullptr;
        }
        return "Double-click a lecturer to edit their rank and department.";
    }

private:
    void SwitchTo(bool lecturers) {
        lecturers_ = lecturers;
        String ^ mark = gcnew String(L"\x25CF ");
        lecturerTab_->Text = (lecturers ? mark : String::Empty) + "Lecturers";
        adminTab_->Text = (lecturers ? String::Empty : mark) + "Admin staff";
        lecturerTab_->Invalidate();
        adminTab_->Invalidate();
        add_->Text = lecturers ? "Add lecturer" : "Add admin staff";
        add_->Width = TextRenderer::MeasureText(add_->Text, add_->Font).Width + 38;
        add_->Left = ClientSize.Width - 30 - add_->Width;
        if (lecturers) {
            Ui::Columns(
                grid_,
                gcnew array<String ^>{"Staff no", "Name", "Username", "Rank", "Department"},
                gcnew array<int>{12, 28, 20, 22, 14});
        } else {
            Ui::Columns(
                grid_,
                gcnew array<String ^>{"Staff no", "Name", "Username", "Job title", "Unit"},
                gcnew array<int>{12, 28, 20, 22, 14});
        }
        search_->Clear();
        Reload();
    }
    void ShowLecturers(Object ^, EventArgs ^) { SwitchTo(true); }
    void ShowAdmins(Object ^, EventArgs ^) { SwitchTo(false); }

    array<String ^> ^ DepartmentCodes() {
        Collections::Generic::List<String ^> ^ codes =
            gcnew Collections::Generic::List<String ^>();
        codes->Add("(not chosen yet)");
        for each (String ^ code in departments_->Values) {
            codes->Add(code);
        }
        return codes->ToArray();
    }
    int DepartmentIdFor(ComboBox ^ box) {
        String ^ code = safe_cast<String ^>(box->SelectedItem);
        for each (Collections::Generic::KeyValuePair<int, String ^> pair in departments_) {
            if (pair.Value == code) {
                return pair.Key;
            }
        }
        return 0;
    }

    // ---- add ----
    void Add(Object ^, EventArgs ^) {
        dialog_ = gcnew InputDialog(
            lecturers_ ? "Add a lecturer" : "Add admin staff",
            lecturers_ ? "New lecturer" : "New admin staff",
            lecturers_ ? "Add a lecturer" : "Add an admin staff member",
            "The staff number, username and school email are made by the system.", "Save");
        f1_ = dialog_->AddTextLeft("First name", nullptr, "");
        f2_ = dialog_->AddTextRight("Last name", nullptr, "");
        if (lecturers_) {
            f3_ = dialog_->AddTextLeft("Title", "(e.g. Dr.)", "");
            f4_ = dialog_->AddTextRight("Academic rank", nullptr, "Lecturer");
            c1_ = dialog_->AddChoice("Department", nullptr, DepartmentCodes());
        } else {
            f3_ = dialog_->AddTextLeft("Job title", nullptr, "Registrar");
            f4_ = dialog_->AddTextRight("Unit", nullptr, "Registry");
        }
        dialog_->Finish();
        dialog_->Saving += gcnew EventHandler(this, &StaffForm::SaveNew);
        if (dialog_->ShowDialog(this) == Windows::Forms::DialogResult::OK) {
            Reload();
        }
    }
    void SaveNew(Object ^, EventArgs ^) {
        String ^ kicker = lecturers_ ? "Lecturer saved" : "Admin staff saved";
        if (lecturers_) {
            uarms::Faculty f;
            f.setFirstName(Ui::N(f1_->Text->Trim()));
            f.setLastName(Ui::N(f2_->Text->Trim()));
            f.setTitle(Ui::N(f3_->Text->Trim()));
            f.setAcademicRank(Ui::N(f4_->Text->Trim()));
            f.setDepartmentId(DepartmentIdFor(c1_));
            uarms::Created<uarms::Faculty> c = app_->people().createFaculty(*session_, f);
            dialog_->Done();
            ShowCreated(kicker, Ui::S(c.person.fullName()), Ui::S(c.person.staffNumber()),
                        Ui::S(c.person.username()), Ui::S(c.temporaryPassword));
        } else {
            uarms::AdminStaff a;
            a.setFirstName(Ui::N(f1_->Text->Trim()));
            a.setLastName(Ui::N(f2_->Text->Trim()));
            a.setJobTitle(Ui::N(f3_->Text->Trim()));
            a.setUnit(Ui::N(f4_->Text->Trim()));
            uarms::Created<uarms::AdminStaff> c = app_->people().createAdminStaff(*session_, a);
            dialog_->Done();
            ShowCreated(kicker, Ui::S(c.person.fullName()), Ui::S(c.person.staffNumber()),
                        Ui::S(c.person.username()), Ui::S(c.temporaryPassword));
        }
    }
    void ShowCreated(String ^ kicker, String ^ name, String ^ number,
                     String ^ username, String ^ password) {
        (gcnew CreatedForm(kicker, name,
                           gcnew array<String ^>{"Staff number", number, "Username", username,
                                                      "School email", username + "@ashesi.edu.gh"},
                           password))
            ->ShowDialog(this);
    }

    // ---- edit a lecturer ----
    void EditLecturer(int personId) {
        if (personId == 0) {
            return;
        }
        UI_TRY {
            editing_ = new uarms::Faculty(app_->people().getFaculty(*session_, personId));
            dialog_ = gcnew InputDialog(
                "Edit lecturer", "Edit lecturer, " + Ui::S(editing_->staffNumber()),
                Ui::S(editing_->fullName()), "The staff number and username never change.", "Save");
            f3_ = dialog_->AddTextLeft("Title", "(e.g. Dr.)", Ui::S(editing_->title()));
            f4_ = dialog_->AddTextRight("Academic rank", nullptr, Ui::S(editing_->academicRank()));
            c1_ = dialog_->AddChoice("Department", nullptr, DepartmentCodes());
            String ^ code;
            if (departments_->TryGetValue(editing_->departmentId(), code)) {
                c1_->SelectedItem = code;
            }
            f1_ = dialog_->AddTextLeft("Specialization", "(optional)",
                                       Ui::S(editing_->specialization()));
            f2_ = dialog_->AddTextRight("Office", "(optional)", Ui::S(editing_->office()));
            dialog_->Finish();
            dialog_->Saving += gcnew EventHandler(this, &StaffForm::SaveEdit);
            if (dialog_->ShowDialog(this) == Windows::Forms::DialogResult::OK) {
                Reload();
            }
        }
        UI_CATCH(this)
        delete editing_;
        editing_ = nullptr;
    }
    void SaveEdit(Object ^, EventArgs ^) {
        editing_->setTitle(Ui::N(f3_->Text->Trim()));
        editing_->setAcademicRank(Ui::N(f4_->Text->Trim()));
        editing_->setDepartmentId(DepartmentIdFor(c1_));
        editing_->setSpecialization(Ui::N(f1_->Text->Trim()));
        editing_->setOffice(Ui::N(f2_->Text->Trim()));
        app_->people().updateFaculty(*session_, *editing_);
        dialog_->Done();
    }

    bool lecturers_;
    Ui::RoundButton ^ lecturerTab_;
    Ui::RoundButton ^ adminTab_;
    Ui::RoundButton ^ add_;
    Collections::Generic::Dictionary<int, String ^> ^ departments_;
    InputDialog ^ dialog_;
    TextBox ^ f1_;
    TextBox ^ f2_;
    TextBox ^ f3_;
    TextBox ^ f4_;
    ComboBox ^ c1_;
    uarms::Faculty* editing_ = nullptr;
};

} // namespace Forms
