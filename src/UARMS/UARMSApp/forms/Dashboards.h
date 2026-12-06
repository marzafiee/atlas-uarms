#pragma once
// The three dashboards. One base class (DashboardForm) draws the header
// and runs the layout; each role fills the same areas: summary, main and
// side (template method pattern). Every tile opens a working screen;
// the records tiles open Favour's fees, transcript and grades screens.
// Ctrl+K (or Jump to) finds a screen or a person.

#include "academics/CatalogueForms.h"
#include "academics/OfferingForms.h"
#include "common/AppearanceForm.h"
#include "common/ChangePasswordForm.h"
#include "common/QuickJumpForm.h"
#include "common/Ui.h"
#include "people/AccountsForm.h"
#include "people/AuditLogForm.h"
#include "people/ProfileForm.h"
#include "people/StaffForm.h"
#include "people/StudentsForm.h"
#include "records/RecordsForms.h"

#include "common/Version.h"
#include "db/DriverInfo.h"

namespace Forms {

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

// "Coming soon": a teammate's screen that is not on main yet.
ref class PlaceholderForm : Ui::AppForm {
public:
    PlaceholderForm(String ^ title, String ^ owner)
        : Ui::AppForm(nullptr, nullptr, "Coming soon", 460, 250, false) {
        Ui::Column col(this, 30, 26, 400);
        col.Kicker("Coming soon");
        col.SmallTitle(title);
        col.Lead(owner +
                 " is building this screen. It appears here as soon as it is merged into main.");
        int right = BarRight();
        AcceptButton = BarButton("Close", Ui::Kind::Primary, right,
                                 gcnew EventHandler(this, &PlaceholderForm::Done));
    }

private:
    void Done(Object ^, EventArgs ^) { Close(); }
};

// One figure in a profile strip: CGPA, Classes, Balance...
ref class Fig : Control {
public:
    Fig(String ^ kicker, String ^ number, String ^ sub, bool soon, double bar)
        : kicker_(kicker), number_(number), sub_(sub), soon_(soon), bar_(bar) {
        SetStyle(ControlStyles::AllPaintingInWmPaint | ControlStyles::OptimizedDoubleBuffer |
                     ControlStyles::UserPaint,
                 true);
        Size = Drawing::Size(170, 84);
    }

protected:
    virtual void OnPaint(PaintEventArgs ^ e) override {
        Graphics ^ g = e->Graphics;
        g->Clear(Ui::ParentBack(this));
        Pen line(Ui::Line());
        g->DrawLine(% line, 0, 4, 0, Height - 4);
        TextRenderer::DrawText(g, kicker_->ToUpper(), Ui::B(8.25f), Point(18, 4), Ui::Muted());
        if (soon_) {
            int x = 18 + TextRenderer::MeasureText(kicker_->ToUpper(), Ui::B(8.25f)).Width + 2;
            g->SmoothingMode = Drawing2D::SmoothingMode::AntiAlias;
            SolidBrush chip(Ui::Soft());
            g->FillPath(% chip, Ui::Rounded(RectangleF((float)x, 3, 40, 17), 8));
            TextRenderer::DrawText(g, "Soon", Ui::B(7.9f), Rectangle(x, 3, 40, 17), Ui::Muted(),
                                   TextFormatFlags::HorizontalCenter |
                                       TextFormatFlags::VerticalCenter);
        }
        bool none = number_ == nullptr;
        TextRenderer::DrawText(g, none ? "Not yet" : number_, none ? Ui::B(13.5f) : Ui::B(18),
                               Point(16, none ? 28 : 22), none ? Ui::Muted() : Ui::Ink());
        TextRenderer::DrawText(g, none ? "Coming soon" : sub_, Ui::F(9), Point(18, 56),
                               Ui::Muted());
        if (!none && bar_ >= 0) {
            SolidBrush back(Ui::Soft());
            g->FillRectangle(% back, 18, 76, Width - 30, 6);
            SolidBrush fill(Ui::Accent());
            g->FillRectangle(% fill, 18, 76, (int)((Width - 30) * Math::Min(1.0, bar_)), 6);
        }
    }

private:
    String ^ kicker_;
    String ^ number_;
    String ^ sub_;
    bool soon_;
    double bar_;
};

// What each tile opens.
public
enum class Go {
    Students,
    Lecturers,
    AdminStaff,
    Accounts,
    Departments,
    Programmes,
    Courses,
    Semesters,
    Offerings,
    Registrations,
    Catalogue,
    RegisterCourses,
    MyClasses,
    Profile,
    ChangePassword,
    SystemInfo,
    AuditLog,
    Fees,
    Transcripts,
    GraduatingList,
    EnterGrades,
    MyFees,
    MyTranscript,
    Appearance,
    Soon
};

ref class DashboardForm abstract : Ui::AppForm {
public:
    // true when the user pressed Log out (back to Sign in); false when the
    // window was closed (the app ends).
    property bool LogoutRequested {
        bool get() { return logout_; }
    }

protected:
    DashboardForm(uarms::data::AppServices* app, uarms::Session* session, String ^ roleLabel,
                  int height)
        : Ui::AppForm(app, session, "Atlas UARMS: " + roleLabel + " dashboard", 1040, height, true),
          roleLabel_(roleLabel) {
        tileTargets_ = gcnew Collections::Generic::Dictionary<Control ^, Object ^>();
        soonOwners_ = gcnew Collections::Generic::Dictionary<Control ^, String ^>();
        jumpScreens_ = gcnew Collections::Generic::List<JumpItem ^>();
        Shown += gcnew EventHandler(this, &DashboardForm::FirstShow);
    }

    // Ctrl+K anywhere on the dashboard opens Jump to.
    virtual void OnKeyDown(KeyEventArgs ^ e) override {
        if (e->Control && e->KeyCode == Keys::K) {
            e->Handled = true;
            e->SuppressKeyPress = true;
            QuickJump();
            return;
        }
        Ui::AppForm::OnKeyDown(e);
    }

    // ---- what each role fills in ----
    virtual void BuildBody(Panel ^ body, int width) = 0;

    // ---- helpers for the subclasses ----
    // A row of tiles under a section heading. Returns the y under it.
    int Tiles(Panel ^ body, int x, int y, int width, String ^ heading,
              array<String ^> ^ titles, array<String ^> ^ subs,
              array<Go> ^ targets, array<String ^> ^ owners) {
        Label ^ k = SectionLabel(body, heading, x, y);
        y = k->Bottom + 8;
        const int perRow = 3, gap = 12, h = 64;
        int w = (width - gap * (perRow - 1)) / perRow;
        for (int i = 0; i < titles->Length; ++i) {
            bool soon = owners != nullptr && owners[i] != nullptr;
            Ui::Tile ^ t = gcnew Ui::Tile(titles[i], subs[i], soon);
            t->AccessibleName = titles[i];
            t->Location = Point(x + (i % perRow) * (w + gap), y + (i / perRow) * (h + gap));
            t->Size = Drawing::Size(w, h);
            t->Glyph = GlyphFor(titles[i]);
            tileTargets_[t] = targets[i];
            if (soon) {
                soonOwners_[t] = owners[i];
            } else {
                AddJump(titles[i], subs[i], targets[i]);
            }
            t->Click += gcnew EventHandler(this, &DashboardForm::TileClick);
            body->Controls->Add(t);
        }
        int rows = (titles->Length + perRow - 1) / perRow;
        return y + rows * (h + gap) + 6;
    }
    Label ^ SectionLabel(Control ^ parent, String ^ text, int x, int y) {
        Label ^ k = gcnew Label();
        k->Text = text->ToUpper();
        k->Font = Ui::B(8.25f);
        k->ForeColor = Ui::Muted();
        k->AutoSize = true;
        k->Location = Point(x, y);
        parent->Controls->Add(k);
        return k;
    }
    Label ^ PanelTitle(Control ^ parent, String ^ text, int x, int y) {
        Label ^ l = gcnew Label();
        l->Text = text;
        l->Font = Ui::B(12);
        l->AutoSize = true;
        l->Location = Point(x, y);
        parent->Controls->Add(l);
        return l;
    }
    // A screen Ctrl+K can find. Tiles add themselves; a dashboard adds the
    // screens it opens in other ways (Admin staff, Audit log).
    void AddJump(String ^ title, String ^ sub, Go target) {
        if (!Allowed(target)) {
            return;
        }
        for each (JumpItem ^ it in jumpScreens_) {
            if (String::Equals(it->Title, title)) {
                return;
            }
        }
        JumpItem ^ item = JumpItem::MakeScreen(title, sub, WordsFor(target), target);
        item->Glyph = GlyphFor(title);
        jumpScreens_->Add(item);
    }
    // The small grey icon on a tile and in Jump to (Segoe icon font codes).
    // 0 means no icon.
    static int GlyphFor(String ^ title) {
        array<String ^> ^ names = gcnew array<String ^>{
            "Students", "Staff", "Admin staff", "Accounts",
            "Departments", "Programmes", "Courses", "Course catalogue",
            "Semesters", "Course offerings", "Registrations", "Register for courses",
            "Fees and payments", "My fees", "Transcripts", "My transcript",
            "Graduating list", "Enter grades", "My classes", "System info",
            "My profile", "Change password", "Audit log", "Appearance"};
        array<int> ^ codes = gcnew array<int>{
            0xE77B, 0xE716, 0xE716, 0xE8D7,
            0xE825, 0xE81E, 0xE8F1, 0xE8F1,
            0xE787, 0xF0E3, 0xE70F, 0xE70F,
            0xE8C7, 0xE8C7, 0xE8A5, 0xE8A5,
            0xE7BE, 0xEB95, 0xE716, 0xE946,
            0xE779, 0xE72E, 0xE81C, 0xE790};
        for (int i = 0; i < names->Length; ++i) {
            if (String::Equals(names[i], title)) {
                return codes[i];
            }
        }
        return 0;
    }
    void Clickable(Control ^ c, Go target) {
        tileTargets_[c] = target;
        c->Click += gcnew EventHandler(this, &DashboardForm::TileClick);
        c->Cursor = Cursors::Hand;
    }
    // A profile strip: avatar, name, details, chips and three figures.
    Ui::Card ^ Strip(Panel ^ body, int width, String ^ initials, String ^ name,
          String ^ meta, array<String ^> ^ chips, String ^ status,
          array<Fig ^> ^ figs) {
        Ui::Card ^ strip = gcnew Ui::Card();
        strip->Location = Point(30, 8);
        strip->Size = Drawing::Size(width, 96);
        Ui::Avatar ^ av = gcnew Ui::Avatar(initials);
        av->Location = Point(18, 20);
        strip->Controls->Add(av);
        int textWidth = width - 90 - figs->Length * 170 - 10;
        Label ^ n = gcnew Label();
        n->Text = name;
        n->Font = Ui::B(14.25f);
        n->Location = Point(90, 14);
        strip->Controls->Add(n);
        Ui::FitText(n, textWidth);
        Label ^ m = gcnew Label();
        m->Text = meta;
        m->Font = Ui::F(9.4f);
        m->ForeColor = Ui::Muted();
        m->Location = Point(90, 42);
        m->AutoEllipsis = true;
        m->Size = Drawing::Size(textWidth, 18);
        strip->Controls->Add(m);
        int cx = 90;
        for each (String ^ c in chips) {
            Ui::Chip ^ chip = gcnew Ui::Chip(c, Ui::Soft(), Ui::Ink());
            chip->Location = Point(cx, 64);
            strip->Controls->Add(chip);
            cx += chip->Width + 6;
        }
        bool active = String::Equals(status, "Active");
        Ui::Chip ^ st = gcnew Ui::Chip(status, active ? Ui::GreenSoft() : Ui::Soft(),
                                            active ? Ui::GreenText() : Ui::Ink());
        st->Location = Point(cx, 64);
        strip->Controls->Add(st);
        int fx = width - figs->Length * 170 - 4;
        for each (Fig ^ f in figs) {
            f->Location = Point(fx, 6);
            strip->Controls->Add(f);
            fx += 170;
        }
        body->Controls->Add(strip);
        return strip;
    }
    // A side panel with the person's own recent sign-ins.
    Ui::Card ^ SignInsPanel(Panel ^ body, int x, int y) {
        Ui::Card ^ panel = gcnew Ui::Card();
        panel->Location = Point(x, y);
        panel->Width = 300;
        PanelTitle(panel, "Your recent sign-ins", 16, 14);
        Ui::Feed ^ feed = gcnew Ui::Feed();
        feed->Location = Point(18, 48);
        feed->Width = 266;
        for (const uarms::AuditEntry& e : app_->activity().mySignIns(*session_, 3)) {
            Color dot = Ui::HoverLine();
            String ^ text = Ui::S(e.action);
            if (e.action == "LOGIN_OK") {
                dot = Ui::Green();
                text = "Signed in";
            } else if (e.action == "LOGIN_FAIL") {
                dot = Ui::Error();
                text = "Wrong password";
            } else if (e.action == "LOGIN_LOCKED") {
                dot = Ui::Error();
                text = "Tried to sign in while locked";
            } else if (e.action == "LOCKOUT") {
                dot = Ui::Error();
                text = "Locked after 5 wrong passwords";
            } else if (e.action == "PASSWORD_CHANGE") {
                text = "You chose a new password";
            } else if (e.action == "PASSWORD_RESET") {
                dot = Ui::Amber();
                text = "The registry reset your password";
            } else if (e.action == "UNLOCK") {
                dot = Ui::Green();
                text = "The registry unlocked your account";
            }
            feed->Add(dot, text, Ui::When(e.when));
        }
        panel->Controls->Add(feed);
        Label ^ rule = gcnew Label();
        rule->BackColor = Ui::Line2();
        rule->Location = Point(16, feed->Bottom + 10);
        rule->Size = Drawing::Size(268, 1);
        panel->Controls->Add(rule);
        Label ^ notYou = gcnew Label();
        notYou->Text = "Not you?";
        notYou->ForeColor = Ui::Muted();
        notYou->AutoSize = true;
        notYou->Location = Point(16, feed->Bottom + 20);
        panel->Controls->Add(notYou);
        Ui::LinkButton ^ change = gcnew Ui::LinkButton("Change your password");
        change->Font = Fonts9Underline();
        change->Location = Point(16 + notYou->PreferredWidth + 2, feed->Bottom + 20);
        Clickable(change, Go::ChangePassword);
        panel->Controls->Add(change);
        panel->Height = feed->Bottom + 48;
        body->Controls->Add(panel);
        return panel;
    }
    static Drawing::Font ^ Fonts9Underline() {
        return Ui::Fonts::Get(9.4f, FontStyle::Bold | FontStyle::Underline);
    }

    // A small table inside a panel; empty text when there are no rows.
    DataGridView ^ MiniTable(Control ^ parent, int x, int y, int width, array<String ^> ^ columns,
              array<int> ^ weights, int rows, String ^ emptyText) {
        if (rows == 0) {
            Label ^ empty = gcnew Label();
            empty->Text = emptyText;
            empty->ForeColor = Ui::Muted();
            empty->Font = Ui::F(9.4f);
            empty->TextAlign = ContentAlignment::MiddleCenter;
            empty->BorderStyle = BorderStyle::None;
            empty->BackColor = Ui::White();
            empty->Location = Point(x, y);
            empty->Size = Drawing::Size(width, 56);
            parent->Controls->Add(empty);
            return nullptr;
        }
        DataGridView ^ grid = Ui::MakeGrid();
        Ui::Columns(grid, columns, weights);
        grid->RowTemplate->Height = 32;
        grid->ScrollBars = ScrollBars::None;
        grid->BorderStyle = BorderStyle::None;
        Ui::Card ^ frame = gcnew Ui::Card(Ui::White(), Ui::Line2(), 0);
        frame->Padding = Windows::Forms::Padding(1);
        frame->Location = Point(x, y);
        frame->Size = Drawing::Size(width, 36 + rows * 32 + 4);
        grid->Dock = DockStyle::Fill;
        frame->Controls->Add(grid);
        parent->Controls->Add(frame);
        return grid;
    }

    void Rebuild() {
        SuspendLayout();
        if (body_ != nullptr) {
            Controls->Remove(body_);
            delete body_;
        }
        tileTargets_->Clear();
        soonOwners_->Clear();
        jumpScreens_->Clear();
        body_ = gcnew Panel();
        body_->AutoScroll = true;
        body_->Location = Point(0, headerHeight_);
        body_->Size = Drawing::Size(ClientSize.Width, ClientSize.Height - headerHeight_);
        body_->Anchor =
            AnchorStyles::Top | AnchorStyles::Bottom | AnchorStyles::Left | AnchorStyles::Right;
        UI_TRY {
            BuildBody(body_, ClientSize.Width - 60 - SystemInformation::VerticalScrollBarWidth);
        }
        UI_CATCH(this)
        AddJump("Appearance", "Light, dark and main colour", Go::Appearance);
        Label ^ bottom = gcnew Label(); // keeps a margin under the last control when scrolling
        bottom->Location = Point(0, BodyBottom(body_) + 24);
        bottom->Size = Drawing::Size(1, 1);
        body_->Controls->Add(bottom);
        Controls->Add(body_);
        Ui::ThemeInputs(this);
        ResumeLayout();
    }
    static int BodyBottom(Panel ^ body) {
        int bottom = 0;
        for each (Control ^ c in body->Controls) {
            bottom = Math::Max(bottom, c->Bottom);
        }
        return bottom;
    }

    String ^ roleLabel_;

private:
    void FirstShow(Object ^, EventArgs ^) {
        BuildHeader();
        Rebuild();
    }
    void BuildHeader() {
        String ^ first = Ui::S(session_->displayName);
        int space = first->IndexOf(' ');
        if (space > 0) {
            first = first->Substring(0, space);
        }
        Ui::Column col(this, 30, 24, 700);
        col.Kicker(roleLabel_ + " dashboard");
        col.Title(Ui::Greeting() + ", " + first);
        col.Lead("Signed in as " + Ui::S(session_->displayName) + " (" + roleLabel_ + ").");
        headerHeight_ = col.Y + 2;

        Ui::RoundButton ^ logout = gcnew Ui::RoundButton("Log out", Ui::Kind::Secondary);
        logout->Location = Point(ClientSize.Width - 30 - logout->Width, 28);
        logout->Anchor = AnchorStyles::Top | AnchorStyles::Right;
        logout->Click += gcnew EventHandler(this, &DashboardForm::LogOut);
        Controls->Add(logout);
        String ^ username = "";
        UI_TRY {
            if (session_->role == uarms::Role::Student) {
                username =
                    Ui::S(app_->people().getStudent(*session_, session_->personId).username());
            } else if (session_->role == uarms::Role::Faculty) {
                username =
                    Ui::S(app_->people().getFaculty(*session_, session_->personId).username());
            } else {
                username =
                    Ui::S(app_->people().getAdminStaff(*session_, session_->personId).username());
            }
        }
        UI_CATCH(this)
        Ui::Chip ^ chip = gcnew Ui::Chip(username, Ui::Surface(), Ui::Ink());
        chip->Height = 30;
        chip->Location = Point(logout->Left - 8 - chip->Width, 31);
        chip->Anchor = AnchorStyles::Top | AnchorStyles::Right;
        Controls->Add(chip);

        if (tips_ == nullptr) {
            tips_ = gcnew ToolTip();
        }
        // Appearance: light or dark, and the main colour.
        Ui::LookButton ^ look = gcnew Ui::LookButton();
        look->Location = Point(chip->Left - 8 - look->Width, 28);
        look->Anchor = AnchorStyles::Top | AnchorStyles::Right;
        look->Click += gcnew EventHandler(this, &DashboardForm::LookClick);
        Controls->Add(look);
        look->BringToFront();
        tips_->SetToolTip(look, "Appearance: light, dark and main colour");

        // Shows the shortcut on screen, so people can learn it (Nielsen 6:
        // recognition rather than recall).
        Ui::RoundButton ^ jump = gcnew Ui::RoundButton("Jump to    Ctrl+K", Ui::Kind::Secondary);
        jump->Location = Point(look->Left - 8 - jump->Width, 28);
        jump->Anchor = AnchorStyles::Top | AnchorStyles::Right;
        jump->Click += gcnew EventHandler(this, &DashboardForm::JumpClick);
        Controls->Add(jump);
        jump->BringToFront();
        String ^ tip = "Find a screen. Shortcut: Ctrl+K";
        if (uarms::AccessControl::can(session_->role, uarms::Permission::ManagePeople)) {
            tip = "Find a screen or a person. Shortcut: Ctrl+K";
        }
        tips_->SetToolTip(jump, tip);
    }
    void JumpClick(Object ^, EventArgs ^) { QuickJump(); }
    // Opens after the click has finished, because a change of look
    // replaces this button with a new one.
    void LookClick(Object ^, EventArgs ^) {
        BeginInvoke(gcnew MethodInvoker(this, &DashboardForm::OpenAppearance));
    }

    // Opens Appearance. The dashboard redraws after every change, so the
    // person sees the new look straight away, behind the window.
    void OpenAppearance() {
        bool wasDark = Ui::IsDark();
        Ui::UseLook(Ui::Look::Mode, Ui::Look::Main); // Match Windows: ask Windows again
        if (Ui::IsDark() != wasDark) {
            Restyle();
        }
        AppearanceForm ^ form = gcnew AppearanceForm(
            app_, session_, gcnew EventHandler(this, &DashboardForm::LookChanged));
        form->ShowDialog(this);
    }
    void LookChanged(Object ^, EventArgs ^) { Restyle(); }
    // Builds the header and the body again in the current colours.
    void Restyle() {
        SuspendLayout();
        BackColor = Ui::Bg();
        ForeColor = Ui::Ink();
        array<Control ^> ^ old = gcnew array<Control ^>(Controls->Count);
        Controls->CopyTo(old, 0);
        for each (Control ^ c in old) {
            if (c != body_) {
                Controls->Remove(c);
                delete c;
            }
        }
        ResumeLayout();
        BuildHeader();
        Rebuild();
        Ui::TitleBar(this);
        Ui::RepaintTitleBar(this);
    }

    // Opens Jump to, then what was picked: a screen, or a person's list
    // searched for their number with them selected.
    void QuickJump() {
        QuickJumpForm ^ jump = gcnew QuickJumpForm(app_, session_, jumpScreens_);
        if (jump->ShowDialog(this) != Windows::Forms::DialogResult::OK || jump->Chosen == nullptr) {
            return;
        }
        JumpItem ^ it = jump->Chosen;
        if (it->Kind == JumpKind::Screen) {
            Open(safe_cast<Go>(it->Target), 0, nullptr);
        } else if (String::Equals(it->Role, "Student")) {
            Open(Go::Students, 0, it->Number);
        } else if (String::Equals(it->Role, "Lecturer")) {
            Open(Go::Lecturers, 0, it->Number);
        } else {
            Open(Go::AdminStaff, 0, it->Number);
        }
    }

    // The same rules the services use (AccessControl), so Ctrl+K never
    // offers a screen that would only say "not allowed".
    bool Allowed(Go target) {
        uarms::Role role = session_->role;
        switch (target) {
        case Go::Students:
        case Go::Lecturers:
        case Go::AdminStaff:
            return uarms::AccessControl::can(role, uarms::Permission::ManagePeople);
        case Go::Accounts:
            return uarms::AccessControl::can(role, uarms::Permission::ManageAccounts);
        case Go::AuditLog:
            return uarms::AccessControl::can(role, uarms::Permission::ViewAuditLog);
        case Go::Departments:
        case Go::Programmes:
        case Go::Courses:
        case Go::Semesters:
        case Go::Offerings:
            return uarms::AccessControl::can(role, uarms::Permission::ManageAcademics);
        case Go::Registrations:
            return uarms::AccessControl::can(role, uarms::Permission::ManageRegistrations);
        case Go::Catalogue:
            return uarms::AccessControl::can(role, uarms::Permission::ViewCatalogue);
        case Go::RegisterCourses:
            return uarms::AccessControl::can(role, uarms::Permission::RegisterSelf);
        case Go::MyClasses:
            return uarms::AccessControl::can(role, uarms::Permission::ViewClassList);
        case Go::Profile:
            return uarms::AccessControl::can(role, uarms::Permission::ViewOwnProfile);
        case Go::ChangePassword:
            return uarms::AccessControl::can(role, uarms::Permission::ChangeOwnPassword);
        case Go::Fees:
            return uarms::AccessControl::can(role, uarms::Permission::ManageFees);
        case Go::Transcripts:
            return uarms::AccessControl::can(role, uarms::Permission::ViewAnyTranscript);
        case Go::GraduatingList:
            return uarms::AccessControl::can(role, uarms::Permission::ViewGraduatingList);
        case Go::EnterGrades:
            return uarms::AccessControl::can(role, uarms::Permission::EnterGrades);
        case Go::MyFees:
            return uarms::AccessControl::can(role, uarms::Permission::ViewOwnFees);
        case Go::MyTranscript:
            return uarms::AccessControl::can(role, uarms::Permission::ViewOwnTranscript);
        case Go::SystemInfo:
            return true; // only the admin dashboard has this tile
        case Go::Appearance:
            return true; // everyone
        default:
            return false;
        }
    }
    // Other words people might type for a screen.
    static String ^ WordsFor(Go target) {
        switch (target) {
        case Go::Students:
            return "people index";
        case Go::Lecturers:
            return "people lecturers faculty teachers";
        case Go::AdminStaff:
            return "people staff registry";
        case Go::Accounts:
            return "login logins password unlock locked reset";
        case Go::Departments:
            return "schools";
        case Go::Programmes:
            return "degrees majors";
        case Go::Courses:
            return "catalogue modules";
        case Go::Semesters:
            return "terms current";
        case Go::Offerings:
            return "classes lecturer capacity";
        case Go::Registrations:
            return "enrol enroll register drop";
        case Go::Catalogue:
            return "courses credits";
        case Go::RegisterCourses:
            return "enrol enroll add drop";
        case Go::MyClasses:
            return "class list students";
        case Go::Profile:
            return "phone email details me";
        case Go::ChangePassword:
            return "password security";
        case Go::AuditLog:
            return "activity history sign-ins security";
        case Go::SystemInfo:
            return "version mysql driver about";
        case Go::Fees:
            return "money payment pay charge tuition balance owe";
        case Go::Transcripts:
        case Go::MyTranscript:
            return "results grades cgpa gpa";
        case Go::GraduatingList:
            return "graduation graduate honours class";
        case Go::EnterGrades:
            return "marks scores results";
        case Go::MyFees:
            return "money balance pay tuition owe";
        case Go::Appearance:
            return "dark light theme colour color mode";
        default:
            return "";
        }
    }
    void LogOut(Object ^, EventArgs ^) {
        logout_ = true;
        Close();
    }
    void TileClick(Object ^ sender, EventArgs ^) {
        Control ^ c = safe_cast<Control ^>(sender);
        Object ^ target;
        if (!tileTargets_->TryGetValue(c, target)) {
            return;
        }
        String ^ owner;
        if (soonOwners_->TryGetValue(c, owner)) {
            Ui::Tile ^ tile = dynamic_cast<Ui::Tile ^>(c);
            (gcnew PlaceholderForm(tile != nullptr ? tile->AccessibleName : "", owner))
                ->ShowDialog(this);
            return;
        }
        Open(safe_cast<Go>(target), 0);
    }

protected:
    // Opens a screen. personId: a person to select in Accounts.
    void Open(Go target, int personId) { Open(target, personId, nullptr); }
    // find: open a list already searched for this (from Ctrl+K).
    void Open(Go target, int personId, String ^ find) {
        UI_TRY {
            Form ^ f = nullptr;
            switch (target) {
            case Go::Students:
                f = gcnew StudentsForm(app_, session_);
                break;
            case Go::Lecturers:
                f = gcnew StaffForm(app_, session_, true);
                break;
            case Go::AdminStaff:
                f = gcnew StaffForm(app_, session_, false);
                break;
            case Go::Accounts:
                f = gcnew AccountsForm(app_, session_, personId);
                break;
            case Go::Departments:
                f = gcnew DepartmentsForm(app_, session_);
                break;
            case Go::Programmes:
                f = gcnew ProgrammesForm(app_, session_);
                break;
            case Go::Courses:
                f = gcnew CoursesForm(app_, session_);
                break;
            case Go::Semesters:
                f = gcnew SemestersForm(app_, session_);
                break;
            case Go::Offerings:
                f = gcnew OfferingsForm(app_, session_);
                break;
            case Go::Registrations:
                f = gcnew RegistrationsForm(app_, session_);
                break;
            case Go::Catalogue:
                f = gcnew CatalogueForm(app_, session_, false);
                break;
            case Go::RegisterCourses:
                f = gcnew CatalogueForm(app_, session_, true);
                break;
            case Go::MyClasses:
                f = gcnew MyClassesForm(app_, session_);
                break;
            case Go::Profile:
                f = gcnew ProfileForm(app_, session_);
                break;
            case Go::ChangePassword:
                f = gcnew ChangePasswordForm(app_, session_, false);
                break;
            case Go::AuditLog:
                f = gcnew AuditLogForm(app_, session_);
                break;
            case Go::Fees:
                f = gcnew FeesForm(app_, session_);
                break;
            case Go::Transcripts:
                f = gcnew TranscriptsForm(app_, session_);
                break;
            case Go::GraduatingList:
                f = gcnew GraduatingListForm(app_, session_);
                break;
            case Go::EnterGrades:
                f = gcnew EnterGradesForm(app_, session_);
                break;
            case Go::MyFees:
                f = gcnew StatementForm(app_, session_, session_->personId);
                break;
            case Go::MyTranscript:
                f = gcnew TranscriptForm(app_, session_, session_->personId);
                break;
            case Go::SystemInfo:
                Ui::Info(this, "Atlas UARMS " + Ui::S(uarms::version()) +
                                   "\nMySQL driver: " + Ui::S(uarms::data::driverInfo()) +
                                   "\nMySQL server: " + Ui::S(app_->database().serverVersion()));
                return;
            case Go::Appearance: // after this click or key press has finished
                BeginInvoke(gcnew MethodInvoker(this, &DashboardForm::OpenAppearance));
                return;
            default:
                return;
            }
            CrudFormBase ^ list = dynamic_cast<CrudFormBase ^>(f);
            if (find != nullptr && list != nullptr) {
                list->StartWith(find);
            }
            f->StartPosition = FormStartPosition::CenterParent;
            f->ShowDialog(this);
        }
        UI_CATCH(this)
        Rebuild();
    }

private:
    bool logout_ = false;
    int headerHeight_ = 110;
    Panel ^ body_;
    Collections::Generic::Dictionary<Control ^, Object ^> ^ tileTargets_;
    Collections::Generic::Dictionary<Control ^, String ^> ^ soonOwners_;
    Collections::Generic::List<JumpItem ^> ^ jumpScreens_;
    ToolTip ^ tips_;
};

// ---------------------------------------------------------------- Admin

ref class AdminDashboard : DashboardForm {
public:
    AdminDashboard(uarms::data::AppServices* app, uarms::Session* session)
        : DashboardForm(app, session, "Admin", 726) {}

protected:
    virtual void BuildBody(Panel ^ body, int width) override {
        uarms::PeopleService& people = app_->people();
        std::vector<uarms::Student> students = people.searchStudents(*session_, "", 100000, 0);
        std::vector<uarms::Faculty> lecturers = people.searchFaculty(*session_, "", 100000, 0);
        std::vector<uarms::AdminStaff> admins = people.searchAdminStaff(*session_, "", 100000, 0);

        // Logins and what needs attention.
        Tally ^ t = gcnew Tally();
        int activeStudents = 0, studentsWithLogin = 0;
        for (const uarms::Student& s : students) {
            if (s.isActive() && s.status() == uarms::StudentStatus::Active) {
                ++activeStudents;
            }
            if (Look(s, 0, t) && s.status() == uarms::StudentStatus::Active) {
                ++studentsWithLogin;
            }
        }
        for (const uarms::Faculty& f : lecturers) {
            Look(f, 1, t);
        }
        for (const uarms::AdminStaff& a : admins) {
            Look(a, 2, t);
        }
        Collections::Generic::List<AttentionItem ^> ^ attention = t->Urgent;
        attention->AddRange(t->Later);
        int everyone = t->Everyone, withLogin = t->WithLogin;
        int noLogin = t->NoLogin[0] + t->NoLogin[1] + t->NoLogin[2];
        if (noLogin > 0) {
            Collections::Generic::List<String ^> ^ parts =
                gcnew Collections::Generic::List<String ^>();
            if (t->NoLogin[0] > 0)
                parts->Add(Plural(t->NoLogin[0], "student"));
            if (t->NoLogin[1] > 0)
                parts->Add(Plural(t->NoLogin[1], "lecturer"));
            if (t->NoLogin[2] > 0)
                parts->Add(Plural(t->NoLogin[2], "admin"));
            attention->Add(gcnew AttentionItem(Ui::HoverLine(),
                                               String::Format("{0} people have no login", noLogin),
                                               String::Join(", ", parts->ToArray()), 0));
        }

        // Summary numbers.
        int statW = (width - 36) / 4;
        String ^ deptList = Distinct(lecturers, true);
        String ^ unitList = Distinct(admins);
        array<Ui::Tile ^> ^ stats = gcnew array<Ui::Tile ^>{
            Ui::Tile::Stat("Active students", activeStudents.ToString(),
                           String::Format("{0} of them have a login", studentsWithLogin)),
            Ui::Tile::Stat("Lecturers", ((int)lecturers.size()).ToString(), "In " + deptList),
            Ui::Tile::Stat("Admin staff", ((int)admins.size()).ToString(), "In " + unitList),
            Ui::Tile::Stat("Logins", String::Format("{0} of {1}", withLogin, everyone),
                           String::Format("{0} people have no login yet", noLogin))};
        array<Go> ^ statGo =
            gcnew array<Go>{Go::Students, Go::Lecturers, Go::AdminStaff, Go::Accounts};
        for (int i = 0; i < 4; ++i) {
            stats[i]->Location = Point(30 + i * (statW + 12), 8);
            stats[i]->Size = Drawing::Size(statW, 92);
            Clickable(stats[i], statGo[i]);
            body->Controls->Add(stats[i]);
        }

        // Main column: tiles.
        int sideW = 300, mainW = width - sideW - 16, top = 116;
        int y = Tiles(body, 30, top, mainW, "People",
                      gcnew array<String ^>{"Students", "Staff", "Accounts"},
                      gcnew array<String ^>{"Find, add and edit students",
                                                 "Lecturers and admin staff",
                                                 "Logins, unlock, reset passwords"},
                      gcnew array<Go>{Go::Students, Go::Lecturers, Go::Accounts}, nullptr);
        y = Tiles(body, 30, y + 10, mainW, "Academics",
                  gcnew array<String ^>{"Departments", "Programmes", "Courses", "Semesters",
                                             "Course offerings", "Registrations"},
                  gcnew array<String ^>{"Add and edit departments", "Programmes and credits",
                                             "The course catalogue", "Semesters, the current one",
                                             "Courses each semester", "Register or drop a student"},
                  gcnew array<Go>{Go::Departments, Go::Programmes, Go::Courses, Go::Semesters,
                                  Go::Offerings, Go::Registrations},
                  nullptr);
        y = Tiles(body, 30, y + 10, mainW, "Records",
                  gcnew array<String ^>{"Fees and payments", "Transcripts", "Graduating list"},
                  gcnew array<String ^>{"Charges, payments, balances",
                                             "Any student's transcript",
                                             "Who can graduate, with class"},
                  gcnew array<Go>{Go::Fees, Go::Transcripts, Go::GraduatingList}, nullptr);
        Tiles(body, 30, y + 10, mainW, "System and my account",
              gcnew array<String ^>{"System info", "My profile", "Change password"},
              gcnew array<String ^>{"Version, driver, MySQL", "Your details and phone",
                                         "Pick a new password"},
              gcnew array<Go>{Go::SystemInfo, Go::Profile, Go::ChangePassword}, nullptr);
        AddJump("Admin staff", "Registry and other staff", Go::AdminStaff);
        AddJump("Audit log", "Every sign-in and change", Go::AuditLog);

        // Side column: needs attention and latest activity.
        int sx = 30 + mainW + 16;
        Ui::Card ^ needs = gcnew Ui::Card();
        needs->Location = Point(sx, top);
        needs->Width = sideW;
        Label ^ title = PanelTitle(needs, "Needs attention", 16, 14);
        if (attention->Count > 0) {
            Ui::Chip ^ badge =
                gcnew Ui::Chip(attention->Count.ToString(), Ui::Accent(), Ui::AccentText());
            badge->Location = Point(title->Right + 6, 17);
            needs->Controls->Add(badge);
        }
        int ay = 46;
        if (attention->Count == 0) {
            attention->Add(
                gcnew AttentionItem(Ui::Green(), "All clear", "Nothing needs you right now.", -1));
        }
        int shown = 0;
        for each (AttentionItem ^ item in attention) {
            if (shown++ == 5) {
                break;
            }
            ay = AttentionRow(needs, item, ay);
        }
        needs->Height = ay + 8;
        body->Controls->Add(needs);

        Ui::Card ^ latest = gcnew Ui::Card();
        latest->Location = Point(sx, needs->Bottom + 12);
        latest->Width = sideW;
        PanelTitle(latest, "Latest activity", 16, 14);
        // "See all" opens the full Audit log screen.
        Ui::LinkButton ^ seeAll = gcnew Ui::LinkButton("See all");
        seeAll->Font = Fonts9Underline();
        seeAll->Location = Point(sideW - 16 - seeAll->PreferredWidth, 18);
        Clickable(seeAll, Go::AuditLog);
        latest->Controls->Add(seeAll);
        Label ^ hint = gcnew Label();
        hint->Text = "From the audit log";
        hint->ForeColor = Ui::Muted();
        hint->Font = Ui::F(9);
        hint->AutoSize = true;
        hint->Location = Point(16, 38);
        latest->Controls->Add(hint);
        Ui::Feed ^ feed = gcnew Ui::Feed();
        feed->Location = Point(18, 64);
        feed->Width = 266;
        for (const uarms::AuditEntry& e : app_->activity().latest(*session_, 4)) {
            Color dot;
            String ^ text = Describe(e, dot);
            feed->Add(dot, text, Ui::When(e.when));
        }
        latest->Controls->Add(feed);
        latest->Height = feed->Bottom + 14;
        body->Controls->Add(latest);
    }

private:
    ref class AttentionItem {
    public:
        AttentionItem(Color dot, String ^ title, String ^ text, int personId)
            : Dot(dot), Title(title), Text(text), PersonId(personId) {}
        Color Dot;
        String ^ Title;
        String ^ Text;
        int PersonId;
    };

    // Counts while looking at everyone's login.
    ref class Tally {
    public:
        Tally() {
            NoLogin = gcnew array<int>(3);
            Urgent = gcnew Collections::Generic::List<AttentionItem ^>();
            Later = gcnew Collections::Generic::List<AttentionItem ^>();
        }
        int Everyone;
        int WithLogin;
        array<int> ^ NoLogin; // students, lecturers, admins
        Collections::Generic::List<AttentionItem ^> ^ Urgent;
        Collections::Generic::List<AttentionItem ^> ^ Later;
    };

    // Looks at one active person's login. kind: 0 student, 1 lecturer,
    // 2 admin. Returns true if they have a login.
    bool Look(const uarms::Person& p, int kind, Tally ^ t) {
        if (!p.isActive()) {
            return false;
        }
        ++t->Everyone;
        uarms::LoginInfo info = app_->people().loginInfo(*session_, p.personId());
        if (!info.hasLogin) {
            ++t->NoLogin[kind];
            return false;
        }
        ++t->WithLogin;
        if (info.locked) {
            t->Urgent->Add(gcnew AttentionItem(Ui::Error(), Ui::S(p.displayName()),
                                               "Locked after 5 wrong passwords", p.personId()));
        } else if (info.mustChangePassword) {
            t->Later->Add(gcnew AttentionItem(Ui::Amber(), Ui::S(p.displayName()),
                                              "No new password yet", p.personId()));
        }
        return true;
    }

    int AttentionRow(Control ^ panel, AttentionItem ^ item, int y) {
        DotLabel ^ dot = gcnew DotLabel(item->Dot);
        dot->Location = Point(16, y + 14);
        panel->Controls->Add(dot);
        Label ^ b = gcnew Label();
        b->Text = item->Title;
        b->Font = Ui::B(9.75f);
        b->Location = Point(34, y + 6);
        panel->Controls->Add(b);
        Ui::FitText(b, 168);
        Label ^ s = gcnew Label();
        s->Text = item->Text;
        s->Font = Ui::F(9);
        s->ForeColor = Ui::Muted();
        s->AutoEllipsis = true;
        s->Location = Point(34, y + 26);
        s->Size = Drawing::Size(170, 18);
        panel->Controls->Add(s);
        if (item->PersonId >= 0) {
            Ui::RoundButton ^ open = gcnew Ui::RoundButton("Open", Ui::Kind::Small);
            open->Location = Point(panel->Width - 16 - open->Width, y + 10);
            open->Tag = item->PersonId;
            open->Click += gcnew EventHandler(this, &AdminDashboard::OpenPerson);
            panel->Controls->Add(open);
        }
        Label ^ rule = gcnew Label();
        rule->BackColor = Ui::Line2();
        rule->Location = Point(16, y + 50);
        rule->Size = Drawing::Size(panel->Width - 32, 1);
        panel->Controls->Add(rule);
        return y + 52;
    }
    void OpenPerson(Object ^ sender, EventArgs ^) {
        Open(Go::Accounts, safe_cast<int>(safe_cast<Control ^>(sender)->Tag));
    }

    ref class DotLabel : Control {
    public:
        DotLabel(Color colour) : colour_(colour) {
            SetStyle(ControlStyles::AllPaintingInWmPaint | ControlStyles::UserPaint, true);
            Size = Drawing::Size(10, 10);
        }

    protected:
        virtual void OnPaint(PaintEventArgs ^ e) override {
            e->Graphics->Clear(Ui::ParentBack(this));
            Ui::Dot(e->Graphics, colour_, 0, 0, 9);
        }

    private:
        Color colour_;
    };

    static String ^ Plural(int n, String ^ word) {
        return n.ToString() + " " + (n == 1 ? word : word + "s");
    }
    // "CSIS" or "CSIS, MATH": the departments of the lecturers.
    String ^ Distinct(const std::vector<uarms::Faculty>& lecturers, bool) {
        Collections::Generic::Dictionary<int, String ^> ^ codes =
            DepartmentCodes(app_, session_);
        Collections::Generic::List<String ^> ^ seen =
            gcnew Collections::Generic::List<String ^>();
        for (const uarms::Faculty& f : lecturers) {
            String ^ code;
            if (codes->TryGetValue(f.departmentId(), code) && !seen->Contains(code)) {
                seen->Add(code);
            }
        }
        return seen->Count == 0 ? gcnew String("no department yet")
                                : String::Join(", ", seen->ToArray());
    }
    static String ^ Distinct(const std::vector<uarms::AdminStaff>& admins) {
        Collections::Generic::List<String ^> ^ seen =
            gcnew Collections::Generic::List<String ^>();
        for (const uarms::AdminStaff& a : admins) {
            String ^ unit = Ui::S(a.unit());
            if (unit->Length > 0 && !seen->Contains(unit)) {
                seen->Add(unit);
            }
        }
        return seen->Count == 0 ? gcnew String("no unit yet") : String::Join(", ", seen->ToArray());
    }
    // One audit_log row as a sentence: "You signed in", "Ama Mensah:
    // wrong password", "You added course CS313".
    String ^ Describe(const uarms::AuditEntry& e, Color % dot) {
        bool me = e.actorAccountId != 0 && e.actorAccountId == session_->accountId;
        String ^ who =
            me ? gcnew String("You")
               : (e.actorName.empty() ? gcnew String("Someone") : Ui::S(e.actorName));
        String ^ entity = Ui::S(e.entityType)->Replace(L'_', L' ');
        String ^ details = Ui::S(e.details);
        dot = Ui::HoverLine();
        const std::string& a = e.action;
        if (a == "LOGIN_OK") {
            dot = Ui::Green();
            return who + " signed in";
        }
        if (a == "LOGIN_FAIL") {
            dot = Ui::Error();
            return e.actorAccountId == 0 ? gcnew String("Failed sign-in with an unknown username")
                                         : who + ": wrong password";
        }
        if (a == "LOCKOUT") {
            dot = Ui::Error();
            return who + " locked out after 5 wrong passwords";
        }
        if (a == "LOGIN_LOCKED") {
            dot = Ui::Error();
            return who + " tried to sign in while locked";
        }
        if (a == "LOGOUT")
            return who + " signed out";
        if (a == "PASSWORD_CHANGE")
            return who + " chose a new password";
        if (a == "PASSWORD_RESET") {
            dot = Ui::Amber();
            return who + " reset the password for " + details;
        }
        if (a == "UNLOCK") {
            dot = Ui::Green();
            return who + " unlocked " + details;
        }
        if (a == "CREATE")
            return who + " added " + entity + " " + details;
        if (a == "UPDATE")
            return who + " updated " + entity + " " + details;
        if (a == "DEACTIVATE")
            return who + " switched off a " + entity;
        if (a == "REGISTER")
            return who + " registered " + details;
        if (a == "DROP")
            return who + " dropped " + details;
        return who + ": " + Ui::S(a)->ToLower()->Replace(L'_', L' ') + " " + entity + " " + details;
    }
};

// ---------------------------------------------------------------- Faculty

ref class FacultyDashboard : DashboardForm {
public:
    FacultyDashboard(uarms::data::AppServices* app, uarms::Session* session)
        : DashboardForm(app, session, "Faculty", 640) {}

protected:
    virtual void BuildBody(Panel ^ body, int width) override {
        uarms::Faculty me = app_->people().getFaculty(*session_, session_->personId);
        std::vector<uarms::OfferingInfo> classes = app_->academics().myTeaching(*session_);
        int students = 0;
        for (const uarms::OfferingInfo& o : classes) {
            students += o.enrolled;
        }
        // How many scores each class still needs (from Favour's grade sheet).
        std::vector<int> graded, total;
        int toGrade = 0;
        for (const uarms::OfferingInfo& o : classes) {
            int g = 0, n = 0;
            try {
                uarms::GradeSheet sheet = app_->grading().gradeSheet(*session_, o.course.code());
                for (const uarms::GradeSheetRow& r : sheet.rows) {
                    ++n;
                    if (r.grade.has_value()) {
                        ++g;
                    }
                }
            } catch (const std::exception&) {
                n = -1; // could not read it; the table says so
            }
            graded.push_back(g);
            total.push_back(n);
            if (n > g) {
                toGrade += n - g;
            }
        }
        String ^ toGradeSub = "scores to enter";
        if (toGrade == 0) {
            toGradeSub = "all scores entered";
        }
        Fig ^ toGradeFig = gcnew Fig("To grade", toGrade.ToString(), toGradeSub, false, -1);
        String ^ dept = CodeOf(DepartmentCodes(app_, session_), me.departmentId());
        String ^ name =
            Ui::S(me.title().empty() ? me.fullName() : me.title() + " " + me.fullName());
        String ^ meta =
            Ui::S(me.academicRank()) + ", " + dept + ". " + Ui::S(me.schoolEmail());
        Strip(
            body, width, Ui::Initials(me.firstName(), me.lastName()), name, meta,
            gcnew array<String ^>{Ui::S(me.staffNumber())},
            me.isActive() ? "Active" : "Deactivated",
            gcnew array<Fig ^>{
                gcnew Fig("Classes", ((int)classes.size()).ToString(), "this semester", false, -1),
                gcnew Fig("Students", students.ToString(), "in your classes", false, -1),
                toGradeFig});
        Clickable(toGradeFig, Go::EnterGrades);

        int sideW = 300, mainW = width - sideW - 16, top = 120;
        Ui::Card ^ panel = gcnew Ui::Card();
        panel->Location = Point(30, top);
        panel->Width = mainW;
        PanelTitle(panel, "My classes this semester", 16, 14);
        DataGridView ^ grid =
            MiniTable(panel, 16, 46, mainW - 32,
                      gcnew array<String ^>{"Course", "Title", "Students", "Grades"},
                      gcnew array<int>{14, 50, 16, 20}, (int)classes.size(),
                      "Your classes will show here once courses are assigned to you.");
        if (grid != nullptr) {
            for (size_t i = 0; i < classes.size(); ++i) {
                const uarms::OfferingInfo& o = classes[i];
                String ^ state = String::Format("{0} of {1} entered", graded[i], total[i]);
                if (total[i] < 0) {
                    state = "-";
                } else if (total[i] == 0) {
                    state = "No students";
                } else if (graded[i] == total[i]) {
                    state = "All entered";
                }
                int r = grid->Rows->Add(Ui::S(o.course.code()), Ui::S(o.course.title()),
                                        String::Format("{0}", o.enrolled), state);
                if (total[i] != 0 && graded[i] != total[i]) {
                    grid->Rows[r]->Cells[3]->Style->ForeColor = Ui::Muted();
                }
            }
            grid->CellDoubleClick +=
                gcnew DataGridViewCellEventHandler(this, &FacultyDashboard::OpenClasses);
            grid->ClearSelection();
        }
        panel->Height = (grid != nullptr ? grid->Parent->Bottom : 46 + 56) + 16;
        body->Controls->Add(panel);

        Tiles(body, 30, panel->Bottom + 16, mainW, "Go to",
              gcnew array<String ^>{"My classes", "Enter grades", "Course catalogue",
                                         "My profile", "Change password"},
              gcnew array<String ^>{"Class lists for your courses", "Grades for your courses",
                                         "All courses and credits", "Your details and phone",
                                         "Pick a new password"},
              gcnew array<Go>{Go::MyClasses, Go::EnterGrades, Go::Catalogue, Go::Profile,
                              Go::ChangePassword},
              nullptr);
        SignInsPanel(body, 30 + mainW + 16, top);
    }

private:
    void OpenClasses(Object ^, DataGridViewCellEventArgs ^) { Open(Go::MyClasses, 0); }
};

// ---------------------------------------------------------------- Student

ref class StudentDashboard : DashboardForm {
public:
    StudentDashboard(uarms::data::AppServices* app, uarms::Session* session)
        : DashboardForm(app, session, "Student", 660) {}

protected:
    virtual void BuildBody(Panel ^ body, int width) override {
        uarms::Student me = app_->people().getStudent(*session_, session_->personId);
        std::vector<uarms::RegisteredCourse> courses =
            app_->registration().coursesOf(*session_, session_->personId, true);
        String ^ programme = "No programme yet";
        double required = uarms::Programme::kDefaultCreditsRequired;
        for (const uarms::Programme& p : app_->academics().listProgrammes(*session_)) {
            if (p.programmeId() == me.programmeId()) {
                programme = Ui::S(p.name());
                required = p.creditsRequired();
            }
        }
        String ^ meta = String::Format("{0}, admitted {1}. {2}", programme, me.admissionYear(),
                                            Ui::S(me.schoolEmail()));
        String ^ status = Ui::S(uarms::toString(me.status()));
        status = status->Substring(0, 1) + status->Substring(1)->ToLower();
        Strip(body, width,
              Ui::Initials(me.preferredName().empty() ? me.firstName() : me.preferredName(),
                           me.lastName()),
              Ui::S(me.displayName()), meta, gcnew array<String ^>{Ui::S(me.indexNumber())},
              status,
              MyFigures(required));

        int sideW = 300, mainW = width - sideW - 16, top = 120;
        Ui::Card ^ panel = gcnew Ui::Card();
        panel->Location = Point(30, top);
        panel->Width = mainW;
        PanelTitle(panel, "My courses this semester", 16, 14);
        DataGridView ^ grid =
            MiniTable(panel, 16, 46, mainW - 32,
                      gcnew array<String ^>{"Course", "Title", "Lecturer", "Units"},
                      gcnew array<int>{14, 46, 28, 12}, (int)courses.size(),
                      "Your courses will show here after you register.");
        if (grid != nullptr) {
            for (const uarms::RegisteredCourse& c : courses) {
                grid->Rows->Add(Ui::S(c.course.code()), Ui::S(c.course.title()),
                                Ui::OrDash(c.lecturerName), Ui::Credits(c.course.credits()));
            }
            grid->CellDoubleClick +=
                gcnew DataGridViewCellEventHandler(this, &StudentDashboard::OpenRegister);
            grid->ClearSelection();
        }
        panel->Height = (grid != nullptr ? grid->Parent->Bottom : 46 + 56) + 16;
        body->Controls->Add(panel);

        Tiles(body, 30, panel->Bottom + 16, mainW, "Go to",
              gcnew array<String ^>{"Course catalogue", "Register for courses", "My fees",
                                         "My transcript", "My profile", "Change password"},
              gcnew array<String ^>{"Courses this semester", "Register or drop a course",
                                         "Charges, payments, balance", "Grades and CGPA",
                                         "Your details and contact info", "Pick a new password"},
              gcnew array<Go>{Go::Catalogue, Go::RegisterCourses, Go::MyFees, Go::MyTranscript,
                              Go::Profile, Go::ChangePassword},
              nullptr);
        SignInsPanel(body, 30 + mainW + 16, top);
    }

private:
    void OpenRegister(Object ^, DataGridViewCellEventArgs ^) {
        Open(Go::RegisterCourses, 0);
    }
    // CGPA, credits and balance from Favour's transcript and fee services.
    // A "-" if one cannot be read, so the dashboard still opens.
    array<Fig ^> ^ MyFigures(double required) {
        String ^ gpa = "-";
        String ^ gpaSub = "No grades yet";
        String ^ earned = "-";
        double bar = -1;
        try {
            uarms::Transcript t = app_->transcripts().build(*session_, session_->personId);
            earned = Ui::S(uarms::money::fixed1(t.creditsEarned()));
            if (required > 0) {
                bar = t.creditsEarned() / required;
            }
            if (!t.grades().empty()) {
                gpa = Ui::S(uarms::money::fixed2(t.gpa()));
                gpaSub = "Below 2.00, no class yet";
                if (!t.degreeClass().empty()) {
                    gpaSub = Ui::S(t.degreeClass());
                }
            }
        } catch (const std::exception&) {
            gpaSub = "Could not load";
        }
        String ^ credSub = "of " + Ui::S(uarms::money::fixed1(required)) + " to graduate";

        String ^ balance = "-";
        String ^ balSub = "No fees yet";
        try {
            uarms::FeeStatement st = app_->fees().statement(*session_, session_->personId);
            if (!st.charges.empty() || !st.payments.empty()) {
                balance = Ui::S(uarms::money::format(Math::Abs(st.balance)));
                if (st.balance > 0.005) {
                    balSub = "GHS still owed";
                } else if (st.balance < -0.005) {
                    balSub = "GHS in credit";
                } else {
                    balance = "0.00";
                    balSub = "Fully paid";
                }
            }
        } catch (const std::exception&) {
            balSub = "Could not load";
        }

        Fig ^ cgpaFig = gcnew Fig("CGPA", gpa, gpaSub, false, -1);
        Fig ^ credFig = gcnew Fig("Credits", earned, credSub, false, bar);
        Fig ^ balFig = gcnew Fig("Balance", balance, balSub, false, -1);
        Clickable(cgpaFig, Go::MyTranscript);
        Clickable(credFig, Go::MyTranscript);
        Clickable(balFig, Go::MyFees);
        return gcnew array<Fig ^>{cgpaFig, credFig, balFig};
    }
};

} // namespace Forms
