#pragma once
// A small form for adding or editing one thing (a course, a semester...).
// The owner adds fields, then handles Saving: it reads the fields, calls
// the service, and either calls Done() or ShowError(). The dialog stays
// open on an error, so nothing typed is lost.

#include "Ui.h"

namespace Forms {

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

ref class InputDialog : Ui::AppForm {
public:
    InputDialog(String ^ title, String ^ kicker, String ^ heading,
                String ^ lead, String ^ saveText)
        : Ui::AppForm(nullptr, nullptr, title, 520, 300, false), saveText_(saveText) {
        col_ = gcnew Ui::Column(this, 30, 26, 460);
        col_->Kicker(kicker);
        col_->SmallTitle(heading);
        if (lead != nullptr) {
            col_->Lead(lead);
        }
    }

    event EventHandler ^ Saving;

    TextBox ^ AddText(String ^ label, String ^ hint, String ^ value) {
        return col_->FieldAt(label, hint, value, 30, 460, true);
    }
    ComboBox ^ AddChoice(String ^ label, String ^ hint, array<String ^> ^ options) {
        return col_->ChoiceAt(label, hint, options, 30, 460, true);
    }
    // Two fields side by side.
    TextBox ^ AddTextLeft(String ^ label, String ^ hint, String ^ value) {
        return col_->FieldAt(label, hint, value, 30, 222, false);
    }
    TextBox ^ AddTextRight(String ^ label, String ^ hint, String ^ value) {
        return col_->FieldAt(label, hint, value, 268, 222, true);
    }
    void AddNote(String ^ text) {
        col_->Gap(8);
        col_->Lead(text);
    }

    // Call after the last field: adds the error line and the buttons.
    void Finish() {
        error_ = col_->ErrorLine();
        ClientSize = Drawing::Size(520, col_->Y + 56);
        int right = BarRight();
        Ui::RoundButton ^ save = BarButton(saveText_, Ui::Kind::Primary, right,
                                                gcnew EventHandler(this, &InputDialog::SaveClick));
        BarButton("Cancel", Ui::Kind::Secondary, right,
                  gcnew EventHandler(this, &InputDialog::CancelClick));
        AcceptButton = save;
    }

    void ShowError(String ^ message) { error_->Text = message; }
    void Done() {
        DialogResult = Windows::Forms::DialogResult::OK;
        Close();
    }

private:
    void SaveClick(Object ^, EventArgs ^) {
        error_->Text = "";
        try {
            Saving(this, EventArgs::Empty);
        } catch (const uarms::UarmsException& e) {
            ShowError(Ui::S(e.what()));
        } catch (const std::exception& e) {
            ShowError("Unexpected error: " + Ui::S(e.what()));
        } catch (FormatException ^) {
            ShowError("Please type a number where a number is asked for.");
        }
    }
    void CancelClick(Object ^, EventArgs ^) {
        DialogResult = Windows::Forms::DialogResult::Cancel;
        Close();
    }

    Ui::Column ^ col_;
    Label ^ error_;
    String ^ saveText_;
};

// Reads a number typed in a box. Throws ValidationError with the field's
// name when it is not a number.
inline double ReadNumber(TextBox ^ box, String ^ field) {
    double value;
    String ^ text = box->Text->Trim()->Replace(",", ".");
    if (!Double::TryParse(text, Globalization::NumberStyles::Float,
                          Globalization::CultureInfo::InvariantCulture, value)) {
        throw uarms::ValidationError(Ui::N(field) + " must be a number.");
    }
    return value;
}
inline int ReadWhole(TextBox ^ box, String ^ field) {
    int value;
    if (!Int32::TryParse(box->Text->Trim(), value)) {
        throw uarms::ValidationError(Ui::N(field) + " must be a whole number.");
    }
    return value;
}

} // namespace Forms
