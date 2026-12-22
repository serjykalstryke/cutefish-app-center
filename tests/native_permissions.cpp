#define main cutefish_app_center_program_main
#include "../src/main.cpp"
#undef main

#include "preferences_fixture.h"
#include <cassert>
#include <fstream>
#include <ui/test_input.h>

template<class T>
static T* findView(ui::View* root, std::function<bool(T*)> match)
{
    if (auto* view = dynamic_cast<T*>(root); view && match(view))
        return view;

    for (auto& child : root->children())
        if (auto* view = findView<T>(child.get(), match))
            return view;

    return nullptr;
}

static ui::Label* text(ui::View* root, const std::string& value)
{
    return findView<ui::Label>(
        root, [&](auto* label) { return label->text() == value; });
}

static void click(ui::Window& window, ui::View* view)
{
    assert(view);
    window.grab();

    ui::TestInput::click(window, view->mapToWindow({
        view->geometry().width / 2,
        view->geometry().height / 2
    }));
}

static void dumpLabels(ui::View* root)
{
    if (auto* label = dynamic_cast<ui::Label*>(root))
        std::cerr << "Label: " << label->text() << "\n";

    for (auto& child : root->children())
        dumpLabels(child.get());
}

int main(int argc, char** argv)
{
    isolatePreferences("native_permissions");

    const auto fixture =
        std::filesystem::absolute("work/permissions-fixture");

    std::filesystem::create_directories(fixture);

    for (auto file : {
        "camera.disabled",
        "permission-denied",
        "permission-request.json"
    })
        std::filesystem::remove(fixture / file);

    std::ofstream(fixture / "example-browser.installed").close();

    const auto backend =
        (std::filesystem::path(__FILE__).parent_path()
         / "transaction_fixture.py").string();

    setenv("CUTEFISH_APP_CENTER_BACKEND", backend.c_str(), 1);
    setenv("APP_CENTER_TRANSACTION_FIXTURE_DIR", fixture.c_str(), 1);

    ui::Application app(
        argc, argv, ui::Application::Platform::Headless);

    AppCenter center(app, false);
    center.show();

    auto& window = center.window();
    window.grab();

    auto* search = findView<ui::SearchField>(
        window.contentView(), [](auto*) { return true; });

    assert(search);
    search->setText("example");
    search->onAccepted();

    base::Timer poll(&app.loop());
    int stage = 0;
    int ticks = 0;

    poll.onTimeout = [&]
    {
        if (++ticks > 350)
        {
            std::cerr << "Permission test timeout at stage "
                      << stage << "\n";

            for (auto* current : app.windows())
                dumpLabels(current->contentView());

            app.quit(1);
            return;
        }

        auto* root = window.contentView();

        ui::Window* dialog = nullptr;
        ui::Switch* camera = nullptr;

        for (auto* current : app.windows())
        {
            if (current == &window)
                continue;

            if (!text(current->contentView(),
                      "Application permissions"))
                continue;

            dialog = current;

            camera = findView<ui::Switch>(
                current->contentView(), [](auto* control)
                {
                    return control->text() == "Camera";
                });

            break;
        }

        switch (stage)
        {
        case 0:
            if (auto* manage = text(root, "Manage Permissions…"))
            {
                click(window, manage);
                stage = 1;
            }
            else if (auto* row = findView<AppRow>(
                root, [](auto* row)
                {
                    return text(row, "Example Browser") != nullptr;
                }))
            {
                click(window, row);
                stage = 10;
            }
            break;

        case 10:
            if (auto* manage = text(root, "Manage Permissions…"))
            {
                click(window, manage);
                stage = 1;
            }
            break;

        case 1:
            if (camera)
            {
                assert(camera->isChecked());
                assert(camera->isEnabled());

                click(*dialog, camera);
                stage = 2;
            }
            break;

        case 2:
            if (camera &&
                text(dialog->contentView(), "Permission updated."))
            {
                assert(!camera->isChecked());
                assert(std::filesystem::exists(
                    fixture / "camera.disabled"));

                click(*dialog, text(dialog->contentView(), "Close"));
                stage = 3;
            }
            break;

        case 3:
            if (app.windows().size() == 1)
            {
                click(window, text(root, "Manage Permissions…"));
                stage = 4;
            }
            break;

        case 4:
            if (camera)
            {
                assert(!camera->isChecked());

                std::ofstream(
                    fixture / "permission-denied").close();

                click(*dialog, camera);
                stage = 5;
            }
            break;

        case 5:
            if (camera &&
                text(dialog->contentView(), "Authorization denied."))
            {
                assert(!camera->isChecked());
                assert(camera->isEnabled());
                assert(std::filesystem::exists(
                    fixture / "camera.disabled"));

                std::filesystem::remove(
                    fixture / "permission-denied");

                click(*dialog, camera);
                stage = 6;
            }
            break;

        case 6:
            if (camera &&
                text(dialog->contentView(), "Permission updated."))
            {
                assert(camera->isChecked());
                assert(!std::filesystem::exists(
                    fixture / "camera.disabled"));

                std::cout
                    << "Permission mutation, persistence and "
                    << "authorization recovery passed.\n";

                app.quit();
            }
            break;
        }
    };

    poll.start(80ms);
    return app.run();
}
