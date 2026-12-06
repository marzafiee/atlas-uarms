#pragma once
// Ctrl+K quick jump. On a dashboard, press Ctrl+K (or click Jump to), type
// a few letters and press Enter. It finds screens and, for the registry,
// people. A shortcut for people who know what they want, which beginners
// can ignore (Nielsen 7: flexibility and efficiency of use).
// The screens come from the dashboard's own tiles and are checked again
// with AccessControl::can, so it never offers a screen your role cannot open.

#include "Ui.h"
#include "common/AccessControl.h"

namespace Forms {

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;

public
enum class JumpKind { Heading, Screen, Person };

// One line in the list: a heading, a screen or a person.
ref class JumpItem {
public:
    JumpKind Kind;
    String ^ Title;
    String ^ Sub;
    String ^ Words;  // what a search can match, in lower case
    Object ^ Target; // a screen: what the dashboard opens
    String ^ Role;   // a person: Student, Lecturer or Admin staff
    String ^ Number; // a person: index or staff number
    String ^ Initials;
    bool Locked; // a person: locked after 5 wrong passwords
    int Glyph;   // a screen: the same icon as its tile (0 = none)

    static JumpItem ^ MakeHeading(String ^ text) {
        JumpItem ^ it = gcnew JumpItem();
        it->Kind = JumpKind::Heading;
        it->Title = text;
        it->Words = "";
        return it;
    }
    // more: extra words that also find it ("login" finds Accounts).
    static JumpItem ^ MakeScreen(String ^ title, String ^ sub, String ^ more, Object ^ target) {
        JumpItem ^ it = gcnew JumpItem();
        it->Kind = JumpKind::Screen;
        it->Title = title;
        it->Sub = sub;
        it->Words = (title + " " + sub + " " + more)->ToLower();
        it->Target = target;
        return it;
    }
    static JumpItem ^ MakePerson(String ^ name, String ^ initials, String ^ role, String ^ number,
                                 String ^ username, bool active, bool locked) {
        JumpItem ^ it = gcnew JumpItem();
        it->Kind = JumpKind::Person;
        it->Title = name;
        it->Initials = initials;
        it->Sub = role + ", " + number + ", " + username;
        if (!active) {
            it->Sub += ", deactivated";
        }
        it->Words = (name + " " + role + " " + number + " " + username)->ToLower();
        it->Role = role;
        it->Number = number;
        it->Locked = locked;
        return it;
    }
};

ref class QuickJumpForm : Ui::AppForm {
public:
    QuickJumpForm(uarms::data::AppServices* app, uarms::Session* session,
                  Collections::Generic::List<JumpItem ^> ^ screens)
        : Ui::AppForm(app, session, "Jump to", 560, 446, false), screens_(screens) {
        people_ = gcnew Collections::Generic::List<JumpItem ^>();
        peopleFor_ = String::Empty;
        query_ = String::Empty;
        findPeople_ = uarms::AccessControl::can(session->role, uarms::Permission::ManagePeople);
        seeLogins_ = uarms::AccessControl::can(session->role, uarms::Permission::ManageAccounts);

        search_ = gcnew TextBox();
        search_->BorderStyle = BorderStyle::FixedSingle;
        search_->Font = Ui::F(11.25f);
        search_->Location = Point(20, 20);
        search_->Width = 520;
        String ^ cue = "Type the name of a screen";
        if (findPeople_) {
            cue = "Type a screen, a name, a username or a number";
        }
        Ui::SetCue(search_, cue);
        search_->TextChanged += gcnew EventHandler(this, &QuickJumpForm::Typed);
        search_->KeyDown += gcnew KeyEventHandler(this, &QuickJumpForm::SearchKey);
        Controls->Add(search_);

        list_ = gcnew ListBox();
        list_->DrawMode = DrawMode::OwnerDrawVariable;
        list_->BorderStyle = BorderStyle::None;
        list_->BackColor = Ui::White();
        list_->IntegralHeight = false;
        list_->TabStop = false;
        list_->MeasureItem += gcnew MeasureItemEventHandler(this, &QuickJumpForm::MeasureRow);
        list_->DrawItem += gcnew DrawItemEventHandler(this, &QuickJumpForm::DrawRow);
        list_->MouseClick += gcnew MouseEventHandler(this, &QuickJumpForm::RowClick);

        none_ = gcnew Label();
        none_->Font = Ui::F(9.75f);
        none_->ForeColor = Ui::Muted();
        none_->BackColor = Ui::White();
        none_->TextAlign = ContentAlignment::MiddleCenter;
        none_->Dock = DockStyle::Fill;
        none_->Visible = false;

        Ui::Card ^ frame = gcnew Ui::Card(Ui::White(), Ui::Line(), 14);
        frame->Padding = Windows::Forms::Padding(6, 8, 6, 8);
        frame->Location = Point(20, 62);
        frame->Size = Drawing::Size(520, 330);
        list_->Dock = DockStyle::Fill;
        frame->Controls->Add(list_);
        frame->Controls->Add(none_);
        none_->BringToFront();
        Controls->Add(frame);

        Label ^ keys = gcnew Label();
        keys->Text = "Up and Down move.   Enter opens.   Esc closes.";
        keys->Font = Ui::F(9);
        keys->ForeColor = Ui::Muted();
        keys->AutoSize = true;
        keys->Location = Point(20, 408);
        Controls->Add(keys);
        Label ^ only = gcnew Label();
        only->Text = "Only screens your role can open";
        only->Font = Ui::F(9);
        only->ForeColor = Ui::Muted();
        only->AutoSize = true;
        Controls->Add(only);
        only->Location = Point(540 - only->PreferredWidth, 408);

        // People are looked up 0.25 s after the typing stops, not on every key.
        timer_ = gcnew System::Windows::Forms::Timer();
        timer_->Interval = 250;
        timer_->Tick += gcnew EventHandler(this, &QuickJumpForm::FindPeople);

        ActiveControl = search_;
        Refill();
    }

    // What was picked (null if the window was closed).
    property JumpItem ^ Chosen {
        JumpItem ^ get() { return chosen_; }
    }

protected:
    virtual void OnFormClosed(FormClosedEventArgs ^ e) override {
        timer_->Stop();
        Ui::AppForm::OnFormClosed(e);
    }

private:
    String ^ Query() { return search_->Text->Trim(); }

    void Typed(Object ^, EventArgs ^) {
        timer_->Stop();
        String ^ q = Query();
        if (findPeople_ && q->Length >= 2 && !String::Equals(q, peopleFor_)) {
            timer_->Start();
        }
        Refill();
    }

    void FindPeople(Object ^, EventArgs ^) {
        timer_->Stop();
        String ^ q = Query();
        people_->Clear();
        peopleFor_ = q;
        UI_TRY {
            std::string text = Ui::N(q);
            uarms::PeopleService& people = app_->people();
            for (const uarms::Student& s : people.searchStudents(*session_, text, 6, 0)) {
                AddPerson(s.personId(), Ui::S(s.fullName()),
                          Ui::Initials(s.firstName(), s.lastName()), "Student",
                          Ui::S(s.indexNumber()), Ui::S(s.username()), s.isActive());
            }
            for (const uarms::Faculty& f : people.searchFaculty(*session_, text, 6, 0)) {
                AddPerson(f.personId(),
                          Ui::S(f.title().empty() ? f.fullName() : f.title() + " " + f.fullName()),
                          Ui::Initials(f.firstName(), f.lastName()), "Lecturer",
                          Ui::S(f.staffNumber()), Ui::S(f.username()), f.isActive());
            }
            for (const uarms::AdminStaff& a : people.searchAdminStaff(*session_, text, 6, 0)) {
                AddPerson(a.personId(), Ui::S(a.fullName()),
                          Ui::Initials(a.firstName(), a.lastName()), "Admin staff",
                          Ui::S(a.staffNumber()), Ui::S(a.username()), a.isActive());
            }
        }
        UI_CATCH(this)
        Refill();
    }
    void AddPerson(int personId, String ^ name, String ^ initials, String ^ role,
                   String ^ number, String ^ username, bool active) {
        bool locked = false;
        if (seeLogins_) {
            uarms::LoginInfo info = app_->people().loginInfo(*session_, personId);
            locked = info.hasLogin && info.locked;
        }
        people_->Add(JumpItem::MakePerson(name, initials, role, number, username, active, locked));
    }

    // 0: the title starts with what was typed, 1: a word in the title does,
    // 2: it matched somewhere else. Best first.
    static int Rank(JumpItem ^ it, String ^ q) {
        String ^ title = it->Title->ToLower();
        if (q->Length == 0 || title->StartsWith(q)) {
            return 0;
        }
        return title->Contains(" " + q) ? 1 : 2;
    }

    // Rebuilds the list for what is typed now.
    void Refill() {
        query_ = Query();
        String ^ q = query_->ToLower();
        list_->BeginUpdate();
        list_->Items->Clear();

        array<Collections::Generic::List<JumpItem ^> ^> ^ ranked =
            gcnew array<Collections::Generic::List<JumpItem ^> ^>(3);
        for (int i = 0; i < 3; ++i) {
            ranked[i] = gcnew Collections::Generic::List<JumpItem ^>();
        }
        for each (JumpItem ^ it in screens_) {
            if (q->Length == 0 || it->Words->Contains(q)) {
                ranked[Rank(it, q)]->Add(it);
            }
        }
        if (ranked[0]->Count + ranked[1]->Count + ranked[2]->Count > 0) {
            String ^ heading = "SCREENS";
            if (q->Length == 0) {
                heading = "YOUR SCREENS";
            }
            list_->Items->Add(JumpItem::MakeHeading(heading));
            for (int i = 0; i < 3; ++i) {
                for each (JumpItem ^ it in ranked[i]) {
                    list_->Items->Add(it);
                }
            }
        }

        // People from the last lookup that still match what is typed.
        if (q->Length >= 2) {
            bool exact = String::Equals(query_, peopleFor_);
            int shown = 0;
            for each (JumpItem ^ p in people_) {
                if (shown == 6) {
                    break;
                }
                if (exact || p->Words->Contains(q)) {
                    if (shown == 0) {
                        list_->Items->Add(JumpItem::MakeHeading("PEOPLE"));
                    }
                    list_->Items->Add(p);
                    ++shown;
                }
            }
        }
        list_->EndUpdate();

        bool empty = list_->Items->Count == 0;
        if (empty && timer_->Enabled) {
            none_->Text = "Looking for people...";
        } else if (empty) {
            String ^ tip = "Try the name of a screen.";
            if (findPeople_) {
                tip = "Try a surname, a username or a screen name.";
            }
            none_->Text = "Nothing matches \"" + query_ + "\".\n" + tip;
        }
        none_->Visible = empty;
        Step(0);
    }

    bool IsHeading(int index) {
        return safe_cast<JumpItem ^>(list_->Items[index])->Kind == JumpKind::Heading;
    }
    // delta 0: select the first line that is not a heading.
    void Step(int delta) {
        int count = list_->Items->Count;
        if (count == 0) {
            return;
        }
        int i = list_->SelectedIndex;
        if (delta == 0) {
            i = -1;
            delta = 1;
        }
        int j = i + delta;
        while (j >= 0 && j < count && IsHeading(j)) {
            j += delta;
        }
        if (j >= 0 && j < count) {
            list_->SelectedIndex = j;
        }
    }
    void Choose(int index) {
        if (index < 0 || index >= list_->Items->Count || IsHeading(index)) {
            return;
        }
        chosen_ = safe_cast<JumpItem ^>(list_->Items[index]);
        DialogResult = Windows::Forms::DialogResult::OK;
        Close();
    }

    void SearchKey(Object ^, KeyEventArgs ^ e) {
        if (e->KeyCode == Keys::Down || e->KeyCode == Keys::Up) {
            Step(e->KeyCode == Keys::Down ? 1 : -1);
            e->Handled = true;
            e->SuppressKeyPress = true;
        } else if (e->KeyCode == Keys::Enter) {
            e->Handled = true;
            e->SuppressKeyPress = true;
            if (timer_->Enabled) {
                FindPeople(nullptr, nullptr); // typed fast: look now, then open
            }
            Choose(list_->SelectedIndex);
        }
    }
    void RowClick(Object ^, MouseEventArgs ^ e) {
        int index = list_->IndexFromPoint(e->Location);
        if (index >= 0 && !IsHeading(index)) {
            Choose(index);
            return;
        }
        Step(0);
        search_->Focus();
    }

    void MeasureRow(Object ^, MeasureItemEventArgs ^ e) {
        JumpItem ^ it = safe_cast<JumpItem ^>(list_->Items[e->Index]);
        e->ItemHeight = it->Kind == JumpKind::Heading ? 28 : 48;
    }
    void DrawRow(Object ^, DrawItemEventArgs ^ e) {
        if (e->Index < 0 || e->Index >= list_->Items->Count) {
            return;
        }
        JumpItem ^ it = safe_cast<JumpItem ^>(list_->Items[e->Index]);
        Graphics ^ g = e->Graphics;
        Rectangle r = e->Bounds;
        SolidBrush back(Ui::White());
        g->FillRectangle(% back, r);
        TextFormatFlags flags =
            TextFormatFlags::NoPadding | TextFormatFlags::NoPrefix | TextFormatFlags::SingleLine;
        if (it->Kind == JumpKind::Heading) {
            TextRenderer::DrawText(g, it->Title, Ui::B(8.25f), Point(r.X + 12, r.Y + 10),
                                   Ui::Muted(), flags);
            return;
        }
        bool on = (e->State & DrawItemState::Selected) == DrawItemState::Selected;
        g->SmoothingMode = SmoothingMode::AntiAlias;
        if (on) {
            SolidBrush selected(Ui::SelectedRow());
            g->FillPath(% selected, Ui::Rounded(RectangleF((float)r.X + 2, (float)r.Y + 2,
                                                           (float)r.Width - 4, (float)r.Height - 4),
                                                10));
        }

        // A grey round face with initials for a person, a grey square for a screen.
        RectangleF icon((float)r.X + 10, (float)r.Y + 9, 30, 30);
        SolidBrush chip(on ? Ui::Line() : Ui::Line2());
        if (it->Kind == JumpKind::Person) {
            g->FillEllipse(% chip, icon);
            TextRenderer::DrawText(g, it->Initials, Ui::B(9), Rectangle(r.X + 10, r.Y + 9, 30, 30),
                                   Ui::Ink(),
                                   TextFormatFlags::HorizontalCenter |
                                       TextFormatFlags::VerticalCenter | TextFormatFlags::NoPrefix);
        } else if (it->Glyph != 0 && Ui::IconFont::Get(11.25f) != nullptr) {
            g->FillPath(% chip, Ui::Rounded(icon, 8));
            Ui::DrawIcon(g, it->Glyph, 11.25f, Rectangle(r.X + 10, r.Y + 9, 30, 30), Ui::Muted());
        } else {
            g->FillPath(% chip, Ui::Rounded(icon, 8));
            SolidBrush mark(Ui::Muted());
            for (int k = 0; k < 4; ++k) {
                g->FillRectangle(% mark, (float)r.X + 18 + (k % 2) * 8, (float)r.Y + 17 + (k / 2) * 8,
                                 6.0f, 6.0f);
            }
        }

        // Title, with the letters you typed marked in pale yellow.
        int x = r.X + 52;
        Drawing::Font ^ titleFont = Ui::B(10);
        int at = query_->Length > 0
                     ? it->Title->IndexOf(query_, StringComparison::OrdinalIgnoreCase)
                     : -1;
        if (at >= 0) {
            Drawing::Size big(2000, 40);
            int before = at == 0 ? 0
                                 : TextRenderer::MeasureText(g, it->Title->Substring(0, at),
                                                             titleFont, big, flags)
                                       .Width;
            int width = TextRenderer::MeasureText(g, it->Title->Substring(at, query_->Length),
                                                  titleFont, big, flags)
                            .Width;
            SolidBrush marker(Ui::Marker());
            g->FillRectangle(% marker, x + before - 1, r.Y + 7, width + 2, 19);
        }

        // The right side: Locked, and an Enter key on the selected line.
        int right = r.Right - 12;
        if (on) {
            String ^ key = "Enter";
            int w = TextRenderer::MeasureText(g, key, Ui::B(8.25f), Drawing::Size(200, 40), flags)
                        .Width + 14;
            RectangleF box((float)right - w, (float)r.Y + 14, (float)w, 20.0f);
            Pen pen(Ui::HoverLine());
            g->DrawPath(% pen, Ui::Rounded(box, 5));
            TextRenderer::DrawText(g, key, Ui::B(8.25f), Rectangle(right - w, r.Y + 14, w, 20),
                                   Ui::Muted(),
                                   TextFormatFlags::HorizontalCenter |
                                       TextFormatFlags::VerticalCenter | TextFormatFlags::NoPrefix);
            right -= w + 8;
        }
        if (it->Locked) {
            int w = Ui::PillWidth("Locked");
            Ui::PaintPill(g, right - w, r.Y + r.Height / 2, w, "Locked", on);
            right -= w + 8;
        }

        TextRenderer::DrawText(g, it->Title, titleFont,
                               Rectangle(x, r.Y + 8, Math::Max(10, right - x), 20), Ui::Ink(),
                               flags | TextFormatFlags::EndEllipsis);
        TextRenderer::DrawText(g, it->Sub, Ui::F(9),
                               Rectangle(x, r.Y + 28, Math::Max(10, right - x), 16), Ui::Muted(),
                               flags | TextFormatFlags::EndEllipsis);
    }

    Collections::Generic::List<JumpItem ^> ^ screens_;
    Collections::Generic::List<JumpItem ^> ^ people_;
    String ^ peopleFor_; // what people_ was looked up for
    String ^ query_;     // what the list shows now
    bool findPeople_;
    bool seeLogins_;
    TextBox ^ search_;
    ListBox ^ list_;
    Label ^ none_;
    System::Windows::Forms::Timer ^ timer_;
    JumpItem ^ chosen_;
};

} // namespace Forms
