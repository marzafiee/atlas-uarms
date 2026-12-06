#pragma once
// Appearance: Light, Dark or Match Windows, and the main colour (Ink or
// Atlas blue). It changes straight away and is saved for this Windows user
// (%APPDATA%\AtlasUARMS\appearance.ini). Message boxes are drawn by Windows,
// so they keep the Windows look.

#include "Ui.h"

namespace Forms {

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

ref class AppearanceForm : Ui::AppForm {
public:
    // changed: called after every change, so the window underneath can
    // draw itself again in the new colours.
    AppearanceForm(uarms::data::AppServices* app, uarms::Session* session, EventHandler ^ changed)
        : Ui::AppForm(app, session, "Appearance", 520, 420, false), changed_(changed) {
        focusMode_ = (int)Ui::Look::Mode;
        focusMain_ = -1;
        Build();
    }

private:
    // Builds every control in the current colours (again after a change).
    void Build() {
        SuspendLayout();
        array<Control ^> ^ old = gcnew array<Control ^>(Controls->Count);
        Controls->CopyTo(old, 0);
        Controls->Clear();
        for each (Control ^ c in old) {
            delete c;
        }
        BackColor = Ui::Bg();
        ForeColor = Ui::Ink();

        Ui::Column col(this, 30, 24, 460);
        col.Kicker("Settings");
        col.Title("Appearance");
        col.Lead("How Atlas UARMS looks on this computer. It changes straight away.");
        col.Gap(10);

        col.Text("MODE", Ui::B(8.25f), Ui::Muted(), 24);
        array<Ui::RoundButton ^> ^ modes =
            Choices(col.X, col.Y, gcnew array<String ^>{"Light", "Dark", "Match Windows"},
                    (int)Ui::Look::Mode, gcnew EventHandler(this, &AppearanceForm::ModeClick));
        col.Gap(46);
        String ^ windows = "light";
        if (Ui::WindowsIsDark()) {
            windows = "dark";
        }
        col.Lead("Match Windows follows your Windows setting (now " + windows +
                 "). It is checked when you sign in and when you open this window.");
        col.Gap(12);

        col.Text("MAIN COLOUR", Ui::B(8.25f), Ui::Muted(), 24);
        array<Ui::RoundButton ^> ^ mains =
            Choices(col.X, col.Y, gcnew array<String ^>{"Ink", "Atlas blue"}, (int)Ui::Look::Main,
                    gcnew EventHandler(this, &AppearanceForm::MainClick));
        col.Gap(46);
        col.Lead("For main buttons, the selected row and the keyboard outline. Green, amber "
                 "and red keep their meaning.");

        int right = BarRight();
        BarButton("Done", Ui::Kind::Secondary, right,
                  gcnew EventHandler(this, &AppearanceForm::DoneClick));
        ResumeLayout();

        // Keep the keyboard where it was, for people who use Tab and Space.
        if (focusMain_ >= 0) {
            ActiveControl = mains[focusMain_];
        } else if (focusMode_ >= 0) {
            ActiveControl = modes[focusMode_];
        }
    }

    // A row of buttons. The picked one is filled in the main colour.
    array<Ui::RoundButton ^> ^ Choices(int x, int y, array<String ^> ^ names, int picked,
                                       EventHandler ^ click) {
        array<Ui::RoundButton ^> ^ buttons = gcnew array<Ui::RoundButton ^>(names->Length);
        for (int i = 0; i < names->Length; ++i) {
            bool on = i == picked;
            Ui::RoundButton ^ b =
                gcnew Ui::RoundButton(names[i], on ? Ui::Kind::Primary : Ui::Kind::Secondary);
            b->Location = Point(x, y);
            b->Tag = i;
            b->AccessibleName = on ? names[i] + ", selected" : names[i];
            b->Click += click;
            Controls->Add(b);
            buttons[i] = b;
            x += b->Width + 8;
        }
        return buttons;
    }

    void ModeClick(Object ^ sender, EventArgs ^) {
        focusMode_ = safe_cast<int>(safe_cast<Control ^>(sender)->Tag);
        focusMain_ = -1;
        Ui::UseLook(static_cast<Ui::LookMode>(focusMode_), Ui::Look::Main);
        Changed();
    }
    void MainClick(Object ^ sender, EventArgs ^) {
        focusMain_ = safe_cast<int>(safe_cast<Control ^>(sender)->Tag);
        focusMode_ = -1;
        Ui::UseLook(Ui::Look::Mode, static_cast<Ui::MainColour>(focusMain_));
        Changed();
    }
    // Save, then redraw after the click has finished (the clicked button
    // is replaced by a new one).
    void Changed() {
        Ui::SaveLook();
        BeginInvoke(gcnew MethodInvoker(this, &AppearanceForm::Redraw));
    }
    void Redraw() {
        Build();
        Ui::TitleBar(this);
        Ui::RepaintTitleBar(this);
        if (changed_ != nullptr) {
            changed_(this, EventArgs::Empty);
        }
    }
    void DoneClick(Object ^, EventArgs ^) {
        DialogResult = Windows::Forms::DialogResult::OK;
        Close();
    }

    EventHandler ^ changed_;
    int focusMode_;
    int focusMain_;
};

} // namespace Forms
