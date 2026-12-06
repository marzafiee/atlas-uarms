#pragma once
// Records screens (Favour's services, drawn in the same style as the rest):
//   FeesForm           admin: who owes, add a charge, record a payment
//   StatementForm      one student's charges, payments and balance (My fees)
//   TranscriptsForm    admin: find a student, open their transcript
//   TranscriptForm     one student's grades, CGPA and honours (My transcript)
//   GraduatingListForm admin: who can graduate, with honours
//   EnterGradesForm    lecturer: scores for the courses they teach
// The rules (who may do what, grade letters, CGPA, balances) all live in
// UARMSCore; these screens only show the results and pass on what is typed.

#include "../common/CrudFormBase.h"
#include "../common/InputDialog.h"
#include "records/Money.h"

#include <algorithm>
#include <string>
#include <vector>

namespace Forms {

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

// ---------------------------------------------------------------- helpers

// "25,000.00" (Favour's money::format), for every amount on screen.
inline String ^ Ghs(double amount) { return Ui::S(uarms::money::format(amount)); }

// Reads an amount of money. Commas are thousands ("25,000" is 25000), so
// they are removed rather than read as a decimal point.
inline double ReadMoney(TextBox ^ box, String ^ field) {
    double value;
    String ^ text = box->Text->Trim()->Replace(",", "")->Replace("GHS", "")->Trim();
    if (!Double::TryParse(text, Globalization::NumberStyles::Float,
                          Globalization::CultureInfo::InvariantCulture, value)) {
        throw uarms::ValidationError(Ui::N(field) + " must be an amount, e.g. 2500 or 2500.50");
    }
    return value;
}

// "Active", "Graduated", "Deactivated": the same words as Students.
inline String ^ StatusWord(const uarms::Student& s) {
    if (!s.isActive()) {
        return "Deactivated";
    }
    String ^ status = Ui::S(uarms::toString(s.status()));
    return status->Substring(0, 1) + status->Substring(1)->ToLower();
}

// The word in the Fees pill: amber while money is owed.
inline String ^ BalanceWord(double balance) {
    if (balance > 0) {
        return "Owes";
    }
    if (balance < 0) {
        return "In credit";
    }
    return "Paid up";
}

// "Balance now GHS 15,000.00 owed." / "Now fully paid." for a toast.
inline String ^ BalanceSentence(double balance) {
    if (balance > 0) {
        return "Balance now GHS " + Ghs(balance) + " owed.";
    }
    if (balance < 0) {
        return "Now GHS " + Ghs(-balance) + " in credit.";
    }
    return "Now fully paid.";
}

// A summary figure in a dialog: a small heading, a big number, a line.
inline Ui::Card ^ Figure(Control ^ parent, int x, int y, int width, String ^ kicker,
                         String ^ number, String ^ sub) {
    Ui::Card ^ card = gcnew Ui::Card();
    card->Location = Point(x, y);
    card->Size = Drawing::Size(width, 84);
    Label ^ k = gcnew Label();
    k->Text = kicker->ToUpper();
    k->Font = Ui::B(8.25f);
    k->ForeColor = Ui::Muted();
    k->AutoSize = true;
    k->Location = Point(16, 12);
    card->Controls->Add(k);
    Label ^ n = gcnew Label();
    n->Text = number;
    n->Font = Ui::B(18);
    n->ForeColor = Ui::Ink();
    n->AutoSize = true;
    n->Location = Point(13, 28);
    card->Controls->Add(n);
    Label ^ s = gcnew Label();
    s->Text = sub;
    s->Font = Ui::F(9);
    s->ForeColor = Ui::Muted();
    s->AutoEllipsis = true;
    s->Location = Point(16, 60);
    s->Size = Drawing::Size(width - 28, 18);
    card->Controls->Add(s);
    parent->Controls->Add(card);
    return card;
}

// A muted line shown inside an empty grid ("No grades yet.").
inline Label ^ EmptyNote(Control ^ frame, String ^ text) {
    Label ^ note = gcnew Label();
    note->Text = text;
    note->Font = Ui::F(9.75f);
    note->ForeColor = Ui::Muted();
    note->BackColor = Ui::White();
    note->AutoSize = true;
    note->Location = Point(14, 52);
    note->Visible = false;
    frame->Controls->Add(note);
    note->BringToFront();
    return note;
}

// Right-aligns a number column (amounts, scores).
inline void RightAlign(DataGridView ^ grid, int column) {
    grid->Columns[column]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleRight;
    grid->Columns[column]->DefaultCellStyle->Padding = Windows::Forms::Padding(0, 0, 14, 0);
    grid->Columns[column]->HeaderCell->Style->Alignment =
        DataGridViewContentAlignment::MiddleRight;
    grid->Columns[column]->HeaderCell->Style->Padding = Windows::Forms::Padding(0, 0, 14, 0);
}

// One line of a fee statement, so charges and payments can be shown in
// date order.
struct FeeLine {
    std::string date; // "YYYY-MM-DD"
    bool payment;
    std::string what;
    double amount;
};
inline bool EarlierLine(const FeeLine& a, const FeeLine& b) { return a.date < b.date; }

// ---------------------------------------------------------------- One student's fees

ref class StatementForm : Ui::AppForm {
public:
    StatementForm(uarms::data::AppServices* app, uarms::Session* session, int studentId)
        : Ui::AppForm(app, session, "Fees", 720, 590, false) {
        uarms::FeeStatement s = app->fees().statement(*session, studentId);

        Ui::Column col(this, 30, 26, 660);
        if (session->personId == studentId) {
            col.Kicker("My fees");
        } else {
            col.Kicker("Fees and payments");
        }
        col.SmallTitle(Ui::S(s.student.displayName()));
        col.Lead("Index " + Ui::S(s.student.indexNumber()) +
                 ". Every charge and payment, oldest first. Amounts are in GHS.");

        int y = col.Y + 6, w = (660 - 24) / 3;
        Figure(this, 30, y, w, "Charged", Ghs(s.totalCharged),
               String::Format("{0} charge(s)", (int)s.charges.size()));
        Figure(this, 30 + w + 12, y, w, "Paid", Ghs(s.totalPaid),
               String::Format("{0} payment(s)", (int)s.payments.size()));
        String ^ owed = "Fully paid";
        if (s.balance > 0) {
            owed = "Still owed";
        } else if (s.balance < 0) {
            owed = "In credit";
        }
        Figure(this, 30 + 2 * (w + 12), y, w, "Balance", Ghs(Math::Abs(s.balance)), owed);

        std::vector<FeeLine> lines;
        for (const uarms::FeeCharge& c : s.charges) {
            FeeLine line;
            line.date = c.createdAt();
            line.payment = false;
            line.what = c.description() + " (" + c.semesterName() + ")";
            line.amount = c.amount();
            lines.push_back(line);
        }
        for (const uarms::Payment& p : s.payments) {
            FeeLine line;
            line.date = p.paidOn();
            line.payment = true;
            line.what = "Paid by " + uarms::paymentMethodLabel(p.method());
            line.amount = p.amount();
            lines.push_back(line);
        }
        std::stable_sort(lines.begin(), lines.end(), EarlierLine);

        DataGridView ^ grid = Ui::MakeGrid();
        Ui::Columns(grid, gcnew array<String ^>{"Type", "Date", "What", "Amount"},
                    gcnew array<int>{16, 18, 44, 22});
        Ui::UsePills(grid, 0); // Charge grey, Payment green
        RightAlign(grid, 3);
        for (const FeeLine& line : lines) {
            String ^ type = "Charge";
            if (line.payment) {
                type = "Payment";
            }
            grid->Rows->Add(type, Ui::S(line.date), Ui::S(line.what), Ghs(line.amount));
        }
        Ui::Card ^ frame = Ui::Framed(grid);
        frame->Location = Point(30, y + 84 + 14);
        frame->Size = Drawing::Size(660, ClientSize.Height - frame->Top - 76);
        Controls->Add(frame);
        EmptyNote(frame, "No charges or payments yet.")->Visible = lines.empty();
        grid->ClearSelection();

        int right = BarRight();
        AcceptButton = BarButton("Close", Ui::Kind::Primary, right,
                                 gcnew EventHandler(this, &StatementForm::CloseClick));
    }

private:
    void CloseClick(Object ^, EventArgs ^) { Close(); }
};

// ---------------------------------------------------------------- Fees and payments (admin)

ref class FeesForm : CrudFormBase {
public:
    FeesForm(uarms::data::AppServices* app, uarms::Session* session)
        : CrudFormBase(app, session, "Fees and payments", "Records", "Fees and payments",
                       "Add charges, record payments and see who still owes. Amounts are in GHS.",
                       "Search by name, username or index number", true) {
        Ui::Columns(grid_, gcnew array<String ^>{"Index", "Name", "Balance", "Fees"},
                    gcnew array<int>{16, 42, 22, 20});
        RightAlign(grid_, 2);
        Ui::UsePills(grid_, 3); // Owes amber, Paid up green
        payment_ = AddAction("Record payment", Ui::Kind::Primary,
                             gcnew EventHandler(this, &FeesForm::RecordPayment));
        charge_ = AddAction("Add charge", Ui::Kind::Secondary,
                            gcnew EventHandler(this, &FeesForm::AddCharge));
        statement_ =
            PagerButton("Open statement", gcnew EventHandler(this, &FeesForm::OpenStatement));
        Reload();
    }

protected:
    virtual int LoadRows(String ^ query, int offset, int limit) override {
        int count = 0;
        for (const uarms::Student& s :
             app_->people().searchStudents(*session_, Ui::N(query), limit, offset)) {
            double balance = app_->fees().balance(*session_, s.personId());
            DataGridViewRow ^ row = AddRow(s.personId(), Ui::S(s.indexNumber()),
                                           Ui::S(s.fullName()), Ghs(balance), BalanceWord(balance));
            if (balance <= 0) {
                Ui::MuteCell(row, 2);
            }
            ++count;
        }
        return count;
    }
    virtual void SelectionChanged() override {
        bool on = SelectedTag() != nullptr;
        payment_->Enabled = on;
        charge_->Enabled = on;
        statement_->Enabled = on;
    }
    virtual void OpenRow() override { OpenStatement(nullptr, nullptr); }
    virtual String ^ Hint() override {
        return "Select a student to add a charge or record a payment.";
    }

private:
    // The selected student's index number and name, from the row.
    bool PickSelected() {
        if (grid_->SelectedRows->Count == 0) {
            return false;
        }
        DataGridViewRow ^ row = grid_->SelectedRows[0];
        index_ = row->Cells[0]->Value->ToString();
        name_ = row->Cells[1]->Value->ToString();
        return true;
    }

    void OpenStatement(Object ^, EventArgs ^) {
        int id = SelectedId();
        if (id == 0) {
            return;
        }
        UI_TRY { (gcnew StatementForm(app_, session_, id))->ShowDialog(this); }
        UI_CATCH(this)
    }

    void AddCharge(Object ^, EventArgs ^) {
        if (!PickSelected()) {
            return;
        }
        UI_TRY {
            Collections::Generic::List<String ^> ^ names =
                gcnew Collections::Generic::List<String ^>();
            int current = 0;
            for (const uarms::Semester& s : app_->academics().listSemesters(*session_)) {
                names->Add(Ui::S(s.name()));
                if (s.isCurrent()) {
                    current = names->Count - 1;
                }
            }
            if (names->Count == 0) {
                Ui::Warn(this, "Add a semester first (Academics, Semesters).");
                return;
            }
            dialog_ = gcnew InputDialog("Add a fee charge", "Add a fee charge",
                                        name_ + " (" + index_ + ")",
                                        "Money the student owes, for example tuition.", "Save charge");
            semester_ = dialog_->AddChoice("Semester", nullptr, names->ToArray());
            semester_->SelectedIndex = current;
            description_ = dialog_->AddText("Description", nullptr, "Tuition " + names[current]);
            amount_ = dialog_->AddText("Amount", "(GHS)", "");
            dialog_->Finish();
            dialog_->ActiveControl = amount_;
            dialog_->Saving += gcnew EventHandler(this, &FeesForm::SaveCharge);
            if (dialog_->ShowDialog(this) == Windows::Forms::DialogResult::OK) {
                Reload();
                Ui::Toast(this, message_);
            }
        }
        UI_CATCH(this)
    }
    void SaveCharge(Object ^, EventArgs ^) {
        double amount = ReadMoney(amount_, "Amount");
        String ^ semester = safe_cast<String ^>(semester_->SelectedItem);
        uarms::FeeCharge charge = app_->fees().recordCharge(
            *session_, Ui::N(index_), Ui::N(semester), Ui::N(description_->Text->Trim()), amount);
        double balance = app_->fees().balance(*session_, charge.studentId());
        message_ = "Charged GHS " + Ghs(charge.amount()) + ". " + BalanceSentence(balance);
        dialog_->Done();
    }

    void RecordPayment(Object ^, EventArgs ^) {
        if (!PickSelected()) {
            return;
        }
        UI_TRY {
            double balance = app_->fees().balance(*session_, SelectedId());
            String ^ lead = "Nothing is owed right now.";
            String ^ suggested = "";
            if (balance > 0) {
                lead = "Balance now GHS " + Ghs(balance) + ".";
                suggested = Ui::S(uarms::money::fixed2(balance)); // paying it all is the usual case
            }
            Collections::Generic::List<String ^> ^ methods =
                gcnew Collections::Generic::List<String ^>();
            for (uarms::PaymentMethod m : uarms::allPaymentMethods()) {
                methods->Add(Ui::S(uarms::paymentMethodLabel(m)));
            }
            dialog_ = gcnew InputDialog("Record a payment", "Record a payment",
                                        name_ + " (" + index_ + ")", lead, "Save payment");
            amount_ = dialog_->AddTextLeft("Amount", "(GHS)", suggested);
            date_ = dialog_->AddTextRight("Date paid", "(YYYY-MM-DD)", Ui::S(uarms::todayDate()));
            method_ = dialog_->AddChoice("Method", nullptr, methods->ToArray());
            dialog_->Finish();
            dialog_->ActiveControl = amount_;
            dialog_->Saving += gcnew EventHandler(this, &FeesForm::SavePayment);
            if (dialog_->ShowDialog(this) == Windows::Forms::DialogResult::OK) {
                Reload();
                Ui::Toast(this, message_);
            }
        }
        UI_CATCH(this)
    }
    void SavePayment(Object ^, EventArgs ^) {
        double amount = ReadMoney(amount_, "Amount");
        int picked = Math::Max(0, method_->SelectedIndex);
        uarms::PaymentMethod method = uarms::allPaymentMethods()[picked];
        uarms::Payment payment = app_->fees().recordPayment(
            *session_, Ui::N(index_), amount, Ui::N(date_->Text->Trim()), method);
        double balance = app_->fees().balance(*session_, payment.studentId());
        message_ = "Payment of GHS " + Ghs(payment.amount()) + " saved. " + BalanceSentence(balance);
        dialog_->Done();
    }

    Ui::RoundButton ^ payment_;
    Ui::RoundButton ^ charge_;
    Ui::RoundButton ^ statement_;
    InputDialog ^ dialog_;
    ComboBox ^ semester_;
    ComboBox ^ method_;
    TextBox ^ description_;
    TextBox ^ amount_;
    TextBox ^ date_;
    String ^ index_;
    String ^ name_;
    String ^ message_;
};

// ---------------------------------------------------------------- One student's transcript

ref class TranscriptForm : Ui::AppForm {
public:
    TranscriptForm(uarms::data::AppServices* app, uarms::Session* session, int studentId)
        : Ui::AppForm(app, session, "Transcript", 780, 620, false) {
        uarms::Transcript t = app->transcripts().build(*session, studentId);
        text_ = Ui::S(t.print());

        Ui::Column col(this, 30, 26, 720);
        if (session->personId == studentId) {
            col.Kicker("My transcript");
        } else {
            col.Kicker("Transcript");
        }
        col.SmallTitle(Ui::S(t.student().fullName()));
        String ^ programme = "No programme yet";
        if (!t.programmeName().empty()) {
            programme = Ui::S(t.programmeName());
        }
        col.Lead("Index " + Ui::S(t.student().indexNumber()) + ". " + programme +
                 ". Every graded course, oldest semester first.");

        bool graded = !t.grades().empty();
        String ^ gpa = "-";
        String ^ honours = "No grades yet";
        if (graded) {
            gpa = Ui::S(uarms::money::fixed2(t.gpa()));
            honours = "Below 2.00, no class yet";
            if (!t.degreeClass().empty()) {
                honours = Ui::S(t.degreeClass());
            }
        }
        int y = col.Y + 6, w = (720 - 24) / 3;
        Figure(this, 30, y, w, "CGPA", gpa, honours);
        Figure(this, 30 + w + 12, y, w, "Units earned", Ui::S(uarms::money::fixed1(t.creditsEarned())),
               "of " + Ui::S(uarms::money::fixed1(t.creditsAttempted())) + " attempted");
        Figure(this, 30 + 2 * (w + 12), y, w, "Courses", ((int)t.grades().size()).ToString(),
               "graded so far");

        DataGridView ^ grid = Ui::MakeGrid();
        Ui::Columns(grid,
                    gcnew array<String ^>{"Semester", "Code", "Title", "Units", "Score", "Grade",
                                          "Points"},
                    gcnew array<int>{16, 11, 37, 8, 10, 8, 10});
        RightAlign(grid, 3);
        RightAlign(grid, 4);
        RightAlign(grid, 6);
        for (const uarms::Grade& g : t.grades()) {
            String ^ letter = "-";
            if (!g.letter().empty()) {
                letter = Ui::S(g.letter());
            }
            int r = grid->Rows->Add(Ui::S(g.semesterName()), Ui::S(g.courseCode()),
                                    Ui::S(g.courseTitle()), Ui::S(uarms::money::fixed1(g.credits())),
                                    Ui::S(uarms::money::fixed2(g.score())), letter,
                                    Ui::S(uarms::money::fixed2(g.gradePoints())));
            grid->Rows[r]->Cells[0]->Style->ForeColor = Ui::Muted();
            grid->Rows[r]->Cells[5]->Style->Font = Ui::B(9.75f);
        }
        Ui::Card ^ frame = Ui::Framed(grid);
        frame->Location = Point(30, y + 84 + 14);
        frame->Size = Drawing::Size(720, ClientSize.Height - frame->Top - 76);
        Controls->Add(frame);
        EmptyNote(frame, "No graded courses yet. Grades show here once lecturers enter them.")
            ->Visible = !graded;
        grid->ClearSelection();

        int right = BarRight();
        AcceptButton = BarButton("Close", Ui::Kind::Primary, right,
                                 gcnew EventHandler(this, &TranscriptForm::CloseClick));
        Ui::RoundButton ^ copy = BarButton("Copy as text", Ui::Kind::Secondary, right,
                                           gcnew EventHandler(this, &TranscriptForm::CopyClick));
        (gcnew ToolTip())->SetToolTip(copy, "Copies the transcript, ready to paste into Word or an email.");
    }

private:
    void CloseClick(Object ^, EventArgs ^) { Close(); }
    void CopyClick(Object ^, EventArgs ^) {
        try {
            Clipboard::SetText(text_);
            Ui::Toast(this, "Transcript copied. Paste it into Word or an email.");
        } catch (Exception ^) {
            Ui::Warn(this, "Windows did not let us copy right now. Please try again.");
        }
    }

    String ^ text_;
};

// ---------------------------------------------------------------- Transcripts (admin)

ref class TranscriptsForm : CrudFormBase {
public:
    TranscriptsForm(uarms::data::AppServices* app, uarms::Session* session)
        : CrudFormBase(app, session, "Transcripts", "Records", "Transcripts",
                       "Any student's grades, CGPA and honours. Find the student, then open their "
                       "transcript.",
                       "Search by name, username or index number", true) {
        Ui::Columns(grid_, gcnew array<String ^>{"Index", "Name", "Programme", "Status"},
                    gcnew array<int>{14, 32, 38, 16});
        Ui::UsePills(grid_, 3);
        open_ = AddAction("Open transcript", Ui::Kind::Primary,
                          gcnew EventHandler(this, &TranscriptsForm::OpenTranscript));
        programmes_ = gcnew Collections::Generic::Dictionary<int, String ^>();
        UI_TRY {
            for (const uarms::Programme& p : app->academics().listProgrammes(*session)) {
                programmes_[p.programmeId()] = Ui::S(p.name());
            }
        }
        UI_CATCH(this)
        Reload();
    }

protected:
    virtual int LoadRows(String ^ query, int offset, int limit) override {
        int count = 0;
        for (const uarms::Student& s :
             app_->people().searchStudents(*session_, Ui::N(query), limit, offset)) {
            String ^ programme;
            if (!programmes_->TryGetValue(s.programmeId(), programme)) {
                programme = "-";
            }
            AddRow(s.personId(), Ui::S(s.indexNumber()), Ui::S(s.fullName()), programme,
                   StatusWord(s));
            ++count;
        }
        return count;
    }
    virtual void SelectionChanged() override { open_->Enabled = SelectedTag() != nullptr; }
    virtual void OpenRow() override { OpenTranscript(nullptr, nullptr); }
    virtual String ^ Hint() override { return "Double-click a student to open their transcript."; }

private:
    void OpenTranscript(Object ^, EventArgs ^) {
        int id = SelectedId();
        if (id == 0) {
            return;
        }
        UI_TRY { (gcnew TranscriptForm(app_, session_, id))->ShowDialog(this); }
        UI_CATCH(this)
    }

    Ui::RoundButton ^ open_;
    Collections::Generic::Dictionary<int, String ^> ^ programmes_;
};

// ---------------------------------------------------------------- Graduating list (admin)

ref class GraduatingListForm : CrudFormBase {
public:
    GraduatingListForm(uarms::data::AppServices* app, uarms::Session* session)
        : CrudFormBase(app, session, "Graduating list", "Records", "Graduating list",
                       "Students who meet every rule this system can check: enough units for "
                       "their programme, CGPA 2.00 or more, all fees paid, and active.",
                       nullptr, false) {
        Ui::Columns(grid_,
                    gcnew array<String ^>{"Index", "Name", "Programme", "Units", "CGPA",
                                          "Honours"},
                    gcnew array<int>{12, 26, 14, 14, 9, 25});
        RightAlign(grid_, 4);
        open_ = AddAction("Open transcript", Ui::Kind::Primary,
                          gcnew EventHandler(this, &GraduatingListForm::OpenTranscript));
        none_ = EmptyNote(frame_, "No student meets all the rules yet. Students appear here "
                                  "as grades and payments come in.");
        Reload();
    }

protected:
    virtual int LoadRows(String ^, int, int) override {
        int count = 0;
        for (const uarms::GraduateRow& r : app_->graduation().graduatingList(*session_)) {
            AddRow(r.studentId, Ui::S(r.indexNumber), Ui::S(r.firstName + " " + r.lastName),
                   Ui::S(r.programmeCode),
                   Ui::S(uarms::money::fixed1(r.creditsEarned) + " of " +
                         uarms::money::fixed1(r.creditsRequired)),
                   Ui::S(uarms::money::fixed2(r.gpa)), Ui::S(r.degreeClass));
            ++count;
        }
        none_->Visible = count == 0;
        return count;
    }
    virtual void SelectionChanged() override { open_->Enabled = SelectedTag() != nullptr; }
    virtual void OpenRow() override { OpenTranscript(nullptr, nullptr); }
    virtual String ^ Hint() override { return "Double-click a student to open their transcript."; }

private:
    void OpenTranscript(Object ^, EventArgs ^) {
        int id = SelectedId();
        if (id == 0) {
            return;
        }
        UI_TRY { (gcnew TranscriptForm(app_, session_, id))->ShowDialog(this); }
        UI_CATCH(this)
    }

    Ui::RoundButton ^ open_;
    Label ^ none_;
};

// ---------------------------------------------------------------- Enter grades (lecturer)

ref class EnterGradesForm : CrudFormBase {
public:
    EnterGradesForm(uarms::data::AppServices* app, uarms::Session* session)
        : CrudFormBase(app, session, "Enter grades", "Records", "Enter grades",
                       "Final scores (0 to 100) for the courses you teach this semester. The "
                       "letter comes from the grade scale.",
                       nullptr, false) {
        course_ = gcnew ComboBox();
        course_->DropDownStyle = ComboBoxStyle::DropDownList;
        course_->FlatStyle = FlatStyle::Flat;
        course_->Font = Ui::F(10);
        course_->Width = 320;
        UI_TRY {
            for (const uarms::OfferingInfo& o : app->academics().myTeaching(*session)) {
                course_->Items->Add(Ui::S(o.course.code() + "  " + o.course.title()));
            }
        }
        UI_CATCH(this)
        if (course_->Items->Count > 0) {
            course_->SelectedIndex = 0;
        }
        course_->SelectedIndexChanged += gcnew EventHandler(this, &EnterGradesForm::CourseChanged);
        Label ^ label = gcnew Label();
        label->Text = "Course";
        label->Font = Ui::B(9);
        label->AutoSize = true;
        AddToolbarLeft(label);
        AddToolbarLeft(course_);

        Ui::Columns(grid_, gcnew array<String ^>{"Index", "Name", "Score", "Grade", "Status"},
                    gcnew array<int>{14, 40, 12, 12, 22});
        RightAlign(grid_, 2);
        Ui::UsePills(grid_, 4); // Not graded amber, Graded green
        enter_ = AddAction("Enter grade", Ui::Kind::Primary,
                           gcnew EventHandler(this, &EnterGradesForm::EnterGrade));
        none_ = EmptyNote(frame_, "Nobody is registered for this course yet.");
        Reload();
    }

protected:
    virtual int LoadRows(String ^, int, int) override {
        graded_ = 0;
        int count = 0;
        String ^ code = Code();
        if (code != nullptr) {
            uarms::GradeSheet sheet = app_->grading().gradeSheet(*session_, Ui::N(code));
            for (const uarms::GradeSheetRow& r : sheet.rows) {
                String ^ score = "-";
                String ^ letter = "-";
                String ^ status = "Not graded";
                if (r.grade.has_value()) {
                    score = Ui::S(uarms::money::fixed2(r.grade->score()));
                    letter = Ui::S(r.grade->letter());
                    status = "Graded";
                    ++graded_;
                }
                String ^ index = Ui::S(r.student.indexNumber());
                DataGridViewRow ^ row =
                    AddRow(index, index,
                           Ui::S(r.student.lastName() + ", " + r.student.firstName()), score,
                           letter, status);
                row->Cells[3]->Style->Font = Ui::B(9.75f);
                ++count;
            }
        }
        none_->Visible = code != nullptr && count == 0;
        return count;
    }
    virtual void SelectionChanged() override { enter_->Enabled = SelectedTag() != nullptr; }
    virtual void OpenRow() override { EnterGrade(nullptr, nullptr); }
    virtual String ^ Hint() override {
        if (Code() == nullptr) {
            return "You are not teaching any course this semester.";
        }
        return String::Format("{0} of {1} graded. Double-click a student (or press Enter) to "
                              "enter or correct a score.",
                              graded_, grid_->Rows->Count);
    }

private:
    // "CS313" from "CS313  Intermediate Computer Programming".
    String ^ Code() {
        String ^ item = safe_cast<String ^>(course_->SelectedItem);
        if (item == nullptr) {
            return nullptr;
        }
        return item->Split(L' ')[0];
    }
    void CourseChanged(Object ^, EventArgs ^) { Reload(); }

    void EnterGrade(Object ^, EventArgs ^) {
        if (grid_->SelectedRows->Count == 0 || Code() == nullptr) {
            return;
        }
        DataGridViewRow ^ row = grid_->SelectedRows[0];
        rowIndex_ = row->Index;
        index_ = row->Cells[0]->Value->ToString();
        name_ = row->Cells[1]->Value->ToString();
        String ^ now = row->Cells[2]->Value->ToString();
        String ^ lead = "The letter shows as you type. Saving is written to the audit log.";
        String ^ value = "";
        if (!String::Equals(now, "-")) {
            lead = "Now " + now + " (" + row->Cells[3]->Value->ToString() +
                   "). Saving replaces it, and the change is written to the audit log.";
            value = now;
        }
        UI_TRY {
            dialog_ = gcnew InputDialog("Enter a grade", Code(), name_ + " (" + index_ + ")",
                                        lead, "Save grade");
            score_ = dialog_->AddText("Score", "(0 to 100)", value);
            preview_ = gcnew Label();
            preview_->Font = Ui::B(10);
            preview_->ForeColor = Ui::Ink();
            preview_->TextAlign = ContentAlignment::MiddleRight;
            preview_->SetBounds(score_->Right - 200, score_->Top - 24, 200, 20);
            dialog_->Controls->Add(preview_);
            score_->TextChanged += gcnew EventHandler(this, &EnterGradesForm::ScoreTyped);
            ScoreTyped(nullptr, nullptr);
            dialog_->Finish();
            dialog_->ActiveControl = score_;
            dialog_->Saving += gcnew EventHandler(this, &EnterGradesForm::SaveGrade);
            if (dialog_->ShowDialog(this) == Windows::Forms::DialogResult::OK) {
                Reload();
                // Move to the next student, so Enter, score, Enter grades a class quickly.
                int next = rowIndex_ + 1;
                if (next < grid_->Rows->Count) {
                    grid_->ClearSelection();
                    grid_->Rows[next]->Selected = true;
                    grid_->CurrentCell = grid_->Rows[next]->Cells[0];
                }
                Ui::Toast(this, message_);
            }
        }
        UI_CATCH(this)
    }
    // Shows the letter for the score typed so far (from the grade scale).
    void ScoreTyped(Object ^, EventArgs ^) {
        double score;
        String ^ text = score_->Text->Trim()->Replace(",", ".");
        preview_->Text = "";
        if (!Double::TryParse(text, Globalization::NumberStyles::Float,
                              Globalization::CultureInfo::InvariantCulture, score) ||
            score < 0 || score > 100) {
            return;
        }
        try {
            std::string letter = app_->grading().letterFor(score);
            if (!letter.empty()) {
                preview_->Text = "Grade " + Ui::S(letter);
            }
        } catch (const std::exception&) {
            // no preview; Save still checks the score
        }
    }
    void SaveGrade(Object ^, EventArgs ^) {
        double score = ReadNumber(score_, "Score");
        uarms::Grade saved =
            app_->grading().enterGrade(*session_, Ui::N(Code()), Ui::N(index_), score);
        message_ = "Saved " + Ui::S(uarms::money::fixed2(saved.score())) + " (" +
                   Ui::S(saved.letter()) + ") for " + name_ + ".";
        dialog_->Done();
    }

    ComboBox ^ course_;
    Ui::RoundButton ^ enter_;
    Label ^ none_;
    int graded_;
    int rowIndex_;
    InputDialog ^ dialog_;
    TextBox ^ score_;
    Label ^ preview_;
    String ^ index_;
    String ^ name_;
    String ^ message_;
};

} // namespace Forms
