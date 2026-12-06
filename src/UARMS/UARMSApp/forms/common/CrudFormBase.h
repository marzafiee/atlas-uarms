#pragma once
// The list screen every module copies: a heading, a search box, action
// buttons, a grid and Previous / Next (25 rows a page, so 10,000 rows
// never load at once). Subclasses add columns, actions and LoadRows().
// The search is live: the list filters 0.3 s after you stop typing (so
// MySQL is not asked on every key). Ctrl+F jumps to the box, Esc clears it,
// and a search with no matches says so and offers Clear search.

#include "Ui.h"

namespace Forms {

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

ref class CrudFormBase abstract : Ui::AppForm {
public:
    static const int PageSize = 25;

    // Opens the list already searched for `text`, with the first match
    // selected and the grid focused, so Enter opens it (Ctrl+K uses this).
    void StartWith(String ^ text) {
        if (search_ == nullptr) {
            return;
        }
        search_->Text = text;
        offset_ = 0;
        Reload();
        selectFirst_ = true;
    }

protected:
    // searchHint nullptr = no search box. paged = false hides Previous / Next.
    CrudFormBase(uarms::data::AppServices* app, uarms::Session* session, String ^ title,
                 String ^ kicker, String ^ heading, String ^ lead,
                 String ^ searchHint, bool paged)
        : Ui::AppForm(app, session, title, 1000, 640, true), paged_(paged) {
        searched_ = String::Empty;
        Ui::Column col(this, 30, 24, 940);
        col.Kicker(kicker);
        col.Title(heading);
        Label ^ leadLabel = col.Lead(lead);
        leadLabel->Anchor = AnchorStyles::Top | AnchorStyles::Left;

        toolbarY_ = col.Y + 10;
        actionRight_ = ClientSize.Width - 30;
        searchRight_ = 30;
        if (searchHint != nullptr) {
            search_ = gcnew TextBox();
            search_->BorderStyle = BorderStyle::FixedSingle;
            search_->Font = Ui::F(10);
            search_->Location = Point(30, toolbarY_ + 4);
            search_->Width = 400;
            Ui::SetCue(search_, searchHint);
            search_->KeyDown += gcnew KeyEventHandler(this, &CrudFormBase::SearchKey);
            search_->TextChanged += gcnew EventHandler(this, &CrudFormBase::SearchTyped);
            Controls->Add(search_);
            (gcnew ToolTip())->SetToolTip(search_, "Ctrl+F jumps here. Esc clears it.");
            searchTimer_ = gcnew System::Windows::Forms::Timer();
            searchTimer_->Interval = 300;
            searchTimer_->Tick += gcnew EventHandler(this, &CrudFormBase::SearchTick);
            searchRight_ = 30 + search_->Width + 8;
        }

        grid_ = Ui::MakeGrid();
        grid_->SelectionChanged += gcnew EventHandler(this, &CrudFormBase::SelectionMoved);
        grid_->CellDoubleClick +=
            gcnew DataGridViewCellEventHandler(this, &CrudFormBase::RowDoubleClick);
        grid_->KeyDown += gcnew KeyEventHandler(this, &CrudFormBase::GridKey);
        frame_ = Ui::Framed(grid_);
        frame_->Location = Point(30, toolbarY_ + 50);
        frame_->Size =
            Drawing::Size(ClientSize.Width - 60, ClientSize.Height - toolbarY_ - 50 - 64);
        frame_->Anchor =
            AnchorStyles::Top | AnchorStyles::Bottom | AnchorStyles::Left | AnchorStyles::Right;
        Controls->Add(frame_);
        BuildEmptyPanel();

        status_ = gcnew Label();
        status_->Font = Ui::F(9.4f);
        status_->ForeColor = Ui::Muted();
        status_->AutoSize = true;
        status_->Location = Point(30, ClientSize.Height - 40);
        status_->Anchor = AnchorStyles::Bottom | AnchorStyles::Left;
        Controls->Add(status_);

        pagerRight_ = ClientSize.Width - 30;
        if (paged) {
            next_ = PagerButton("Next", gcnew EventHandler(this, &CrudFormBase::NextPage));
            previous_ =
                PagerButton("Previous", gcnew EventHandler(this, &CrudFormBase::PreviousPage));
        }
        Activated += gcnew EventHandler(this, &CrudFormBase::Reactivated);
    }

    // Fill grid_ with up to `limit` rows from `offset`. Put an id or code
    // in each row's Tag. Return how many rows were added.
    virtual int LoadRows(String ^ query, int offset, int limit) = 0;
    // Called when the selection changes, to switch buttons on and off.
    virtual void SelectionChanged() {}
    // Double-click or Enter on a row.
    virtual void OpenRow() {}
    // Text under the grid when nothing is selected.
    virtual String ^ Hint() {
        return nullptr;
    }

    // An action button on the right of the toolbar (added right to left).
    Ui::RoundButton ^ AddAction(String ^ text, Ui::Kind kind, EventHandler ^ click) {
        Ui::RoundButton ^ b = gcnew Ui::RoundButton(text, kind);
        b->Location = Point(actionRight_ - b->Width, toolbarY_);
        b->Anchor = AnchorStyles::Top | AnchorStyles::Right;
        b->Click += click;
        Controls->Add(b);
        actionRight_ -= b->Width + 8;
        return b;
    }
    // A button under the grid, next to Previous / Next (added right to left).
    Ui::RoundButton ^ PagerButton(String ^ text, EventHandler ^ click) {
        Ui::RoundButton ^ b = gcnew Ui::RoundButton(text, Ui::Kind::Secondary);
        b->Location = Point(pagerRight_ - b->Width, ClientSize.Height - 50);
        b->Anchor = AnchorStyles::Bottom | AnchorStyles::Right;
        b->Click += click;
        Controls->Add(b);
        pagerRight_ -= b->Width + 8;
        return b;
    }
    // A control on the left of the toolbar, after the search box.
    void AddToolbarLeft(Control ^ c) {
        c->Location = Point(searchRight_, toolbarY_ + (36 - c->Height) / 2);
        Controls->Add(c);
        searchRight_ += c->Width + 8;
    }

    void Reload() {
        if (searchTimer_ != nullptr) {
            searchTimer_->Stop();
        }
        searched_ = Query();
        Object ^ keep = SelectedTag();
        grid_->Rows->Clear();
        int added = 0;
        UI_TRY { added = LoadRows(Query(), offset_, paged_ ? PageSize + 1 : 100000); }
        UI_CATCH(this)
        bool more = paged_ && grid_->Rows->Count > PageSize;
        if (more) {
            grid_->Rows->RemoveAt(PageSize);
        }
        if (paged_) {
            previous_->Enabled = offset_ > 0;
            next_->Enabled = more;
        }
        grid_->ClearSelection();
        if (keep != nullptr) {
            for each (DataGridViewRow ^ row in grid_->Rows) {
                if (keep->Equals(row->Tag)) {
                    row->Selected = true;
                    grid_->CurrentCell = row->Cells[0];
                }
            }
        }
        ShowEmptyPanel();
        UpdateStatus();
        SelectionChanged();
    }
    void UpdateStatus() {
        String ^ hint = Hint();
        if (SelectedTag() == nullptr || hint == nullptr) {
            int count = grid_->Rows->Count;
            String ^ text;
            if (count == 0) {
                text = searched_->Length > 0 ? "" : "Nothing to show.";
            } else if (searched_->Length > 0) {
                text = String::Format("Showing {0} to {1} for \"{2}\".", offset_ + 1,
                                      offset_ + count, searched_);
            } else {
                text = String::Format("Showing {0} to {1}.", offset_ + 1, offset_ + count);
            }
            status_->Text = hint != nullptr && SelectedTag() == nullptr && count > 0 ? text + " " + hint : text;
        } else {
            status_->Text = hint;
        }
    }

    String ^ Query() { return search_ == nullptr ? "" : search_->Text->Trim(); }
    Object ^ SelectedTag() {
        if (grid_->SelectedRows->Count == 0) {
            return nullptr;
        }
        return grid_->SelectedRows[0]->Tag;
    }
    int SelectedId() {
        Object ^ tag = SelectedTag();
        return tag == nullptr ? 0 : safe_cast<int>(tag);
    }
    // Adds a row and returns it, so the caller can set Tag and mute cells.
    DataGridViewRow ^ AddRow(Object ^ tag, ... array<String ^> ^ cells) {
        int index = grid_->Rows->Add(cells);
        DataGridViewRow ^ row = grid_->Rows[index];
        row->Tag = tag;
        return row;
    }

    DataGridView ^ grid_;
    Ui::Card ^ frame_;
    Label ^ status_;
    TextBox ^ search_;
    int toolbarY_;

    // Ctrl+F: go to the search box. Esc: clear a search (dialogs still
    // close on Esc, in AppForm).
    virtual void OnKeyDown(KeyEventArgs ^ e) override {
        if (search_ != nullptr && e->Control && e->KeyCode == Keys::F) {
            search_->Focus();
            search_->SelectAll();
            e->Handled = true;
            e->SuppressKeyPress = true;
            return;
        }
        if (search_ != nullptr && e->KeyCode == Keys::Escape && search_->Text->Length > 0) {
            ClearSearch();
            e->Handled = true;
            e->SuppressKeyPress = true;
            return;
        }
        Ui::AppForm::OnKeyDown(e);
    }

private:
    void SearchKey(Object ^, KeyEventArgs ^ e) {
        if (e->KeyCode == Keys::Enter) {
            e->SuppressKeyPress = true;
            offset_ = 0;
            Reload();
        }
    }
    // Live search: restart the 0.3 s wait on every key.
    void SearchTyped(Object ^, EventArgs ^) {
        searchTimer_->Stop();
        searchTimer_->Start();
    }
    void SearchTick(Object ^, EventArgs ^) {
        searchTimer_->Stop();
        if (Query() == searched_) {
            return; // already showing this search
        }
        offset_ = 0;
        Reload();
    }
    void ClearSearch() {
        search_->Clear();
        offset_ = 0;
        Reload();
        search_->Focus();
    }
    void ClearClick(Object ^, EventArgs ^) { ClearSearch(); }

    // The friendly empty list: a white panel over the grid (Nielsen 9: say
    // what happened and how to fix it).
    void BuildEmptyPanel() {
        empty_ = gcnew Panel();
        empty_->BackColor = Ui::White();
        empty_->Dock = DockStyle::Fill;
        empty_->Visible = false;
        emptyTitle_ = gcnew Label();
        emptyTitle_->Font = Ui::B(12);
        emptyTitle_->ForeColor = Ui::Ink();
        emptyTitle_->TextAlign = ContentAlignment::MiddleCenter;
        emptyTitle_->AutoEllipsis = true;
        emptyHint_ = gcnew Label();
        emptyHint_->Font = Ui::F(9.75f);
        emptyHint_->ForeColor = Ui::Muted();
        emptyHint_->TextAlign = ContentAlignment::MiddleCenter;
        emptyHint_->Text = "Check the spelling, or try fewer letters.";
        emptyClear_ = gcnew Ui::RoundButton("Clear search", Ui::Kind::Secondary);
        emptyClear_->Click += gcnew EventHandler(this, &CrudFormBase::ClearClick);
        empty_->Controls->Add(emptyTitle_);
        empty_->Controls->Add(emptyHint_);
        empty_->Controls->Add(emptyClear_);
        empty_->Resize += gcnew EventHandler(this, &CrudFormBase::PlaceEmptyPanel);
        frame_->Controls->Add(empty_);
        empty_->BringToFront();
    }
    void PlaceEmptyPanel(Object ^, EventArgs ^) {
        int w = empty_->ClientSize.Width;
        int top = Math::Max(10, (empty_->ClientSize.Height - 110) / 2);
        emptyTitle_->SetBounds(20, top, Math::Max(40, w - 40), 28);
        emptyHint_->SetBounds(20, top + 32, Math::Max(40, w - 40), 22);
        emptyClear_->Location = Point((w - emptyClear_->Width) / 2, top + 68);
    }
    void ShowEmptyPanel() {
        bool none = search_ != nullptr && grid_->Rows->Count == 0 && searched_->Length > 0;
        if (none) {
            emptyTitle_->Text = "Nothing matches \"" + searched_ + "\"";
            PlaceEmptyPanel(nullptr, nullptr);
        }
        empty_->Visible = none;
    }
    void GridKey(Object ^, KeyEventArgs ^ e) {
        if (e->KeyCode == Keys::Enter && SelectedTag() != nullptr) {
            e->SuppressKeyPress = true;
            OpenRow();
        }
    }
    void NextPage(Object ^, EventArgs ^) {
        offset_ += PageSize;
        Reload();
    }
    void PreviousPage(Object ^, EventArgs ^) {
        offset_ = Math::Max(0, offset_ - PageSize);
        Reload();
    }
    void SelectionMoved(Object ^, EventArgs ^) {
        UpdateStatus();
        SelectionChanged();
    }
    void RowDoubleClick(Object ^, DataGridViewCellEventArgs ^ e) {
        if (e->RowIndex >= 0) {
            OpenRow();
        }
    }
    // The first time the window shows, the grid selects row 0 by itself;
    // clear that so nothing is selected until the user clicks.
    void Reactivated(Object ^, EventArgs ^) {
        if (!shown_) {
            shown_ = true;
            grid_->ClearSelection();
            if (selectFirst_ && grid_->Rows->Count > 0) {
                grid_->Rows[0]->Selected = true;
                grid_->CurrentCell = grid_->Rows[0]->Cells[0];
                ActiveControl = grid_;
            }
            UpdateStatus();
            SelectionChanged();
        }
    }

    bool paged_;
    bool shown_ = false;
    bool selectFirst_ = false;
    String ^ searched_;
    System::Windows::Forms::Timer ^ searchTimer_;
    Panel ^ empty_;
    Label ^ emptyTitle_;
    Label ^ emptyHint_;
    Ui::RoundButton ^ emptyClear_;
    int offset_ = 0;
    int actionRight_;
    int searchRight_;
    int pagerRight_;
    Ui::RoundButton ^ previous_;
    Ui::RoundButton ^ next_;
};

} // namespace Forms
