// Atlas UARMS: the Windows Forms app.
// Start -> (first-time setup) -> Sign in -> (choose a new password) ->
// the dashboard for your role. Log out goes back to Sign in; closing the
// dashboard window ends the app.

#include "forms/Dashboards.h"
#include "forms/common/FirstRunForm.h"
#include "forms/common/LoginForm.h"

using namespace System;
using namespace System::Windows::Forms;

namespace {

// Builds the services from db.ini. Shows a message and returns nullptr if
// MySQL cannot be reached.
uarms::data::AppServices* Connect() {
    try {
        uarms::data::AppServices* app =
            new uarms::data::AppServices(uarms::data::Config::loadDefault());
        app->database().connect();
        return app;
    } catch (const std::exception& e) {
        MessageBox::Show(
            "Atlas UARMS cannot reach the database.\n\n" + Ui::S(e.what()) +
                "\n\nCheck that MySQL is running and that db.ini (next to db.example.ini) has "
                "your password.",
            "Atlas UARMS", MessageBoxButtons::OK, MessageBoxIcon::Error);
        return nullptr;
    }
}

Forms::DashboardForm ^ DashboardFor(uarms::data::AppServices* app, uarms::Session* session) {
    switch (session->role) {
    case uarms::Role::Admin:
        return gcnew Forms::AdminDashboard(app, session);
    case uarms::Role::Faculty:
        return gcnew Forms::FacultyDashboard(app, session);
    default:
        return gcnew Forms::StudentDashboard(app, session);
    }
}

} // namespace

// Native main so the C runtime starts first (mainCRTStartup); the linker
// makes this thread STA, which Windows Forms needs.
int main() {
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);
    Ui::LoadLook(); // Light, Dark or Match Windows, saved by Appearance

    uarms::data::AppServices* app = Connect();
    if (app == nullptr) {
        return 1;
    }

    String ^ username = String::Empty;
    try {
        if (app->people().needsFirstAdmin()) {
            Forms::FirstRunForm ^ setup = gcnew Forms::FirstRunForm(app);
            if (setup->ShowDialog() != DialogResult::OK) {
                delete app;
                return 0;
            }
            username = setup->CreatedUsername;
        }

        while (true) {
            uarms::Session session;
            Ui::UseLook(Ui::Look::Mode, Ui::Look::Main); // Match Windows: ask Windows again
            Forms::LoginForm ^ login = gcnew Forms::LoginForm(app, &session, username);
            if (login->ShowDialog() != DialogResult::OK) {
                break;
            }
            username = login->Username;

            if (session.mustChangePassword) {
                Forms::ChangePasswordForm ^ forced =
                    gcnew Forms::ChangePasswordForm(app, &session, true);
                if (forced->ShowDialog() != DialogResult::OK) {
                    app->auth().logout(session);
                    continue; // back to Sign in
                }
            }

            Forms::DashboardForm ^ dashboard = DashboardFor(app, &session);
            Application::Run(dashboard);
            app->auth().logout(session);
            if (!dashboard->LogoutRequested) {
                break; // the window was closed: the app ends
            }
        }
    } catch (const std::exception& e) {
        MessageBox::Show("Atlas UARMS stopped because of an error:\n\n" + Ui::S(e.what()),
                         "Atlas UARMS", MessageBoxButtons::OK, MessageBoxIcon::Error);
    }
    delete app;
    return 0;
}
