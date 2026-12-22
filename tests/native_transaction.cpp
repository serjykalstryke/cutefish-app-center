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
    isolatePreferences("native_transaction");

    const bool fail =
        argc > 1 && std::string(argv[1]) == "--fail";

    const auto fixture =
        std::filesystem::absolute("work/transaction-fixture");

    std::filesystem::create_directories(fixture);

    for (auto file : {
        "complete", "fail", "apply.json",
        "example-browser.installed",
        "example-editor.installed"
    })
        std::filesystem::remove(fixture / file);

    if (fail)
        std::ofstream(fixture / "fail").close();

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

    auto search = [&]
    {
        auto* field = findView<ui::SearchField>(
            window.contentView(), [](auto*) { return true; });

        assert(field);
        field->setText("example");
        field->onAccepted();
    };

    search();

    base::Timer poll(&app.loop());
    int stage = 0;
    int ticks = 0;

    poll.onTimeout = [&]
    {
        if (++ticks > 350)
        {
            std::cerr << "Transaction test timeout at stage "
                      << stage << "\n";
            std::cerr << "Window count: "
                      << app.windows().size() << "\n";

            for (auto* current : app.windows())
            {
                std::cerr << "===== WINDOW LABELS =====\n";
                dumpLabels(current->contentView());
            }

            app.quit(1);
            return;
        }

        window.grab();
        auto* root = window.contentView();

        switch (stage)
        {
        case 0:
            if (text(root, "Install"))
            {
                click(window, text(root, "Install"));
                stage = 1;
            }
            break;

        case 1:
            for (auto* dialog : app.windows())
            {
                if (dialog != &window &&
                    text(dialog->contentView(), "Cancel") &&
                    text(dialog->contentView(), "Install"))
                {
                    click(*dialog,
                          text(dialog->contentView(), "Install"));
                    stage = 2;
                    break;
                }
            }
            break;

        case 2:
            if (text(root, "Downloading Snap"))
            {
                assert(std::filesystem::exists(
                    fixture / "apply.json"));

                window.onCloseRequested();

                assert(text(root, "Downloading Snap"));
                assert(app.windows().size() == 1);

                click(window, text(root, "Installed"));
                stage = 3;
            }
            break;

        case 3:
            if (text(root, "Downloading Snap") &&
                text(root, "Applications"))
            {
                click(window, text(root, "Catalog"));
                stage = 4;
            }
            break;

        case 4:
            if (text(root, "Explore categories"))
            {
                assert(text(root, "Downloading Snap"));
                search();
                stage = 5;
            }
            break;

        case 5:
            if (auto* row = findView<AppRow>(
                root, [](auto* row)
                {
                    return text(row, "Example Editor") != nullptr;
                }))
            {
                assert(text(root, "Downloading Snap"));
                click(window, row);
                stage = 6;
            }
            break;

        case 6:
            if (text(root, "Identifier  example-editor") &&
                text(root, "Install"))
            {
                auto* install = findView<ui::View>(
                    root, [](auto* view)
                    {
                        return !view->isEnabled() &&
                               text(view, "Install") != nullptr;
                    });

                assert(install &&
                       "Install must be disabled during a transaction");
                assert(text(root, "Downloading Snap"));

                std::ofstream(fixture / "complete").close();
                stage = 7;
            }
            break;

        case 7:
            if (!text(root, "Downloading Snap"))
            {
                for (auto* dialog : app.windows())
                {
                    if (dialog == &window)
                        continue;

                    auto* content = dialog->contentView();

                    const auto expected = fail
                        ? "Simulated Snap failure."
                        : "Installation complete.";

                    if (!text(content, expected))
                        continue;

                    auto* dismiss = text(content, "Close");

                    if (!dismiss)
                        dismiss = text(content, "OK");

                    if (!dismiss)
                        dismiss = text(content, "Dismiss");

                    if (dismiss)
                    {
                        click(*dialog, dismiss);
                        stage = 8;
                        break;
                    }
                }
            }
            break;

        case 8:
            if (app.windows().size() == 1)
            {
                assert(std::filesystem::exists(
                    fixture / "example-browser.installed") == !fail);

                if (fail)
                {
                    search();
                    stage = 10;
                }
                else
                {
                    click(window, text(root, "Installed"));
                    stage = 9;
                }
            }
            break;

        case 10:
            if (text(root, "Install"))
            {
                auto* disabled = findView<ui::View>(
                    root, [](auto* view)
                    {
                        return !view->isEnabled() &&
                               text(view, "Install") != nullptr;
                    });

                assert(!disabled);
                assert(!text(root, "Downloading Snap"));

                std::cout
                    << "Snap failure recovery and control restoration passed.\n";

                app.quit();
            }
            break;

        case 9:
            if (text(root, "Example Browser"))
            {
                assert(!text(root, "Downloading Snap"));

                std::cout
                    << "Snap progress, concurrent navigation, "
                    << "mutation protection and inventory refresh passed.\n";

                app.quit();
            }
            break;
        }
    };

    poll.start(80ms);
    return app.run();
}
