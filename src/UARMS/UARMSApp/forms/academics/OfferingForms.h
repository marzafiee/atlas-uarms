#pragma once
// Academics (Suzie): course offerings, class lists, registrations, the
// course catalogue, a student's "Register for courses" and a lecturer's
// "My classes". Courses are named by code and always mean the offering
// in the semester shown (registration: the current semester).

#include "../common/CrudFormBase.h"
#include "../common/InputDialog.h"

namespace Forms {

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

inline String ^ Seats(const uarms::OfferingInfo& o) {
    String ^ text = String::Format("{0} / {1}", o.enrolled, o.offering.capacity());
    return o.seatsLeft() == 0 ? text + "  full" : text;
}

// ---------------------------------------------------------------- Class list

ref class ClassListForm : Ui::AppForm {
public:
    ClassListForm(uarms::data::AppServices* app, uarms::Session* session, String ^ courseCode)
        : Ui::AppForm(app, session, "Class list", 680, 540, false) {
        uarms::Semester semester = app->academics().currentSemester(*session);
        uarms::OfferingInfo info =
            app->academics().getOffering(*session, Ui::N(courseCode), semester.name());
        std::vector<uarms::ClassListEntry> students =
            app->registration().classList(*session, Ui::N(courseCode));

        Ui::Column col(this, 30, 26, 620);
        col.Kicker("Class list, " + Ui::S(info.course.code()));
        col.SmallTitle(Ui::S(info.course.title()));
        String ^ lecturer =
            info.lecturerName.empty() ? "no lecturer yet" : Ui::S(info.lecturerName);
        col.Lead(String::Format("{0}, {1}. {2} of {3} seats taken.", Ui::S(semester.name()),
                                lecturer, (int)students.size(), info.offering.capacity()));

        DataGridView ^ grid = Ui::MakeGrid();
        Ui::Columns(grid, gcnew array<String ^>{"#", "Index", "Name", "School email"},
                    gcnew array<int>{6, 16, 34, 44});
        int number = 1;
        for (const uarms::ClassListEntry& e : students) {
            int row = grid->Rows->Add(number.ToString(), Ui::S(e.student.indexNumber()),
                                      Ui::S(e.student.lastName() + ", " + e.student.firstName()),
                                      Ui::S(e.student.schoolEmail()));
            grid->Rows[row]->Cells[3]->Style->ForeColor = Ui::Muted();
            ++number;
        }
        Ui::Card ^ frame = Ui::Framed(grid);
        frame->Location = Point(30, col.Y + 10);
        frame->Size = Drawing::Size(620, ClientSize.Height - col.Y - 10 - 76);
        Controls->Add(frame);
        if (students.empty()) {
            Label ^ none = gcnew Label();
            none->Text = "Nobody is registered yet.";
            none->ForeColor = Ui::Muted();
            none->AutoSize = true;
            none->Location = Point(42, frame->Top + 52);
            Controls->Add(none);
            none->BringToFront();
        }
        int right = BarRight();
        Ui::RoundButton ^ close =
            BarButton("Close", Ui::Kind::Primary, right,
                      gcnew EventHandler(this, &ClassListForm::CloseClick));
        AcceptButton = close;
    }

private:
    void CloseClick(Object ^, EventArgs ^) { Close(); }
};

// ---------------------------------------------------------------- Offerings (admin)

ref class OfferingsForm : CrudFormBase {
public:
    OfferingsForm(uarms::data::AppServices* app, uarms::Session* session)
        : CrudFormBase(app, session, "Course offerings", "Academics", "Course offerings",
                       "The courses running each semester, with their lecturer and seats.", nullptr,
                       false) {
        semester_ = gcnew ComboBox();
        semester_->DropDownStyle = ComboBoxStyle::DropDownList;
        semester_->FlatStyle = FlatStyle::Flat;
        semester_->Font = Ui::F(10);
        semester_->Width = 220;
        UI_TRY {
            for (const uarms::Semester& s : app->academics().listSemesters(*session)) {
                semester_->Items->Add(Ui::S(s.name()));
                if (s.isCurrent()) {
                    semester_->SelectedIndex = semester_->Items->Count - 1;
                }
            }
        }
        UI_CATCH(this)
        if (semester_->SelectedIndex < 0 && semester_->Items->Count > 0) {
            semester_->SelectedIndex = 0;
        }
        semester_->SelectedIndexChanged +=
            gcnew EventHandler(this, &OfferingsForm::SemesterChanged);
        Label ^ label = gcnew Label();
        label->Text = "Semester";
        label->Font = Ui::B(9);
        label->AutoSize = true;
        AddToolbarLeft(label);
        AddToolbarLeft(semester_);

        Ui::Columns(grid_,
                    gcnew array<String ^>{"Code", "Title", "Units", "Lecturer", "Seats"},
                    gcnew array<int>{12, 38, 8, 26, 16});
        AddAction("Offer a course", Ui::Kind::Primary,
                  gcnew EventHandler(this, &OfferingsForm::Offer));
        list_ = PagerButton("Class list", gcnew EventHandler(this, &OfferingsForm::ClassList));
        cancel_ = PagerButton("Cancel offering", gcnew EventHandler(this, &OfferingsForm::Cancel));
        capacity_ =
            PagerButton("Change capacity", gcnew EventHandler(this, &OfferingsForm::Capacity));
        lecturer_ =
            PagerButton("Assign lecturer", gcnew EventHandler(this, &OfferingsForm::Assign));
        Reload();
    }

protected:
    virtual int LoadRows(String ^, int, int) override {
        String ^ semester = Semester();
        if (semester == nullptr) {
            return 0;
        }
        int count = 0;
        for (const uarms::OfferingInfo& o :
             app_->academics().offeringsIn(*session_, Ui::N(semester))) {
            String ^ code = Ui::S(o.course.code());
            DataGridViewRow ^ row = AddRow(
                code, code, Ui::S(o.course.title()), Ui::Credits(o.course.credits()),
                o.lecturerName.empty() ? gcnew String("Not assigned") : Ui::S(o.lecturerName),
                Seats(o));
            if (o.lecturerName.empty()) {
                Ui::MuteCell(row, 3);
            }
            ++count;
        }
        return count;
    }
    virtual void SelectionChanged() override {
        bool on = SelectedTag() != nullptr;
        lecturer_->Enabled = on;
        capacity_->Enabled = on;
        cancel_->Enabled = on;
        list_->Enabled = on && IsCurrent();
    }
    virtual void OpenRow() override {
        if (IsCurrent()) {
            ClassList(nullptr, nullptr);
        }
    }
    virtual String ^ Hint() override { return "Select a course to change it."; }

private:
    String ^ Semester() { return safe_cast<String ^>(semester_->SelectedItem); }
    String ^ Code() {
        return safe_cast<String ^>(SelectedTag());
    }
    bool IsCurrent() {
        try {
            return Semester() != nullptr &&
                   Ui::S(app_->academics().currentSemester(*session_).name()) == Semester();
        } catch (const uarms::UarmsException&) {
            return false;
        }
    }
    void SemesterChanged(Object ^, EventArgs ^) { Reload(); }

    // "FAC0001  Dr. Kofi Adjei" for every active lecturer.
    array<String ^> ^ Lecturers(bool withNone) {
        Collections::Generic::List<String ^> ^ list =
            gcnew Collections::Generic::List<String ^>();
        if (withNone) {
            list->Add("(assign later)");
        }
        for (const uarms::Faculty& f : app_->people().searchFaculty(*session_, "", 500, 0)) {
            if (f.isActive()) {
                std::string name =
                    f.title().empty() ? f.fullName() : f.title() + " " + f.fullName();
                list->Add(Ui::S(f.staffNumber() + "  " + name));
            }
        }
        return list->ToArray();
    }
    static String ^ FirstWord(Object ^ item) {
        String ^ text = safe_cast<String ^>(item);
        return text == nullptr ? String::Empty : text->Split(L' ')[0];
    }

    void Offer(Object ^, EventArgs ^) {
        if (Semester() == nullptr) {
            Ui::Warn(this, "Add a semester first.");
            return;
        }
        UI_TRY {
            Collections::Generic::List<String ^> ^ courses =
                gcnew Collections::Generic::List<String ^>();
            for (const uarms::Course& c : app_->academics().listCourses(*session_)) {
                courses->Add(Ui::S(c.code() + "  " + c.title()));
            }
            dialog_ = gcnew InputDialog("Offer a course", "Offer a course", Semester(),
                                        "One offering per course per semester.", "Save");
            choice_ = dialog_->AddChoice("Course", nullptr, courses->ToArray());
            box_ = dialog_->AddText("Capacity (seats)", nullptr, "40");
            choice2_ = dialog_->AddChoice("Lecturer", nullptr, Lecturers(true));
            dialog_->Finish();
            dialog_->Saving += gcnew EventHandler(this, &OfferingsForm::SaveOffer);
            if (dialog_->ShowDialog(this) == Windows::Forms::DialogResult::OK) {
                Reload();
            }
        }
        UI_CATCH(this)
    }
    void SaveOffer(Object ^, EventArgs ^) {
        String ^ code = FirstWord(choice_->SelectedItem);
        if (code->Length == 0) {
            throw uarms::ValidationError("Add a course first.");
        }
        app_->academics().createOffering(*session_, Ui::N(code), Ui::N(Semester()),
                                         ReadWhole(box_, "Capacity"));
        if (choice2_->SelectedIndex > 0) {
            app_->academics().assignLecturer(*session_, Ui::N(code), Ui::N(Semester()),
                                             Ui::N(FirstWord(choice2_->SelectedItem)));
        }
        dialog_->Done();
    }

    void Assign(Object ^, EventArgs ^) {
        String ^ code = Code();
        if (code == nullptr) {
            return;
        }
        UI_TRY {
            dialog_ = gcnew InputDialog("Assign a lecturer", "Assign a lecturer",
                                        code + ", " + Semester(), nullptr, "Save");
            choice2_ = dialog_->AddChoice("Lecturer", nullptr, Lecturers(false));
            dialog_->Finish();
            dialog_->Saving += gcnew EventHandler(this, &OfferingsForm::SaveAssign);
            if (dialog_->ShowDialog(this) == Windows::Forms::DialogResult::OK) {
                Reload();
            }
        }
        UI_CATCH(this)
    }
    void SaveAssign(Object ^, EventArgs ^) {
        String ^ staff = FirstWord(choice2_->SelectedItem);
        if (staff->Length == 0) {
            throw uarms::ValidationError("Add a lecturer first (People, Staff).");
        }
        app_->academics().assignLecturer(*session_, Ui::N(Code()), Ui::N(Semester()), Ui::N(staff));
        dialog_->Done();
    }

    void Capacity(Object ^, EventArgs ^) {
        String ^ code = Code();
        if (code == nullptr) {
            return;
        }
        UI_TRY {
            uarms::OfferingInfo info =
                app_->academics().getOffering(*session_, Ui::N(code), Ui::N(Semester()));
            dialog_ =
                gcnew InputDialog("Change capacity", "Change capacity", code + ", " + Semester(),
                                  String::Format("Now {0} seats, {1} registered.",
                                                 info.offering.capacity(), info.enrolled),
                                  "Save");
            box_ = dialog_->AddText("New capacity", nullptr, info.offering.capacity().ToString());
            dialog_->Finish();
            dialog_->Saving += gcnew EventHandler(this, &OfferingsForm::SaveCapacity);
            if (dialog_->ShowDialog(this) == Windows::Forms::DialogResult::OK) {
                Reload();
            }
        }
        UI_CATCH(this)
    }
    void SaveCapacity(Object ^, EventArgs ^) {
        app_->academics().setCapacity(*session_, Ui::N(Code()), Ui::N(Semester()),
                                      ReadWhole(box_, "Capacity"));
        dialog_->Done();
    }

    void Cancel(Object ^, EventArgs ^) {
        String ^ code = Code();
        if (code == nullptr ||
            !Ui::Ask(this, "Cancel " + code + " in " + Semester() +
                               "?\n\nOnly possible while nobody is registered.")) {
            return;
        }
        UI_TRY {
            app_->academics().cancelOffering(*session_, Ui::N(code), Ui::N(Semester()));
            Reload();
        }
        UI_CATCH(this)
    }
    void ClassList(Object ^, EventArgs ^) {
        String ^ code = Code();
        if (code == nullptr) {
            return;
        }
        UI_TRY { (gcnew ClassListForm(app_, session_, code))->ShowDialog(this); }
        UI_CATCH(this)
    }

    ComboBox ^ semester_;
    Ui::RoundButton ^ lecturer_;
    Ui::RoundButton ^ capacity_;
    Ui::RoundButton ^ cancel_;
    Ui::RoundButton ^ list_;
    InputDialog ^ dialog_;
    ComboBox ^ choice_;
    ComboBox ^ choice2_;
    TextBox ^ box_;
};

// ---------------------------------------------------------------- Registrations (admin)

ref class RegistrationsForm : CrudFormBase {
public:
    RegistrationsForm(uarms::data::AppServices* app, uarms::Session* session)
        : CrudFormBase(app, session, "Registrations", "Academics", "Registrations",
                       "Register or drop a course for any student, in the current semester.",
                       "Student index number, e.g. 00012030", false) {
        Ui::Columns(grid_, gcnew array<String ^>{"Code", "Title", "Units", "Lecturer"},
                    gcnew array<int>{14, 46, 10, 30});
        register_ = AddAction("Register for a course", Ui::Kind::Primary,
                              gcnew EventHandler(this, &RegistrationsForm::Register));
        drop_ = PagerButton("Drop course", gcnew EventHandler(this, &RegistrationsForm::Drop));
        Reload();
    }

protected:
    virtual int LoadRows(String ^ query, int, int) override {
        studentId_ = 0;
        student_ = nullptr;
        if (query->Length == 0) {
            return 0;
        }
        uarms::Student s = app_->people().getStudentByIndex(*session_, Ui::N(query));
        studentId_ = s.personId();
        student_ = Ui::S(s.fullName()) + " (" + Ui::S(s.indexNumber()) + ")";
        int count = 0;
        units_ = 0;
        for (const uarms::RegisteredCourse& c :
             app_->registration().coursesOf(*session_, studentId_, true)) {
            String ^ code = Ui::S(c.course.code());
            AddRow(code, code, Ui::S(c.course.title()), Ui::Credits(c.course.credits()),
                   Ui::OrDash(c.lecturerName));
            units_ += c.course.credits();
            ++count;
        }
        return count;
    }
    virtual void SelectionChanged() override {
        register_->Enabled = studentId_ != 0;
        drop_->Enabled = studentId_ != 0 && SelectedTag() != nullptr;
    }
    virtual String ^ Hint() override {
        if (studentId_ == 0) {
            return "Type an index number and press Search.";
        }
        return String::Format("{0}: {1} courses this semester, {2} units.", student_,
                              grid_->Rows->Count, Ui::Credits(units_));
    }

private:
    void Register(Object ^, EventArgs ^) {
        if (studentId_ == 0) {
            return;
        }
        UI_TRY {
            uarms::Semester current = app_->academics().currentSemester(*session_);
            Collections::Generic::List<String ^> ^ open =
                gcnew Collections::Generic::List<String ^>();
            for (const uarms::OfferingInfo& o :
                 app_->academics().offeringsIn(*session_, current.name())) {
                String ^ line = Ui::S(o.course.code() + "  " + o.course.title());
                open->Add(o.seatsLeft() == 0 ? line + "  (full)" : line);
            }
            dialog_ =
                gcnew InputDialog("Register a student", "Register for a course", student_,
                                  "Courses offered in " + Ui::S(current.name()) + ".", "Register");
            choice_ = dialog_->AddChoice("Course", nullptr, open->ToArray());
            dialog_->Finish();
            dialog_->Saving += gcnew EventHandler(this, &RegistrationsForm::SaveRegister);
            if (dialog_->ShowDialog(this) == Windows::Forms::DialogResult::OK) {
                Reload();
            }
        }
        UI_CATCH(this)
    }
    void SaveRegister(Object ^, EventArgs ^) {
        String ^ item = safe_cast<String ^>(choice_->SelectedItem);
        if (item == nullptr) {
            throw uarms::ValidationError("No course is offered this semester.");
        }
        app_->registration().registerForCourse(*session_, studentId_, Ui::N(item->Split(L' ')[0]));
        dialog_->Done();
    }
    void Drop(Object ^, EventArgs ^) {
        String ^ code = safe_cast<String ^>(SelectedTag());
        if (code == nullptr || !Ui::Ask(this, "Drop " + code + " for " + student_ + "?")) {
            return;
        }
        UI_TRY {
            app_->registration().dropCourse(*session_, studentId_, Ui::N(code));
            Reload();
        }
        UI_CATCH(this)
    }

    int studentId_;
    String ^ student_;
    double units_;
    Ui::RoundButton ^ register_;
    Ui::RoundButton ^ drop_;
    InputDialog ^ dialog_;
    ComboBox ^ choice_;
};

// ---------------------------------------------------------------- Catalogue / Register for courses

// Any role: this semester's courses. For a student with canRegister it
// is "Register for courses": a Registered column and Register / Drop.
ref class CatalogueForm : CrudFormBase {
public:
    CatalogueForm(uarms::data::AppServices* app, uarms::Session* session, bool canRegister)
        : CrudFormBase(app, session, canRegister ? "Register for courses" : "Course catalogue",
                       "Academics", canRegister ? "Register for courses" : "Course catalogue",
                       canRegister
                           ? "Courses this semester. Select one, then Register or Drop."
                           : "Courses offered this semester, with their lecturer and seats.",
                       nullptr, false),
          canRegister_(canRegister) {
        mine_ = gcnew Collections::Generic::List<String ^>();
        if (canRegister) {
            Ui::Columns(
                grid_,
                gcnew array<String ^>{"Code", "Title", "Units", "Lecturer", "Seats", "You"},
                gcnew array<int>{12, 36, 8, 22, 12, 12});
            register_ = AddAction("Register", Ui::Kind::Primary,
                                  gcnew EventHandler(this, &CatalogueForm::Register));
            drop_ = AddAction("Drop", Ui::Kind::Secondary,
                              gcnew EventHandler(this, &CatalogueForm::Drop));
        } else {
            Ui::Columns(grid_,
                        gcnew array<String ^>{"Code", "Title", "Units", "Lecturer", "Seats"},
                        gcnew array<int>{12, 40, 8, 26, 14});
        }
        Reload();
    }

protected:
    virtual int LoadRows(String ^, int, int) override {
        mine_->Clear();
        units_ = 0;
        semester_ = Ui::S(app_->academics().currentSemester(*session_).name());
        if (canRegister_) {
            for (const uarms::RegisteredCourse& c :
                 app_->registration().coursesOf(*session_, session_->personId, true)) {
                mine_->Add(Ui::S(c.course.code()));
                units_ += c.course.credits();
            }
        }
        int count = 0;
        for (const uarms::OfferingInfo& o :
             app_->academics().offeringsIn(*session_, Ui::N(semester_))) {
            String ^ code = Ui::S(o.course.code());
            String ^ lecturer =
                o.lecturerName.empty() ? gcnew String("-") : Ui::S(o.lecturerName);
            DataGridViewRow ^ row;
            if (canRegister_) {
                row = AddRow(code, code, Ui::S(o.course.title()), Ui::Credits(o.course.credits()),
                             lecturer, Seats(o),
                             mine_->Contains(code) ? gcnew String("Registered") : String::Empty);
                if (mine_->Contains(code)) {
                    row->DefaultCellStyle->Font = Ui::B(9.75f);
                }
            } else {
                row = AddRow(code, code, Ui::S(o.course.title()), Ui::Credits(o.course.credits()),
                             lecturer, Seats(o));
            }
            ++count;
        }
        return count;
    }
    virtual void SelectionChanged() override {
        if (!canRegister_) {
            return;
        }
        String ^ code = safe_cast<String ^>(SelectedTag());
        register_->Enabled = code != nullptr && !mine_->Contains(code);
        drop_->Enabled = code != nullptr && mine_->Contains(code);
    }
    virtual String ^ Hint() override {
        if (!canRegister_) {
            return semester_ == nullptr ? nullptr : semester_ + ".";
        }
        return String::Format("{0}: you are registered for {1} courses, {2} units.", semester_,
                              mine_->Count, Ui::Credits(units_));
    }

private:
    void Register(Object ^, EventArgs ^) {
        String ^ code = safe_cast<String ^>(SelectedTag());
        if (code == nullptr) {
            return;
        }
        UI_TRY {
            app_->registration().registerForCourse(*session_, session_->personId, Ui::N(code));
            Reload();
            Ui::Toast(this, "You are registered for " + code + ".");
        }
        UI_CATCH(this)
    }
    void Drop(Object ^, EventArgs ^) {
        String ^ code = safe_cast<String ^>(SelectedTag());
        if (code == nullptr || !Ui::Ask(this, "Drop " + code + "?")) {
            return;
        }
        UI_TRY {
            app_->registration().dropCourse(*session_, session_->personId, Ui::N(code));
            Reload();
        }
        UI_CATCH(this)
    }

    bool canRegister_;
    String ^ semester_;
    double units_;
    Collections::Generic::List<String ^> ^ mine_;
    Ui::RoundButton ^ register_;
    Ui::RoundButton ^ drop_;
};

// ---------------------------------------------------------------- My classes (lecturer)

ref class MyClassesForm : CrudFormBase {
public:
    MyClassesForm(uarms::data::AppServices* app, uarms::Session* session)
        : CrudFormBase(app, session, "My classes", "Academics", "My classes",
                       "The courses you teach this semester. Open one to see its class list.",
                       nullptr, false) {
        Ui::Columns(grid_, gcnew array<String ^>{"Code", "Title", "Units", "Students"},
                    gcnew array<int>{14, 52, 12, 22});
        open_ = AddAction("Open class list", Ui::Kind::Primary,
                          gcnew EventHandler(this, &MyClassesForm::Open));
        Reload();
    }

protected:
    virtual int LoadRows(String ^, int, int) override {
        int count = 0;
        for (const uarms::OfferingInfo& o : app_->academics().myTeaching(*session_)) {
            String ^ code = Ui::S(o.course.code());
            AddRow(code, code, Ui::S(o.course.title()), Ui::Credits(o.course.credits()),
                   String::Format("{0} of {1}", o.enrolled, o.offering.capacity()));
            ++count;
        }
        return count;
    }
    virtual void SelectionChanged() override { open_->Enabled = SelectedTag() != nullptr; }
    virtual void OpenRow() override { Open(nullptr, nullptr); }
    virtual String ^ Hint() override {
        return grid_->Rows->Count == 0
                   ? gcnew String("You are not teaching any course this semester.")
                   : gcnew String("Double-click a course to open its class list.");
    }

private:
    void Open(Object ^, EventArgs ^) {
        String ^ code = safe_cast<String ^>(SelectedTag());
        if (code == nullptr) {
            return;
        }
        UI_TRY { (gcnew ClassListForm(app_, session_, code))->ShowDialog(this); }
        UI_CATCH(this)
    }

    Ui::RoundButton ^ open_;
};

} // namespace Forms
