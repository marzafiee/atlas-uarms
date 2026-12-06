#pragma once
// The look of every Atlas UARMS window, in one place.
// Palette and type follow the GUI prototype: flat colours, Trebuchet MS,
// rounded buttons, cards and tiles (drawn by us), square text boxes,
// standard Windows message boxes. Light and Dark: see Theme below.

#include "AppServices.h"
#include "common/Exceptions.h"

#include <string>
#include <vector>

namespace Ui {

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;

// ---- colours ----------------------------------------------------------

inline Color Rgb(int rgb) {
    return Color::FromArgb((rgb >> 16) & 255, (rgb >> 8) & 255, rgb & 255);
}

// Appearance: Light, Dark or Match Windows, and the main colour.
public
enum class LookMode { Light, Dark, MatchWindows };
public
enum class MainColour { Ink, Blue };

// The colours of one look. Theme is abstract: LightTheme and DarkTheme each
// give their own colour for every job (polymorphism). Screens only call
// Ui::Bg(), Ui::Ink() and so on, and never ask which theme is on.
// One job per colour: the main colour is for main buttons, the selected row
// and the keyboard outline; green good, amber soon, red a problem.
ref class Theme abstract {
public:
    virtual bool IsDark() = 0;
    virtual Color Bg() = 0;      // window background
    virtual Color Surface() = 0; // cards and tiles
    virtual Color White() = 0;   // grids, text boxes, hover (white in Light)
    virtual Color Ink() = 0;     // text
    virtual Color Muted() = 0;   // hints and second lines
    virtual Color Line() = 0;
    virtual Color Line2() = 0;
    virtual Color Soft() = 0;
    virtual Color HoverLine() = 0;
    virtual Color Error() = 0;
    virtual Color Green() = 0;
    virtual Color Amber() = 0;
    virtual Color GreenSoft() = 0;
    virtual Color GreenText() = 0;
    virtual Color SoonBack() = 0;
    virtual Color SoonText() = 0;
    virtual Color ProblemBack() = 0;
    virtual Color ProblemText() = 0;
    virtual Color PlainBack(bool onSelectedRow) = 0;
    virtual Color PlainText(bool onSelectedRow) = 0;
    virtual Color DangerLine() = 0;
    virtual Color DangerHover() = 0;
    virtual Color ToastBack() = 0;
    virtual Color ToastText() = 0;
    virtual Color ToastTick() = 0;
    virtual Color LinkText() = 0;
    virtual Color Marker() = 0; // the letters you typed in Ctrl+K
    virtual Color Accent(MainColour main) = 0;
    virtual Color AccentText(MainColour main) = 0;
    virtual Color AccentHover(MainColour main) = 0;
    virtual Color SelectedRow(MainColour main) = 0;
    virtual Color FocusRing(MainColour main) = 0;
};

ref class LightTheme : Theme {
public:
    virtual bool IsDark() override { return false; }
    virtual Color Bg() override { return Rgb(0xEEEEEB); }
    virtual Color Surface() override { return Rgb(0xF7F7F4); }
    virtual Color White() override { return Rgb(0xFFFFFF); }
    virtual Color Ink() override { return Rgb(0x181818); }
    virtual Color Muted() override { return Rgb(0x5E5E5B); } // 5.6:1 on Bg (AA needs 4.5:1)
    virtual Color Line() override { return Rgb(0xCECECB); }
    virtual Color Line2() override { return Rgb(0xE3E3E0); }
    virtual Color Soft() override { return Rgb(0xDEDEDB); }
    virtual Color HoverLine() override { return Rgb(0xAAAAAA); }
    virtual Color Error() override { return Rgb(0xA1262F); }
    virtual Color Green() override { return Rgb(0x3B7A46); }
    virtual Color Amber() override { return Rgb(0xB7791F); }
    virtual Color GreenSoft() override { return Rgb(0xDCE7DA); }
    virtual Color GreenText() override { return Rgb(0x2E5A33); }
    virtual Color SoonBack() override { return Rgb(0xF5E8D3); }
    virtual Color SoonText() override { return Rgb(0x7A4E0E); }
    virtual Color ProblemBack() override { return Rgb(0xF6E1E2); }
    virtual Color ProblemText() override { return Rgb(0xA1262F); }
    virtual Color PlainBack(bool sel) override { return sel ? Rgb(0xCECECB) : Rgb(0xDEDEDB); }
    virtual Color PlainText(bool sel) override { return sel ? Rgb(0x4A4A47) : Rgb(0x5E5E5B); }
    virtual Color DangerLine() override { return Rgb(0xE2C3C5); }
    virtual Color DangerHover() override { return Rgb(0xFBF1F1); }
    virtual Color ToastBack() override { return Rgb(0x202020); }
    virtual Color ToastText() override { return Rgb(0xFFFFFF); }
    virtual Color ToastTick() override { return Rgb(0x3B7A46); }
    virtual Color LinkText() override { return Rgb(0x555555); }
    virtual Color Marker() override { return Rgb(0xFFF0B8); }
    virtual Color Accent(MainColour m) override {
        return m == MainColour::Blue ? Rgb(0x2350D8) : Rgb(0x202020);
    }
    virtual Color AccentText(MainColour) override { return Rgb(0xFFFFFF); }
    virtual Color AccentHover(MainColour m) override {
        return m == MainColour::Blue ? Rgb(0x1C44BF) : Rgb(0x3A3A3A);
    }
    virtual Color SelectedRow(MainColour m) override {
        return m == MainColour::Blue ? Rgb(0xDCE4FA) : Rgb(0xDEDEDB);
    }
    virtual Color FocusRing(MainColour m) override {
        return m == MainColour::Blue ? Rgb(0x2350D8) : Rgb(0x181818);
    }
};

// Dark: not black (#161615), so text does not glare; every text colour
// still passes 4.5:1 (checked in the prototype's Design check).
ref class DarkTheme : Theme {
public:
    virtual bool IsDark() override { return true; }
    virtual Color Bg() override { return Rgb(0x161615); }
    virtual Color Surface() override { return Rgb(0x1F1F1D); }
    virtual Color White() override { return Rgb(0x262624); }
    virtual Color Ink() override { return Rgb(0xEDEDEA); }
    virtual Color Muted() override { return Rgb(0xA3A39F); }
    virtual Color Line() override { return Rgb(0x3A3A37); }
    virtual Color Line2() override { return Rgb(0x2C2C2A); }
    virtual Color Soft() override { return Rgb(0x33332F); }
    virtual Color HoverLine() override { return Rgb(0x5A5A56); }
    virtual Color Error() override { return Rgb(0xF08A93); }
    virtual Color Green() override { return Rgb(0x5DBB74); }
    virtual Color Amber() override { return Rgb(0xE0A33A); }
    virtual Color GreenSoft() override { return Rgb(0x1E3324); }
    virtual Color GreenText() override { return Rgb(0x9ED3A8); }
    virtual Color SoonBack() override { return Rgb(0x3A2C17); }
    virtual Color SoonText() override { return Rgb(0xE8C27A); }
    virtual Color ProblemBack() override { return Rgb(0x3D1F22); }
    virtual Color ProblemText() override { return Rgb(0xF2A0A7); }
    virtual Color PlainBack(bool sel) override { return sel ? Rgb(0x44443F) : Rgb(0x33332F); }
    virtual Color PlainText(bool sel) override { return sel ? Rgb(0xC8C8C3) : Rgb(0xB5B5B0); }
    virtual Color DangerLine() override { return Rgb(0x6B3A3E); }
    virtual Color DangerHover() override { return Rgb(0x3D1F22); }
    virtual Color ToastBack() override { return Rgb(0xEDEDEA); }
    virtual Color ToastText() override { return Rgb(0x161615); }
    virtual Color ToastTick() override { return Rgb(0x2E7D46); }
    virtual Color LinkText() override { return Rgb(0xC8C8C4); }
    virtual Color Marker() override { return Rgb(0x5C4B12); }
    virtual Color Accent(MainColour m) override {
        return m == MainColour::Blue ? Rgb(0x3563E9) : Rgb(0xEDEDEA);
    }
    virtual Color AccentText(MainColour m) override {
        return m == MainColour::Blue ? Rgb(0xFFFFFF) : Rgb(0x161615);
    }
    virtual Color AccentHover(MainColour m) override {
        return m == MainColour::Blue ? Rgb(0x4D77F0) : Rgb(0xD2D2CE);
    }
    virtual Color SelectedRow(MainColour m) override {
        return m == MainColour::Blue ? Rgb(0x24335E) : Rgb(0x33332F);
    }
    virtual Color FocusRing(MainColour m) override {
        return m == MainColour::Blue ? Rgb(0x6F93FF) : Rgb(0xEDEDEA);
    }
};

// What the person picked, for the whole app.
ref class Look abstract sealed {
public:
    static Theme ^ Current; // nullptr until the first colour is asked for
    static LookMode Mode;   // Light until LoadLook
    static MainColour Main; // Ink until LoadLook
};
inline Theme ^ T() {
    if (Look::Current == nullptr) {
        Look::Current = gcnew LightTheme();
    }
    return Look::Current;
}

inline bool IsDark() { return T()->IsDark(); }
inline Color Bg() { return T()->Bg(); }
inline Color Surface() { return T()->Surface(); }
inline Color White() { return T()->White(); }
inline Color Ink() { return T()->Ink(); }
inline Color Muted() { return T()->Muted(); }
inline Color Line() { return T()->Line(); }
inline Color Line2() { return T()->Line2(); }
inline Color Soft() { return T()->Soft(); }
inline Color HoverLine() { return T()->HoverLine(); }
inline Color Error() { return T()->Error(); }
inline Color Green() { return T()->Green(); }
inline Color Amber() { return T()->Amber(); }
inline Color GreenSoft() { return T()->GreenSoft(); }
inline Color GreenText() { return T()->GreenText(); }
inline Color SoonBack() { return T()->SoonBack(); }
inline Color SoonText() { return T()->SoonText(); }
inline Color ProblemBack() { return T()->ProblemBack(); }
inline Color ProblemText() { return T()->ProblemText(); }
inline Color PlainBack(bool onSelectedRow) { return T()->PlainBack(onSelectedRow); }
inline Color PlainText(bool onSelectedRow) { return T()->PlainText(onSelectedRow); }
inline Color DangerLine() { return T()->DangerLine(); }
inline Color DangerHover() { return T()->DangerHover(); }
inline Color ToastBack() { return T()->ToastBack(); }
inline Color ToastText() { return T()->ToastText(); }
inline Color ToastTick() { return T()->ToastTick(); }
inline Color LinkText() { return T()->LinkText(); }
inline Color Marker() { return T()->Marker(); }
inline Color Accent() { return T()->Accent(Look::Main); }
inline Color AccentText() { return T()->AccentText(Look::Main); }
inline Color AccentHover() { return T()->AccentHover(Look::Main); }
inline Color SelectedRow() { return T()->SelectedRow(Look::Main); }
inline Color FocusRing() { return T()->FocusRing(Look::Main); }

// Windows' own setting (Settings, Personalisation, Colours, app mode).
inline bool WindowsIsDark() {
    try {
        Object ^ value = Microsoft::Win32::Registry::GetValue(
            "HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
            "AppsUseLightTheme", nullptr);
        return value != nullptr && safe_cast<int>(value) == 0;
    } catch (Exception ^) {
        return false;
    }
}
// Switches the look. Match Windows asks Windows now, so call it again at
// sign-in and when Appearance opens.
inline void UseLook(LookMode mode, MainColour main) {
    Look::Mode = mode;
    Look::Main = main;
    if (mode == LookMode::Dark || (mode == LookMode::MatchWindows && WindowsIsDark())) {
        Look::Current = gcnew DarkTheme();
    } else {
        Look::Current = gcnew LightTheme();
    }
}
// Saved per Windows user: %APPDATA%\AtlasUARMS\appearance.ini
inline String ^ LookFile() {
    return IO::Path::Combine(
        Environment::GetFolderPath(Environment::SpecialFolder::ApplicationData), "AtlasUARMS",
        "appearance.ini");
}
inline void LoadLook() {
    LookMode mode = LookMode::Light;
    MainColour main = MainColour::Ink;
    try {
        if (IO::File::Exists(LookFile())) {
            for each (String ^ line in IO::File::ReadAllLines(LookFile())) {
                String ^ l = line->Trim()->ToLower();
                if (String::Equals(l, "mode=dark")) {
                    mode = LookMode::Dark;
                } else if (String::Equals(l, "mode=windows")) {
                    mode = LookMode::MatchWindows;
                } else if (String::Equals(l, "main=blue")) {
                    main = MainColour::Blue;
                }
            }
        }
    } catch (Exception ^) {
        // unreadable file: start in Light
    }
    UseLook(mode, main);
}
inline void SaveLook() {
    String ^ mode = "light";
    if (Look::Mode == LookMode::Dark) {
        mode = "dark";
    } else if (Look::Mode == LookMode::MatchWindows) {
        mode = "windows";
    }
    String ^ main = "ink";
    if (Look::Main == MainColour::Blue) {
        main = "blue";
    }
    try {
        IO::Directory::CreateDirectory(IO::Path::GetDirectoryName(LookFile()));
        IO::File::WriteAllLines(LookFile(), gcnew array<String ^>{"mode=" + mode, "main=" + main});
    } catch (Exception ^) {
        // not saved: the look still works until the app closes
    }
}

// ---- fonts ------------------------------------------------------------

ref class Fonts abstract sealed {
public:
    // Sizes in points (the prototype's px x 0.75).
    static Font ^ Get(float size, FontStyle style) {
        String ^ key = size.ToString() + "|" + ((int)style).ToString();
        Font ^ font;
        if (!cache->TryGetValue(key, font)) {
            font = gcnew Font("Trebuchet MS", size, style);
            cache->Add(key, font);
        }
        return font;
    }

private:
    static Collections::Generic::Dictionary<String ^, Font ^> ^ cache =
            gcnew Collections::Generic::Dictionary<String ^, Font ^>();
};
inline Font ^ F(float size) { return Fonts::Get(size, FontStyle::Regular); }
inline Font ^ B(float size) {
    return Fonts::Get(size, FontStyle::Bold);
}

// The Windows icon font: Segoe Fluent Icons (Windows 11), else Segoe MDL2
// Assets (Windows 10). Get returns nullptr if neither is there (no icons).
ref class IconFont abstract sealed {
public:
    static Font ^ Get(float size) {
        if (!checked_) {
            checked_ = true;
            family_ = Find("Segoe Fluent Icons");
            if (family_ == nullptr) {
                family_ = Find("Segoe MDL2 Assets");
            }
        }
        if (family_ == nullptr) {
            return nullptr;
        }
        String ^ key = size.ToString();
        Font ^ font;
        if (!cache_->TryGetValue(key, font)) {
            font = gcnew Font(family_, size, FontStyle::Regular);
            cache_->Add(key, font);
        }
        return font;
    }

private:
    static String ^ Find(String ^ name) {
        for each (FontFamily ^ family in FontFamily::Families) {
            if (String::Equals(family->Name, name, StringComparison::OrdinalIgnoreCase)) {
                return name;
            }
        }
        return nullptr;
    }
    static bool checked_;
    static String ^ family_;
    static Collections::Generic::Dictionary<String ^, Font ^> ^ cache_ =
        gcnew Collections::Generic::Dictionary<String ^, Font ^>();
};
// Draws one icon (a code like 0xE77B) centred in `box`.
inline void DrawIcon(Graphics ^ g, int code, float size, Rectangle box, Color colour) {
    Font ^ font = IconFont::Get(size);
    if (font == nullptr || code == 0) {
        return;
    }
    TextRenderer::DrawText(g, gcnew String((wchar_t)code, 1), font, box, colour,
                           TextFormatFlags::HorizontalCenter | TextFormatFlags::VerticalCenter |
                               TextFormatFlags::NoPadding | TextFormatFlags::NoPrefix);
}

// ---- text -------------------------------------------------------------

// std::string (UTF-8) <-> System::String
inline String ^ S(const std::string& text) {
    if (text.empty()) {
        return String::Empty;
    }
    array<Byte> ^ bytes = gcnew array<Byte>((int)text.size());
    Runtime::InteropServices::Marshal::Copy(IntPtr((void*)text.data()), bytes, 0, (int)text.size());
    return System::Text::Encoding::UTF8->GetString(bytes);
}
inline std::string N(String ^ text) {
    if (String::IsNullOrEmpty(text)) {
        return "";
    }
    array<Byte> ^ bytes = System::Text::Encoding::UTF8->GetBytes(text);
    pin_ptr<Byte> p = &bytes[0];
    return std::string(reinterpret_cast<const char*>(p), bytes->Length);
}
inline String ^ Credits(double value) { return value.ToString("0.0"); }
inline String ^ OrDash(const std::string& text) {
    return text.empty() ? "-" : S(text);
}
inline String ^ Initials(const std::string& first, const std::string& last) {
    String ^ a = first.empty() ? "" : S(first)->Substring(0, 1);
    String ^ b = last.empty() ? "" : S(last)->Substring(0, 1);
    return (a + b)->ToUpper();
}
// "YYYY-MM-DD HH:MM" -> "Today, 07:45" / "Yesterday, 18:31" / "2 Dec, 14:10"
inline String ^ When(const std::string& when) {
    DateTime at;
    if (!DateTime::TryParseExact(S(when), "yyyy-MM-dd HH:mm",
                                 Globalization::CultureInfo::InvariantCulture,
                                 Globalization::DateTimeStyles::None, at)) {
        return S(when);
    }
    String ^ time = at.ToString("HH:mm");
    if (at.Date == DateTime::Today) {
        return "Today, " + time;
    }
    if (at.Date == DateTime::Today.AddDays(-1)) {
        return "Yesterday, " + time;
    }
    return at.ToString("d MMM", Globalization::CultureInfo::InvariantCulture) + ", " + time;
}
inline String ^ Greeting() {
    int hour = DateTime::Now.Hour;
    return hour < 12 ? "Good morning" : (hour < 17 ? "Good afternoon" : "Good evening");
}

// ---- grey hint text inside an empty text box ----------------------------

ref class Native abstract sealed {
public:
    [Runtime::InteropServices::DllImport(
        "user32.dll", CharSet = Runtime::InteropServices::CharSet::Unicode)] static IntPtr
    SendMessage(IntPtr window, int message, IntPtr wParam, String ^ lParam);
    // Dark title bar (Windows 10 2004 and later, Windows 11).
    [Runtime::InteropServices::DllImport("dwmapi.dll")] static int
    DwmSetWindowAttribute(IntPtr window, int attribute, int* value, int size);
    // Dark scroll bars.
    [Runtime::InteropServices::DllImport(
        "uxtheme.dll", CharSet = Runtime::InteropServices::CharSet::Unicode)] static int
    SetWindowTheme(IntPtr window, String ^ appName, String ^ idList);
};
inline void SetCue(TextBox ^ box, String ^ text) {
    const int EM_SETCUEBANNER = 0x1501;
    Native::SendMessage(box->Handle, EM_SETCUEBANNER, IntPtr(1), text);
}

// ---- message boxes (drawn by Windows, so they keep Windows colours) ----

inline void Info(IWin32Window ^ owner, String ^ text) {
    MessageBox::Show(owner, text, "Atlas UARMS", MessageBoxButtons::OK,
                     MessageBoxIcon::Information);
}
inline void Warn(IWin32Window ^ owner, String ^ text) {
    MessageBox::Show(owner, text, "Atlas UARMS", MessageBoxButtons::OK, MessageBoxIcon::Warning);
}
inline bool Ask(IWin32Window ^ owner, String ^ text) {
    return MessageBox::Show(owner, text, "Atlas UARMS", MessageBoxButtons::YesNo,
                            MessageBoxIcon::Question) == DialogResult::Yes;
}

// Catches our errors around a button's work and shows them in a message
// box, like the console's attempt(). Use: UI_TRY { ... } UI_CATCH(this)
#define UI_TRY try
#define UI_CATCH(owner)                                                                            \
    catch (const uarms::UarmsException& e) {                                                       \
        Ui::Warn(owner, Ui::S(e.what()));                                                          \
    }                                                                                              \
    catch (const std::exception& e) {                                                              \
        Ui::Warn(owner, "Unexpected error: " + Ui::S(e.what()));                                   \
    }                                                                                              \
    catch (System::Exception ^ e) {                                                          \
        Ui::Warn(owner, "Unexpected error: " + e->Message);                                        \
    }

// ---- drawing ------------------------------------------------------------

inline GraphicsPath ^ Rounded(RectangleF r, float radius) {
    GraphicsPath ^ path = gcnew GraphicsPath();
    float d = Math::Min(radius * 2, Math::Min(r.Width, r.Height));
    if (d <= 0) {
        path->AddRectangle(r);
        return path;
    }
    path->AddArc(r.X, r.Y, d, d, 180, 90);
    path->AddArc(r.Right - d, r.Y, d, d, 270, 90);
    path->AddArc(r.Right - d, r.Bottom - d, d, d, 0, 90);
    path->AddArc(r.X, r.Bottom - d, d, d, 90, 90);
    path->CloseFigure();
    return path;
}
inline Color ParentBack(Control ^ c) {
    return c->Parent != nullptr ? c->Parent->BackColor : Bg();
}
inline void Dot(Graphics ^ g, Color color, float x, float y, float size) {
    g->SmoothingMode = SmoothingMode::AntiAlias;
    SolidBrush brush(color);
    g->FillEllipse(% brush, x, y, size, size);
}

// Shrinks a label's font step by step until the text fits, then "...".
inline void FitText(Label ^ label, int maxWidth) {
    label->AutoSize = false;
    label->Width = maxWidth;
    float size = label->Font->Size;
    float minimum = Math::Max(8.0f, size * 0.7f);
    while (TextRenderer::MeasureText(label->Text, label->Font).Width > maxWidth && size > minimum) {
        size -= 0.5f;
        label->Font = Fonts::Get(size, label->Font->Style);
    }
    label->AutoEllipsis = true;
    label->Height = TextRenderer::MeasureText("Ag", label->Font).Height + 2;
}

// ---- a short note that fades (only for "it worked" messages) -----------

// Shows at the bottom of a window for about 3 seconds and does not take the
// focus, so nobody has to click OK. Errors and questions still use message
// boxes, because they need attention (Nielsen 1: visibility of system status).
ref class ToastForm : Form {
public:
    ToastForm(Form ^ over, String ^ text) : text_(text) {
        SetStyle(ControlStyles::AllPaintingInWmPaint | ControlStyles::OptimizedDoubleBuffer |
                     ControlStyles::UserPaint,
                 true);
        FormBorderStyle = Windows::Forms::FormBorderStyle::None;
        StartPosition = FormStartPosition::Manual;
        ShowInTaskbar = false;
        BackColor = ToastBack();
        Font = B(9.75f);
        int width = TextRenderer::MeasureText(text, Font).Width + 64;
        ClientSize = Drawing::Size(width, 40);
        Region = gcnew Drawing::Region(Rounded(RectangleF(0, 0, (float)width, 40.0f), 12));
        Rectangle area = over->RectangleToScreen(over->ClientRectangle);
        Location = Point(area.Left + (area.Width - width) / 2, area.Bottom - 40 - 70);
        wait_ = gcnew Windows::Forms::Timer();
        wait_->Interval = 2700;
        wait_->Tick += gcnew EventHandler(this, &ToastForm::StartFade);
        fade_ = gcnew Windows::Forms::Timer();
        fade_->Interval = 30;
        fade_->Tick += gcnew EventHandler(this, &ToastForm::FadeStep);
        wait_->Start();
    }

protected:
    property bool ShowWithoutActivation {
        virtual bool get() override { return true; }
    }
    virtual void OnPaint(PaintEventArgs ^ e) override {
        Graphics ^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;
        SolidBrush circle(ToastTick());
        g->FillEllipse(% circle, 12, 10, 20, 20);
        Pen tick(Rgb(0xFFFFFF), 2.0f);
        g->DrawLines(% tick, gcnew array<PointF>{PointF(17.0f, 20.2f), PointF(20.4f, 23.4f),
                                                 PointF(26.6f, 16.6f)});
        TextRenderer::DrawText(g, text_, Font, Rectangle(42, 0, ClientSize.Width - 50, 40),
                               ToastText(),
                               TextFormatFlags::Left | TextFormatFlags::VerticalCenter |
                                   TextFormatFlags::NoPrefix);
    }
    virtual void OnFormClosed(FormClosedEventArgs ^ e) override {
        wait_->Stop();
        fade_->Stop();
        Form::OnFormClosed(e);
    }

private:
    void StartFade(Object ^, EventArgs ^) {
        wait_->Stop();
        fade_->Start();
    }
    void FadeStep(Object ^, EventArgs ^) {
        Opacity = Opacity - 0.1;
        if (Opacity <= 0.05) {
            fade_->Stop();
            Close();
        }
    }

    String ^ text_;
    Windows::Forms::Timer ^ wait_;
    Windows::Forms::Timer ^ fade_;
};

// "Student saved" and friends: a toast at the bottom of `over`.
inline void Toast(Form ^ over, String ^ text) {
    if (over == nullptr || !over->Visible) {
        MessageBox::Show(text, "Atlas UARMS", MessageBoxButtons::OK, MessageBoxIcon::Information);
        return;
    }
    (gcnew ToastForm(over, text))->Show(over);
}
// For a dialog that closes straight after: the toast shows on the window
// underneath. With no window underneath, it falls back to a message box.
inline void ToastUnder(Form ^ dialog, String ^ text) {
    Form ^ under = dialog->Owner;
    if (under == nullptr) {
        for each (Form ^ f in Application::OpenForms) {
            if (f != dialog && f->Visible && dynamic_cast<ToastForm ^>(f) == nullptr) {
                under = f; // the last one opened before the dialog
            }
        }
    }
    if (under == nullptr) {
        Info(dialog, text);
        return;
    }
    Toast(under, text);
}

// ---- controls -----------------------------------------------------------

public
enum class Kind { Primary, Secondary, Danger, Wide, Small };

// Rounded button. Primary = ink, Secondary = outline, Danger = red outline,
// Wide = the big Sign in button with an arrow, Small = a compact outline.
ref class RoundButton : Button {
public:
    RoundButton(String ^ text, Kind kind) : kind_(kind) {
        SetStyle(ControlStyles::UserPaint | ControlStyles::AllPaintingInWmPaint |
                     ControlStyles::OptimizedDoubleBuffer | ControlStyles::ResizeRedraw,
                 true);
        Text = text;
        FlatStyle = Windows::Forms::FlatStyle::Flat;
        FlatAppearance->BorderSize = 0;
        Cursor = Cursors::Hand;
        Font = kind == Kind::Small ? B(9) : (kind == Kind::Wide ? B(10.5f) : B(9.75f));
        Height = kind == Kind::Small ? 28 : (kind == Kind::Wide ? 44 : 36);
        Width = TextRenderer::MeasureText(text, Font).Width + (kind == Kind::Small ? 26 : 38);
    }

protected:
    virtual void OnMouseEnter(EventArgs ^ e) override {
        hover_ = true;
        Invalidate();
        Button::OnMouseEnter(e);
    }
    virtual void OnMouseLeave(EventArgs ^ e) override {
        hover_ = false;
        Invalidate();
        Button::OnMouseLeave(e);
    }
    virtual void OnEnabledChanged(EventArgs ^ e) override {
        Invalidate();
        Button::OnEnabledChanged(e);
    }
    virtual void OnPaint(PaintEventArgs ^ e) override {
        Graphics ^ g = e->Graphics;
        g->Clear(ParentBack(this));
        g->SmoothingMode = SmoothingMode::AntiAlias;
        RectangleF r(0.5f, 0.5f, (float)Width - 1.5f, (float)Height - 1.5f);
        GraphicsPath ^ path = Rounded(r, r.Height / 2);
        Color text = Ink();
        bool filled = kind_ == Kind::Primary || kind_ == Kind::Wide;
        if (filled) {
            Color fill = !Enabled ? HoverLine() : (hover_ ? AccentHover() : Accent());
            SolidBrush brush(fill);
            g->FillPath(% brush, path);
            text = Enabled ? AccentText() : Surface();
        } else {
            Color border = kind_ == Kind::Danger ? DangerLine() : (hover_ ? HoverLine() : Line());
            if (hover_ && Enabled) {
                SolidBrush brush(kind_ == Kind::Danger ? DangerHover() : White());
                g->FillPath(% brush, path);
            }
            Pen pen(border);
            g->DrawPath(% pen, path);
            text = kind_ == Kind::Danger ? Error() : Ink();
            if (!Enabled) {
                text = HoverLine();
            }
        }
        if (Focused && ShowFocusCues) {
            // Keyboard focus (WCAG 2.4.7): a solid 2 px ring, in the text
            // colour inside a filled button, in the main colour round the rest.
            if (filled) {
                Pen focus(AccentText(), 2.0f);
                g->DrawPath(% focus, Rounded(RectangleF(3.5f, 3.5f, (float)Width - 8, (float)Height - 8),
                                             ((float)Height - 8) / 2));
            } else {
                Pen focus(FocusRing(), 2.0f);
                g->DrawPath(% focus, Rounded(RectangleF(1.5f, 1.5f, (float)Width - 3.5f, (float)Height - 3.5f),
                                             ((float)Height - 3.5f) / 2));
            }
        }
        if (kind_ == Kind::Wide) {
            Rectangle inner(20, 0, Width - 40, Height);
            TextRenderer::DrawText(g, Text, Font, inner, text,
                                   TextFormatFlags::Left | TextFormatFlags::VerticalCenter);
            TextRenderer::DrawText(g, gcnew String(L"\x2192"), Font, inner, text,
                                   TextFormatFlags::Right | TextFormatFlags::VerticalCenter);
        } else {
            TextRenderer::DrawText(g, Text, Font, ClientRectangle, text,
                                   TextFormatFlags::HorizontalCenter |
                                       TextFormatFlags::VerticalCenter);
        }
    }

private:
    Kind kind_;
    bool hover_ = false;
};

// The round Appearance button: a circle, half filled (light and dark).
ref class LookButton : RoundButton {
public:
    LookButton() : RoundButton("", Kind::Secondary) {
        Width = 36;
        AccessibleName = "Appearance";
    }

protected:
    virtual void OnPaint(PaintEventArgs ^ e) override {
        RoundButton::OnPaint(e);
        Graphics ^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;
        float x = (Width - 15) / 2.0f, y = (Height - 15) / 2.0f;
        SolidBrush fill(Ink());
        g->FillPie(% fill, x, y, 15.0f, 15.0f, 90.0f, 180.0f); // the left half
        Pen pen(Ink(), 1.5f);
        g->DrawEllipse(% pen, x, y, 15.0f, 15.0f);
    }
};

// A link-style button ("Quit", "Change your password").
ref class LinkButton : Label {
public:
    LinkButton(String ^ text) {
        Text = text;
        Font = Fonts::Get(9.75f, FontStyle::Bold | FontStyle::Underline);
        ForeColor = LinkText();
        AutoSize = true;
        Cursor = Cursors::Hand;
    }
};

// Rounded panel with a border: cards, panels, the grid frame.
ref class Card : Panel {
public:
    Card() : fill_(Surface()), border_(Line()), radius_(14) { Init(); }
    Card(Color fill, Color border, int radius) : fill_(fill), border_(border), radius_(radius) {
        Init();
    }
    void Init() {
        SetStyle(ControlStyles::AllPaintingInWmPaint | ControlStyles::OptimizedDoubleBuffer |
                     ControlStyles::ResizeRedraw | ControlStyles::UserPaint,
                 true);
        BackColor = fill_;
    }
    property Color Fill {
        Color get() { return fill_; }
        void set(Color value) {
            fill_ = value;
            BackColor = value;
            Invalidate();
        }
    }
    property Color Border {
        Color get() { return border_; }
        void set(Color value) {
            border_ = value;
            Invalidate();
        }
    }

protected:
    virtual void OnPaintBackground(PaintEventArgs ^ e) override {
        Graphics ^ g = e->Graphics;
        g->Clear(ParentBack(this));
        g->SmoothingMode = SmoothingMode::AntiAlias;
        RectangleF r(0.5f, 0.5f, (float)Width - 1.5f, (float)Height - 1.5f);
        GraphicsPath ^ path = Rounded(r, (float)radius_);
        SolidBrush brush(fill_);
        g->FillPath(% brush, path);
        Pen pen(border_);
        g->DrawPath(% pen, path);
    }

private:
    Color fill_;
    Color border_;
    int radius_;
};

// A clickable tile: title, a muted line, and an optional "Soon" chip.
// Stat style: a small heading, a big number and a muted line.
ref class Tile : Control {
public:
    Tile(String ^ title, String ^ sub, bool soon)
        : title_(title), sub_(sub), soon_(soon) {
        SetStyle(ControlStyles::AllPaintingInWmPaint | ControlStyles::OptimizedDoubleBuffer |
                     ControlStyles::ResizeRedraw | ControlStyles::UserPaint |
                     ControlStyles::Selectable,
                 true);
        Cursor = Cursors::Hand;
        TabStop = true;
    }
    // A summary number: kicker over a big number.
    static Tile ^ Stat(String ^ kicker, String ^ number, String ^ sub) {
        Tile ^ t = gcnew Tile(kicker, sub, false);
        t->number_ = number;
        return t;
    }
    property String ^ Number {
        void set(String ^ value) {
            number_ = value;
            Invalidate();
        }
    }
    // A grey icon before the title (a code in the Windows icon font).
    property int Glyph {
        void set(int value) {
            glyph_ = value;
            Invalidate();
        }
    }

protected:
    virtual void OnMouseEnter(EventArgs ^ e) override {
        hover_ = true;
        Invalidate();
        Control::OnMouseEnter(e);
    }
    virtual void OnMouseLeave(EventArgs ^ e) override {
        hover_ = false;
        Invalidate();
        Control::OnMouseLeave(e);
    }
    virtual void OnKeyDown(KeyEventArgs ^ e) override {
        if (e->KeyCode == Keys::Enter || e->KeyCode == Keys::Space) {
            OnClick(EventArgs::Empty);
        }
        Control::OnKeyDown(e);
    }
    virtual void OnGotFocus(EventArgs ^ e) override {
        Invalidate();
        Control::OnGotFocus(e);
    }
    virtual void OnLostFocus(EventArgs ^ e) override {
        Invalidate();
        Control::OnLostFocus(e);
    }
    virtual void OnPaint(PaintEventArgs ^ e) override {
        Graphics ^ g = e->Graphics;
        g->Clear(ParentBack(this));
        g->SmoothingMode = SmoothingMode::AntiAlias;
        RectangleF r(0.5f, 0.5f, (float)Width - 1.5f, (float)Height - 1.5f);
        GraphicsPath ^ path = Rounded(r, 14);
        bool keyboard = Focused && ShowFocusCues;
        bool lit = hover_ || keyboard;
        SolidBrush fill(lit ? White() : Surface());
        g->FillPath(% fill, path);
        if (keyboard) {
            // Keyboard focus (WCAG 2.4.7): a solid 2 px outline.
            Pen focus(FocusRing(), 2.0f);
            g->DrawPath(% focus, Rounded(RectangleF(1.5f, 1.5f, (float)Width - 3.5f, (float)Height - 3.5f), 13));
        } else {
            Pen pen(lit ? HoverLine() : Line());
            g->DrawPath(% pen, path);
        }

        int right = soon_ ? Width - 60 : Width - 14;
        if (number_ != nullptr) {
            TextRenderer::DrawText(g, title_->ToUpper(), B(8.25f), Point(16, 12), Muted());
            Drawing::Font ^ big = number_->Length > 9 ? B(15) : B(21);
            TextRenderer::DrawText(g, number_, big, Point(14, 28), Ink());
            TextRenderer::DrawText(g, sub_, F(9), Rectangle(16, Height - 26, Width - 28, 18),
                                   Muted(), TextFormatFlags::EndEllipsis);
        } else {
            int x = 14;
            if (glyph_ != 0 && IconFont::Get(9.75f) != nullptr) {
                // Grey on purpose: colour is kept for status (one job per colour).
                SolidBrush chip(Line2());
                g->FillPath(% chip, Rounded(RectangleF(14.0f, 11.0f, 22.0f, 22.0f), 6));
                DrawIcon(g, glyph_, 9.75f, Rectangle(14, 11, 22, 22), Muted());
                x = 44;
            }
            TextRenderer::DrawText(g, title_, B(10.5f), Rectangle(x, 11, right - x, 22), Ink(),
                                   TextFormatFlags::EndEllipsis | TextFormatFlags::VerticalCenter);
            TextRenderer::DrawText(g, sub_, F(9), Rectangle(14, 33, Width - 28, 18), Muted(),
                                   TextFormatFlags::EndEllipsis);
        }
        if (soon_) {
            Rectangle chip(Width - 54, 10, 44, 18);
            SolidBrush chipFill(Soft());
            g->FillPath(% chipFill, Rounded(RectangleF((float)chip.X, (float)chip.Y,
                                                       (float)chip.Width, (float)chip.Height),
                                            9));
            TextRenderer::DrawText(g, "Soon", B(7.9f), chip, Muted(),
                                   TextFormatFlags::HorizontalCenter |
                                       TextFormatFlags::VerticalCenter);
        }
    }

private:
    String ^ title_;
    String ^ sub_;
    String ^ number_;
    bool soon_;
    bool hover_ = false;
    int glyph_ = 0;
};

// A small pill: "Soon", "00012030", "Active".
ref class Chip : Control {
public:
    Chip(String ^ text, Color fill, Color fore) : fill_(fill) {
        SetStyle(ControlStyles::AllPaintingInWmPaint | ControlStyles::OptimizedDoubleBuffer |
                     ControlStyles::UserPaint,
                 true);
        Text = text;
        ForeColor = fore;
        Font = B(8.6f);
        Size = Drawing::Size(TextRenderer::MeasureText(text, Font).Width + 16, 20);
    }

protected:
    virtual void OnPaint(PaintEventArgs ^ e) override {
        Graphics ^ g = e->Graphics;
        g->Clear(ParentBack(this));
        g->SmoothingMode = SmoothingMode::AntiAlias;
        SolidBrush brush(fill_);
        g->FillPath(% brush, Rounded(RectangleF(0, 0, (float)Width - 1, (float)Height - 1), 10));
        TextRenderer::DrawText(g, Text, Font, ClientRectangle, ForeColor,
                               TextFormatFlags::HorizontalCenter | TextFormatFlags::VerticalCenter);
    }

private:
    Color fill_;
};

// One line of a dashboard feed: a dot, the text, and when.
ref class FeedItem {
public:
    FeedItem(Color dot, String ^ text, String ^ when)
        : Dot(dot), Text(text), When(when) {}
    Color Dot;
    String ^ Text;
    String ^ When;
};

// The dotted timeline used for Latest activity and Your recent sign-ins.
ref class Feed : Control {
public:
    Feed() {
        SetStyle(ControlStyles::AllPaintingInWmPaint | ControlStyles::OptimizedDoubleBuffer |
                     ControlStyles::ResizeRedraw | ControlStyles::UserPaint,
                 true);
        items_ = gcnew Collections::Generic::List<FeedItem ^>();
        Height = 24;
    }
    void Add(Color dot, String ^ text, String ^ when) {
        items_->Add(gcnew FeedItem(dot, text, when));
        Height = Math::Max(24, items_->Count * 40);
        Invalidate();
    }
    property int Count {
        int get() { return items_->Count; }
    }

protected:
    virtual void OnPaint(PaintEventArgs ^ e) override {
        Graphics ^ g = e->Graphics;
        g->Clear(ParentBack(this));
        if (items_->Count == 0) {
            TextRenderer::DrawText(g, "Nothing yet.", F(9.4f), Point(0, 2), Muted());
            return;
        }
        Pen line(Line());
        g->DrawLine(% line, 4, 4, 4, Height - 4);
        int y = 0;
        for each (FeedItem ^ item in items_) {
            Ui::Dot(g, item->Dot, 0, (float)y + 5, 9);
            TextRenderer::DrawText(g, item->Text, F(9.4f), Rectangle(18, y, Width - 18, 18), Ink(),
                                   TextFormatFlags::EndEllipsis);
            TextRenderer::DrawText(g, item->When, F(8.6f), Point(18, y + 18), Muted());
            y += 40;
        }
    }

private:
    Collections::Generic::List<FeedItem ^> ^ items_;
};

// Round avatar with initials.
ref class Avatar : Control {
public:
    Avatar(String ^ initials) {
        SetStyle(ControlStyles::AllPaintingInWmPaint | ControlStyles::OptimizedDoubleBuffer |
                     ControlStyles::UserPaint,
                 true);
        Text = initials;
        Size = Drawing::Size(56, 56);
    }

protected:
    virtual void OnPaint(PaintEventArgs ^ e) override {
        Graphics ^ g = e->Graphics;
        g->Clear(ParentBack(this));
        g->SmoothingMode = SmoothingMode::AntiAlias;
        SolidBrush brush(Accent());
        g->FillEllipse(% brush, 0, 0, Width - 1, Height - 1);
        TextRenderer::DrawText(g, Text, B(15), ClientRectangle, AccentText(),
                               TextFormatFlags::HorizontalCenter | TextFormatFlags::VerticalCenter);
    }
};

// The three dots under a new-password box: 8+ characters, letter and
// number, boxes match. They fill in as you type.
ref class PasswordRules : Control {
public:
    PasswordRules(TextBox ^ first, TextBox ^ second) : first_(first), second_(second) {
        SetStyle(ControlStyles::AllPaintingInWmPaint | ControlStyles::OptimizedDoubleBuffer |
                     ControlStyles::UserPaint,
                 true);
        Size = Drawing::Size(400, 20);
        first->TextChanged += gcnew EventHandler(this, &PasswordRules::Changed);
        second->TextChanged += gcnew EventHandler(this, &PasswordRules::Changed);
    }
    bool LongEnough() { return first_->Text->Length >= 8; }
    bool Mixed() {
        bool letter = false, digit = false;
        for each (Char c in first_->Text) {
            letter = letter || Char::IsLetter(c);
            digit = digit || Char::IsDigit(c);
        }
        return letter && digit;
    }
    bool Same() { return first_->Text->Length > 0 && first_->Text == second_->Text; }
    // The message to show, or nullptr when the passwords are fine.
    String ^ Problem() {
        if (!LongEnough() || !Mixed()) {
            return "A password needs at least 8 characters, with a letter and a number.";
        }
        if (!Same()) {
            return "The two new passwords are different.";
        }
        return nullptr;
    }

protected:
    virtual void OnPaint(PaintEventArgs ^ e) override {
        Graphics ^ g = e->Graphics;
        g->Clear(ParentBack(this));
        int x = DrawRule(g, 0, "8+ characters", LongEnough());
        x = DrawRule(g, x + 18, "letter and number", Mixed());
        DrawRule(g, x + 18, "boxes match", Same());
    }

private:
    int DrawRule(Graphics ^ g, int x, String ^ text, bool ok) {
        g->SmoothingMode = SmoothingMode::AntiAlias;
        if (ok) {
            Ui::Dot(g, Accent(), (float)x, 5, 9);
        } else {
            Pen pen(HoverLine(), 1.5f);
            g->DrawEllipse(% pen, (float)x + 0.75f, 5.75f, 7.5f, 7.5f);
        }
        TextRenderer::DrawText(g, text, F(9), Point(x + 14, 1), ok ? Ink() : Muted());
        return x + 14 + TextRenderer::MeasureText(text, F(9)).Width;
    }
    void Changed(Object ^, EventArgs ^) { Invalidate(); }

    TextBox ^ first_;
    TextBox ^ second_;
};

// ---- building screens -----------------------------------------------------

// Places controls top to bottom in a column, the way every screen in the
// prototype is laid out.
ref class Column {
public:
    Column(Control ^ parent, int x, int y, int width)
        : parent_(parent), X(x), Y(y), Width(width) {}

    int X;
    int Y;
    int Width;

    Label ^ Kicker(String ^ text) { return Text(text->ToUpper(), B(8.25f), Muted(), 18); }
    Label ^ Title(String ^ text) {
        Label ^ l = Text(text, B(19.5f), Ink(), 38);
        FitText(l, Width);
        return l;
    }
    Label ^ SmallTitle(String ^ text) {
        Label ^ l = Text(text, B(16.5f), Ink(), 32);
        FitText(l, Width);
        return l;
    }
    Label ^ Lead(String ^ text) {
        Label ^ l = gcnew Label();
        l->Text = text;
        l->Font = F(9.75f);
        l->ForeColor = Muted();
        l->Location = Point(X, Y);
        l->MaximumSize = Size(Width, 0);
        l->AutoSize = true;
        parent_->Controls->Add(l);
        Y += l->PreferredHeight + 6;
        return l;
    }
    Label ^ Text(String ^ text, Font ^ font, Color colour, int advance) {
        Label ^ l = gcnew Label();
        l->Text = text;
        l->Font = font;
        l->ForeColor = colour;
        l->AutoSize = true;
        l->Location = Point(X, Y);
        parent_->Controls->Add(l);
        Y += advance;
        return l;
    }
    Label ^ FieldLabel(String ^ text, String ^ hint, int x) {
        Label ^ l = gcnew Label();
        l->Text = text + (hint != nullptr ? " " + hint : "");
        l->Font = B(9);
        l->AutoSize = true;
        l->Location = Point(x, Y + 10);
        parent_->Controls->Add(l);
        return l;
    }
    // A label above a text box. width 0 = the whole column.
    TextBox ^ Field(String ^ label, String ^ value) {
        return FieldAt(label, nullptr, value, X, Width, true);
    }
    TextBox ^ FieldAt(String ^ label, String ^ hint, String ^ value, int x, int width,
            bool advance) {
        FieldLabel(label, hint, x);
        TextBox ^ box = gcnew TextBox();
        box->BorderStyle = BorderStyle::FixedSingle;
        box->Font = F(10);
        box->Location = Point(x, Y + 30);
        box->Width = width;
        box->Text = value;
        parent_->Controls->Add(box);
        if (advance) {
            Y += 30 + box->Height + 2;
        }
        return box;
    }
    ComboBox ^ ChoiceAt(String ^ label, String ^ hint, array<String ^> ^ options, int x,
             int width, bool advance) {
        FieldLabel(label, hint, x);
        ComboBox ^ box = gcnew ComboBox();
        box->DropDownStyle = ComboBoxStyle::DropDownList;
        box->FlatStyle = FlatStyle::Flat;
        box->Font = F(10);
        box->Location = Point(x, Y + 30);
        box->Width = width;
        if (options != nullptr) {
            box->Items->AddRange(options);
            if (options->Length > 0) {
                box->SelectedIndex = 0;
            }
        }
        parent_->Controls->Add(box);
        if (advance) {
            Y += 30 + box->Height + 2;
        }
        return box;
    }
    // The red error line under a form.
    Label ^ ErrorLine() {
        Label ^ l = gcnew Label();
        l->Font = B(9.4f);
        l->ForeColor = Error();
        l->Location = Point(X, Y + 10);
        l->Size = Size(Width, 36);
        parent_->Controls->Add(l);
        Y += 46;
        return l;
    }
    void Gap(int pixels) { Y += pixels; }

private:
    Control ^ parent_;
};

// Same look for every table: a borderless grid inside a rounded frame.
inline DataGridView ^ MakeGrid() {
    DataGridView ^ grid = gcnew DataGridView();
    grid->BackgroundColor = White();
    grid->BorderStyle = BorderStyle::None;
    grid->CellBorderStyle = DataGridViewCellBorderStyle::SingleHorizontal;
    grid->GridColor = Line2();
    grid->EnableHeadersVisualStyles = false;
    grid->ColumnHeadersBorderStyle = DataGridViewHeaderBorderStyle::None;
    grid->ColumnHeadersDefaultCellStyle->BackColor = Surface();
    grid->ColumnHeadersDefaultCellStyle->ForeColor = Muted();
    grid->ColumnHeadersDefaultCellStyle->SelectionBackColor = Surface();
    grid->ColumnHeadersDefaultCellStyle->Font = B(9.4f);
    grid->ColumnHeadersDefaultCellStyle->Padding = Padding(6, 0, 0, 0);
    grid->ColumnHeadersHeight = 36;
    grid->ColumnHeadersHeightSizeMode = DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
    grid->DefaultCellStyle->Font = F(9.75f);
    grid->DefaultCellStyle->BackColor = White();
    grid->DefaultCellStyle->ForeColor = Ink();
    grid->DefaultCellStyle->SelectionBackColor = SelectedRow(); // the main colour, light
    grid->DefaultCellStyle->SelectionForeColor = Ink();
    grid->DefaultCellStyle->Padding = Padding(6, 0, 0, 0);
    grid->RowTemplate->Height = 34;
    grid->RowHeadersVisible = false;
    grid->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
    grid->MultiSelect = false;
    grid->ReadOnly = true;
    grid->AllowUserToAddRows = false;
    grid->AllowUserToDeleteRows = false;
    grid->AllowUserToResizeRows = false;
    grid->AllowUserToOrderColumns = false;
    grid->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
    grid->ShowCellToolTips = true;
    grid->StandardTab = true;
    return grid;
}
inline void Columns(DataGridView ^ grid, array<String ^> ^ names,
                    array<int> ^ weights) {
    grid->Columns->Clear();
    for (int i = 0; i < names->Length; ++i) {
        DataGridViewTextBoxColumn ^ c = gcnew DataGridViewTextBoxColumn();
        c->HeaderText = names[i];
        c->FillWeight = (float)weights[i];
        c->SortMode = DataGridViewColumnSortMode::NotSortable;
        grid->Columns->Add(c);
    }
}
// Puts a grid in a rounded white frame and returns the frame.
inline Card ^ Framed(DataGridView ^ grid) {
    Card ^ frame = gcnew Card(White(), Line(), 14);
    frame->Padding = Padding(1, 6, 1, 6);
    grid->Dock = DockStyle::Fill;
    frame->Controls->Add(grid);
    return frame;
}
// Greys out the muted cells of a row (usernames, "No login", deactivated).
inline void MuteCell(DataGridViewRow ^ row, int column) {
    row->Cells[column]->Style->ForeColor = Muted();
}

// ---- status pills -------------------------------------------------------

// One job per colour: green good, amber soon, red a problem, grey the rest.
// The word is always written in the pill, so it still works without colour
// (WCAG 1.4.1).
public
enum class Pill { Good, Soon, Problem, Plain };
inline Pill PillFor(String ^ text) {
    String ^ t = text->ToLower();
    if (String::Equals(t, "active") || t->StartsWith("has login") || String::Equals(t, "graded") ||
        String::Equals(t, "paid up") || String::Equals(t, "in credit") ||
        String::Equals(t, "payment")) {
        return Pill::Good;
    }
    if (t->StartsWith("locked")) {
        return Pill::Problem;
    }
    if (t->StartsWith("must") || String::Equals(t, "not graded") || String::Equals(t, "owes")) {
        return Pill::Soon;
    }
    return Pill::Plain;
}
inline Drawing::Font ^ PillFont() { return B(8.25f); }
inline int PillWidth(String ^ text) {
    return TextRenderer::MeasureText(text, PillFont(), Drawing::Size(2000, 40),
                                     TextFormatFlags::NoPadding)
               .Width +
           20;
}
// Paints a pill: left edge at x, centred on centreY, at most maxWidth wide.
// onGrey: the row is selected, so a grey pill goes one shade darker.
inline void PaintPill(Graphics ^ g, int x, int centreY, int maxWidth, String ^ text,
                      bool onGrey) {
    Color back = PlainBack(onGrey);
    Color fore = PlainText(onGrey);
    Pill kind = PillFor(text);
    if (kind == Pill::Good) {
        back = GreenSoft();
        fore = GreenText();
    } else if (kind == Pill::Soon) {
        back = SoonBack();
        fore = SoonText();
    } else if (kind == Pill::Problem) {
        back = ProblemBack();
        fore = ProblemText();
    }
    int w = Math::Min(PillWidth(text), maxWidth);
    const int h = 20;
    SmoothingMode old = g->SmoothingMode;
    g->SmoothingMode = SmoothingMode::AntiAlias;
    SolidBrush brush(back);
    g->FillPath(% brush, Rounded(RectangleF((float)x, (float)(centreY - h / 2), (float)w,
                                            (float)h),
                                 h / 2.0f));
    g->SmoothingMode = old;
    TextRenderer::DrawText(g, text, PillFont(), Rectangle(x + 10, centreY - h / 2, w - 20, h),
                           fore,
                           TextFormatFlags::Left | TextFormatFlags::VerticalCenter |
                               TextFormatFlags::NoPadding | TextFormatFlags::NoPrefix |
                               TextFormatFlags::SingleLine | TextFormatFlags::EndEllipsis);
}
// Draws one column of a grid as pills (the Status or Login column).
ref class PillColumn {
public:
    PillColumn(DataGridView ^ grid, int column) : column_(column) {
        grid->CellPainting +=
            gcnew DataGridViewCellPaintingEventHandler(this, &PillColumn::PaintCell);
    }

private:
    void PaintCell(Object ^, DataGridViewCellPaintingEventArgs ^ e) {
        if (e->RowIndex < 0 || e->ColumnIndex != column_ || e->Value == nullptr) {
            return;
        }
        bool selected = (e->State & DataGridViewElementStates::Selected) ==
                        DataGridViewElementStates::Selected;
        e->PaintBackground(e->ClipBounds, selected);
        Rectangle cell = e->CellBounds;
        PaintPill(e->Graphics, cell.X + 8, cell.Y + cell.Height / 2, cell.Width - 14,
                  e->Value->ToString(), selected);
        e->Handled = true;
    }
    int column_;
};
inline void UsePills(DataGridView ^ grid, int column) { gcnew PillColumn(grid, column); }

// ---- dark mode for the parts Windows draws --------------------------------

// Dark title bar (attribute 20; 19 on older Windows 10). Ignored where
// Windows does not support it.
inline void TitleBar(Form ^ form) {
    try {
        int dark = IsDark() ? 1 : 0;
        if (Native::DwmSetWindowAttribute(form->Handle, 20, &dark, 4) != 0) {
            Native::DwmSetWindowAttribute(form->Handle, 19, &dark, 4);
        }
    } catch (Exception ^) {
        // old Windows: the title bar stays as it is
    }
}
// Windows repaints a title bar on its own time; a 1 pixel nudge makes it
// show the new colour now.
inline void RepaintTitleBar(Form ^ form) {
    if (form->Visible && form->WindowState == FormWindowState::Normal) {
        form->Width += 1;
        form->Width -= 1;
    }
}
// Text boxes and drop-downs are drawn by Windows, so they get the theme's
// colours here, once a window has all its controls. In Dark, scroll bars
// get the dark Windows style too.
inline void ThemeInputs(Control ^ parent) {
    for each (Control ^ c in parent->Controls) {
        TextBoxBase ^ box = dynamic_cast<TextBoxBase ^>(c);
        if (box != nullptr) {
            box->BackColor = box->ReadOnly && box->BackColor != White() ? Surface() : White();
            box->ForeColor = Ink();
        } else if (dynamic_cast<ComboBox ^>(c) != nullptr) {
            c->BackColor = White();
            c->ForeColor = Ink();
        }
        if (IsDark() && (dynamic_cast<ScrollBar ^>(c) != nullptr ||
                         dynamic_cast<ScrollableControl ^>(c) != nullptr ||
                         dynamic_cast<ListBox ^>(c) != nullptr)) {
            try {
                Native::SetWindowTheme(c->Handle, "DarkMode_Explorer", nullptr);
            } catch (Exception ^) {
                // older Windows: light scroll bars
            }
        }
        ThemeInputs(c);
    }
}

// ---- the base of every window -------------------------------------------

// Holds the services and the logged-in session, and sets the common look.
ref class AppForm : Form {
public:
    AppForm(uarms::data::AppServices* app, uarms::Session* session, String ^ title, int width,
            int height, bool mainWindow)
        : app_(app), session_(session) {
        Text = title;
        ClientSize = Drawing::Size(width, height);
        BackColor = Bg();
        ForeColor = Ink();
        Font = F(9.75f);
        KeyPreview = true;
        if (mainWindow) {
            StartPosition = FormStartPosition::CenterScreen;
            FormBorderStyle = Windows::Forms::FormBorderStyle::Sizable;
            MinimumSize = Drawing::Size(width * 3 / 4, height * 3 / 4);
        } else {
            StartPosition = FormStartPosition::CenterParent;
            FormBorderStyle = Windows::Forms::FormBorderStyle::FixedDialog;
            MaximizeBox = false;
            MinimizeBox = false;
            ShowInTaskbar = false;
        }
    }

protected:
    virtual void OnHandleCreated(EventArgs ^ e) override {
        Form::OnHandleCreated(e);
        TitleBar(this);
    }
    virtual void OnLoad(EventArgs ^ e) override {
        ThemeInputs(this);
        Form::OnLoad(e);
    }
    // Esc closes a dialog, like the prototype.
    virtual void OnKeyDown(KeyEventArgs ^ e) override {
        if (e->KeyCode == Keys::Escape &&
            FormBorderStyle == Windows::Forms::FormBorderStyle::FixedDialog) {
            DialogResult = Windows::Forms::DialogResult::Cancel;
            Close();
            return;
        }
        Form::OnKeyDown(e);
    }

    // The button row at the bottom right of a dialog. Returns the x where
    // the next button to the left should end.
    int BarRight() { return ClientSize.Width - 30; }
    RoundButton ^ BarButton(String ^ text, Kind kind, int % right, EventHandler ^ click) {
        RoundButton ^ b = gcnew RoundButton(text, kind);
        b->Location = Point(right - b->Width, ClientSize.Height - 20 - b->Height);
        b->Anchor = AnchorStyles::Bottom | AnchorStyles::Right;
        if (click != nullptr) {
            b->Click += click;
        }
        Controls->Add(b);
        right -= b->Width + 8;
        return b;
    }

    uarms::data::AppServices* app_;
    uarms::Session* session_;
};

} // namespace Ui
