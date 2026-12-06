#pragma once
// Academics (Suzie): departments, programmes, courses and semesters.
// Admin screens on the list pattern. Everything is named by code or name,
// never by database id. Nothing is deleted: courses are switched off.

#include "../common/CrudFormBase.h"
#include "../common/InputDialog.h"

namespace Forms {

using namespace System;
using namespace System::Windows::Forms;

// Department id -> code, for showing and choosing departments.
inline Collections::Generic::Dictionary<int, String ^> ^ DepartmentCodes(uarms::data::AppServices* app, uarms::Session* session) {
    Collections::Generic::Dictionary<int, String ^> ^ codes =
        gcnew Collections::Generic::Dictionary<int, String ^>();
    for (const uarms::Department& d : app->academics().listDepartments(*session)) {
        codes[d.departmentId()] = Ui::S(d.code());
    }
    return codes;
}
inline String ^ CodeOf(Collections::Generic::Dictionary<int, String ^> ^ codes, int id) {
    String ^ code;
    return codes->TryGetValue(id, code) ? code : gcnew String("-");
}
inline array<String ^> ^ CodeList(Collections::Generic::Dictionary<int, String ^> ^ codes) {
    Collections::Generic::List<String ^> ^ list =
        gcnew Collections::Generic::List<String ^>(codes->Values);
    list->Sort();
    return list->ToArray();
}

// ---------------------------------------------------------------- Departments

ref class DepartmentsForm : CrudFormBase {
public:
    DepartmentsForm(uarms::data::AppServices* app, uarms::Session* session)
        : CrudFormBase(app, session, "Departments", "Academics", "Departments",
                       "The departments that offer programmes, own courses and employ lecturers.",
                       nullptr, false) {
        Ui::Columns(grid_, gcnew array<String ^>{"Code", "Name"}, gcnew array<int>{20, 80});
        AddAction("Add department", Ui::Kind::Primary,
                  gcnew EventHandler(this, &DepartmentsForm::Add));
        Reload();
    }

protected:
    virtual int LoadRows(String ^, int, int) override {
        int count = 0;
        for (const uarms::Department& d : app_->academics().listDepartments(*session_)) {
            AddRow(Ui::S(d.code()), Ui::S(d.code()), Ui::S(d.name()));
            ++count;
        }
        return count;
    }

private:
    void Add(Object ^, EventArgs ^) {
        dialog_ = gcnew InputDialog("Add a department", "New department", "Add a department",
                                    nullptr, "Save");
        code_ = dialog_->AddText("Code", "(e.g. CSIS)", "");
        name_ = dialog_->AddText("Name", "(e.g. Computer Science and Information Systems)", "");
        dialog_->Finish();
        dialog_->Saving += gcnew EventHandler(this, &DepartmentsForm::Save);
        if (dialog_->ShowDialog(this) == Windows::Forms::DialogResult::OK) {
            Reload();
        }
    }
    void Save(Object ^, EventArgs ^) {
        uarms::Department d;
        d.setCode(Ui::N(code_->Text));
        d.setName(Ui::N(name_->Text));
        app_->academics().addDepartment(*session_, d);
        dialog_->Done();
    }

    InputDialog ^ dialog_;
    TextBox ^ code_;
    TextBox ^ name_;
};

// ---------------------------------------------------------------- Programmes

ref class ProgrammesForm : CrudFormBase {
public:
    ProgrammesForm(uarms::data::AppServices* app, uarms::Session* session)
        : CrudFormBase(app, session, "Programmes", "Academics", "Programmes",
                       "Degree programmes, how long they take and the units needed to graduate.",
                       nullptr, false) {
        Ui::Columns(
            grid_,
            gcnew array<String ^>{"Code", "Name", "Department", "Years", "Units to graduate"},
            gcnew array<int>{14, 40, 16, 10, 20});
        AddAction("Add programme", Ui::Kind::Primary,
                  gcnew EventHandler(this, &ProgrammesForm::Add));
        Reload();
    }

protected:
    virtual int LoadRows(String ^, int, int) override {
        departments_ = DepartmentCodes(app_, session_);
        int count = 0;
        for (const uarms::Programme& p : app_->academics().listProgrammes(*session_)) {
            AddRow(Ui::S(p.code()), Ui::S(p.code()), Ui::S(p.name()),
                   CodeOf(departments_, p.departmentId()), p.durationYears().ToString(),
                   Ui::Credits(p.creditsRequired()));
            ++count;
        }
        return count;
    }

private:
    void Add(Object ^, EventArgs ^) {
        dialog_ = gcnew InputDialog("Add a programme", "New programme", "Add a programme", nullptr,
                                    "Save");
        code_ = dialog_->AddTextLeft("Code", "(e.g. BSC-CS)", "");
        years_ = dialog_->AddTextRight("Years", nullptr, "4");
        name_ = dialog_->AddText("Name", "(e.g. BSc Computer Science)", "");
        department_ = dialog_->AddChoice("Department", nullptr, CodeList(departments_));
        units_ = dialog_->AddText("Units needed to graduate", nullptr, "33.5");
        dialog_->Finish();
        dialog_->Saving += gcnew EventHandler(this, &ProgrammesForm::Save);
        if (dialog_->ShowDialog(this) == Windows::Forms::DialogResult::OK) {
            Reload();
        }
    }
    void Save(Object ^, EventArgs ^) {
        uarms::Programme p;
        p.setCode(Ui::N(code_->Text));
        p.setName(Ui::N(name_->Text));
        p.setDurationYears(ReadWhole(years_, "Years"));
        p.setCreditsRequired(ReadNumber(units_, "Units"));
        p.setDepartmentId(DepartmentId());
        app_->academics().addProgramme(*session_, p);
        dialog_->Done();
    }
    int DepartmentId() {
        String ^ code = safe_cast<String ^>(department_->SelectedItem);
        if (code == nullptr) {
            throw uarms::ValidationError("Add a department first.");
        }
        return app_->academics().getDepartment(*session_, Ui::N(code)).departmentId();
    }

    Collections::Generic::Dictionary<int, String ^> ^ departments_;
    InputDialog ^ dialog_;
    TextBox ^ code_;
    TextBox ^ years_;
    TextBox ^ name_;
    ComboBox ^ department_;
    TextBox ^ units_;
};

// ---------------------------------------------------------------- Courses

ref class CoursesForm : CrudFormBase {
public:
    CoursesForm(uarms::data::AppServices* app, uarms::Session* session)
        : CrudFormBase(app, session, "Courses", "Academics", "Courses",
                       "The course catalogue. A course is never deleted: switch it off instead.",
                       nullptr, false) {
        Ui::Columns(grid_,
                    gcnew array<String ^>{"Code", "Title", "Units", "Department", "Status"},
                    gcnew array<int>{14, 46, 10, 14, 16});
        AddAction("Add course", Ui::Kind::Primary, gcnew EventHandler(this, &CoursesForm::Add));
        switch_ = AddAction("Switch off", Ui::Kind::Secondary,
                            gcnew EventHandler(this, &CoursesForm::Switch));
        edit_ =
            AddAction("Edit", Ui::Kind::Secondary, gcnew EventHandler(this, &CoursesForm::Edit));
        active_ = gcnew Collections::Generic::Dictionary<String ^, bool>();
        Reload();
    }

protected:
    virtual int LoadRows(String ^, int, int) override {
        departments_ = DepartmentCodes(app_, session_);
        active_->Clear();
        int count = 0;
        for (const uarms::Course& c : app_->academics().listCourses(*session_, true)) {
            String ^ code = Ui::S(c.code());
            DataGridViewRow ^ row = AddRow(
                code, code, Ui::S(c.title()), Ui::Credits(c.credits()),
                CodeOf(departments_, c.departmentId()), c.isActive() ? "Active" : "Switched off");
            active_[code] = c.isActive();
            if (!c.isActive()) {
                for (int i = 0; i < 5; ++i) {
                    Ui::MuteCell(row, i);
                }
            }
            ++count;
        }
        return count;
    }
    virtual void SelectionChanged() override {
        String ^ code = safe_cast<String ^>(SelectedTag());
        edit_->Enabled = code != nullptr;
        switch_->Enabled = code != nullptr;
        bool on = code != nullptr && active_->ContainsKey(code) && active_[code];
        switch_->Text = code == nullptr || on ? "Switch off" : "Switch on";
        switch_->Invalidate();
    }
    virtual void OpenRow() override { Edit(nullptr, nullptr); }
    virtual String ^ Hint() override { return "Double-click a course to edit it."; }

private:
    InputDialog ^ CourseDialog(String ^ title, String ^ kicker,
                                    String ^ heading, String ^ lead) {
        dialog_ = gcnew InputDialog(title, kicker, heading, lead, "Save");
        return dialog_;
    }
    void Add(Object ^, EventArgs ^) {
        CourseDialog("Add a course", "New course", "Add a course", nullptr);
        code_ = dialog_->AddTextLeft("Code", "(e.g. CS313)", "");
        units_ = dialog_->AddTextRight("Units", "(e.g. 1.0 or 0.5)", "1.0");
        title_ = dialog_->AddText("Title", nullptr, "");
        department_ = dialog_->AddChoice("Department", nullptr, CodeList(departments_));
        dialog_->Finish();
        dialog_->Saving += gcnew EventHandler(this, &CoursesForm::SaveNew);
        if (dialog_->ShowDialog(this) == Windows::Forms::DialogResult::OK) {
            Reload();
        }
    }
    void SaveNew(Object ^, EventArgs ^) {
        uarms::Course c;
        c.setCode(Ui::N(code_->Text));
        c.setTitle(Ui::N(title_->Text));
        c.setCredits(ReadNumber(units_, "Units"));
        c.setDepartmentId(DepartmentId());
        app_->academics().addCourse(*session_, c);
        dialog_->Done();
    }
    void Edit(Object ^, EventArgs ^) {
        String ^ code = safe_cast<String ^>(SelectedTag());
        if (code == nullptr) {
            return;
        }
        UI_TRY {
            uarms::Course c = app_->academics().getCourse(*session_, Ui::N(code));
            editingId_ = c.courseId();
            CourseDialog("Edit course", "Edit course", code, "The course code never changes.");
            title_ = dialog_->AddText("Title", nullptr, Ui::S(c.title()));
            units_ = dialog_->AddTextLeft("Units", "(e.g. 1.0 or 0.5)", Ui::Credits(c.credits()));
            dialog_->AddTextRight("Code", nullptr, code)->ReadOnly = true;
            department_ = dialog_->AddChoice("Department", nullptr, CodeList(departments_));
            department_->SelectedItem = CodeOf(departments_, c.departmentId());
            dialog_->Finish();
            dialog_->Saving += gcnew EventHandler(this, &CoursesForm::SaveEdit);
            if (dialog_->ShowDialog(this) == Windows::Forms::DialogResult::OK) {
                Reload();
            }
        }
        UI_CATCH(this)
    }
    void SaveEdit(Object ^, EventArgs ^) {
        uarms::Course c;
        c.setCourseId(editingId_);
        c.setTitle(Ui::N(title_->Text));
        c.setCredits(ReadNumber(units_, "Units"));
        c.setDepartmentId(DepartmentId());
        app_->academics().updateCourse(*session_, c);
        dialog_->Done();
    }
    void Switch(Object ^, EventArgs ^) {
        String ^ code = safe_cast<String ^>(SelectedTag());
        if (code == nullptr) {
            return;
        }
        bool turnOn = !active_[code];
        String ^ question =
            turnOn ? "Switch " + code + " back on?"
                   : "Switch " + code + " off?\n\nIt stays in old records but cannot be offered.";
        if (!Ui::Ask(this, question)) {
            return;
        }
        UI_TRY {
            app_->academics().setCourseActive(*session_, Ui::N(code), turnOn);
            Reload();
        }
        UI_CATCH(this)
    }
    int DepartmentId() {
        String ^ code = safe_cast<String ^>(department_->SelectedItem);
        if (code == nullptr) {
            throw uarms::ValidationError("Add a department first.");
        }
        return app_->academics().getDepartment(*session_, Ui::N(code)).departmentId();
    }

    Collections::Generic::Dictionary<int, String ^> ^ departments_;
    Collections::Generic::Dictionary<String ^, bool> ^ active_;
    Ui::RoundButton ^ edit_;
    Ui::RoundButton ^ switch_;
    InputDialog ^ dialog_;
    TextBox ^ code_;
    TextBox ^ title_;
    TextBox ^ units_;
    ComboBox ^ department_;
    int editingId_;
};

// ---------------------------------------------------------------- Semesters

ref class SemestersForm : CrudFormBase {
public:
    SemestersForm(uarms::data::AppServices* app, uarms::Session* session)
        : CrudFormBase(
              app, session, "Semesters", "Academics", "Semesters",
              "Students register only in the current semester. Only one semester is current.",
              nullptr, false) {
        Ui::Columns(grid_, gcnew array<String ^>{"Name", "Starts", "Ends", "Current"},
                    gcnew array<int>{34, 22, 22, 22});
        AddAction("Add semester", Ui::Kind::Primary, gcnew EventHandler(this, &SemestersForm::Add));
        current_ = AddAction("Make current", Ui::Kind::Secondary,
                             gcnew EventHandler(this, &SemestersForm::MakeCurrent));
        Reload();
    }

protected:
    virtual int LoadRows(String ^, int, int) override {
        int count = 0;
        for (const uarms::Semester& s : app_->academics().listSemesters(*session_)) {
            DataGridViewRow ^ row =
                AddRow(Ui::S(s.name()), Ui::S(s.name()), Ui::S(s.startDate()), Ui::S(s.endDate()),
                       s.isCurrent() ? "Current" : "");
            if (s.isCurrent()) {
                row->DefaultCellStyle->Font = Ui::B(9.75f);
            }
            ++count;
        }
        return count;
    }
    virtual void SelectionChanged() override { current_->Enabled = SelectedTag() != nullptr; }

private:
    void Add(Object ^, EventArgs ^) {
        dialog_ =
            gcnew InputDialog("Add a semester", "New semester", "Add a semester",
                              "A new semester is not current until you make it current.", "Save");
        name_ = dialog_->AddText("Name", "(e.g. Spring 2027)", "");
        start_ = dialog_->AddTextLeft("Start date", nullptr, "");
        end_ = dialog_->AddTextRight("End date", nullptr, "");
        Ui::SetCue(start_, "yyyy-mm-dd");
        Ui::SetCue(end_, "yyyy-mm-dd");
        dialog_->Finish();
        dialog_->Saving += gcnew EventHandler(this, &SemestersForm::Save);
        if (dialog_->ShowDialog(this) == Windows::Forms::DialogResult::OK) {
            Reload();
        }
    }
    void Save(Object ^, EventArgs ^) {
        uarms::Semester s;
        s.setName(Ui::N(name_->Text));
        s.setStartDate(Ui::N(start_->Text->Trim()));
        s.setEndDate(Ui::N(end_->Text->Trim()));
        app_->academics().addSemester(*session_, s);
        dialog_->Done();
    }
    void MakeCurrent(Object ^, EventArgs ^) {
        String ^ name = safe_cast<String ^>(SelectedTag());
        if (name == nullptr ||
            !Ui::Ask(this, "Make " + name + " the current semester?\n\nStudents will register in " +
                               name + " from now on.")) {
            return;
        }
        UI_TRY {
            app_->academics().setCurrentSemester(*session_, Ui::N(name));
            Reload();
        }
        UI_CATCH(this)
    }

    Ui::RoundButton ^ current_;
    InputDialog ^ dialog_;
    TextBox ^ name_;
    TextBox ^ start_;
    TextBox ^ end_;
};

} // namespace Forms
