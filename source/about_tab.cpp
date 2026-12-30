#include "about_tab.hpp"

#include "confirm_page.hpp"
#include "constants.hpp"
#include "utils.hpp"
#include "worker_page.hpp"

namespace i18n = brls::i18n;
using namespace i18n::literals;

AboutTab::AboutTab(const std::string& tag)
{
    // Subtitle
    brls::Label* subTitle = new brls::Label(
        brls::LabelStyle::REGULAR,
        "menus/about/title"_i18n,
        true);
    subTitle->setHorizontalAlign(NVG_ALIGN_CENTER);
    this->addView(subTitle);

    // Copyright
    brls::Label* copyright = new brls::Label(
        brls::LabelStyle::DESCRIPTION,
        "menus/about/copyright"_i18n + "\n© 2027 Michael Fonseca",
        true);
    copyright->setHorizontalAlign(NVG_ALIGN_CENTER);
    this->addView(copyright);

    // Update PHX Updater button
    std::string updateLabel = !tag.empty() ? fmt::format("menus/tools/update_app"_i18n, tag) : fmt::format("menus/tools/update_app"_i18n, APP_VERSION);
    brls::ListItem* updateApp = new brls::ListItem(updateLabel);
    std::string text("menus/tools/dl_app"_i18n + std::string(APP_URL));
    updateApp->getClickEvent()->subscribe([text](brls::View* view) {
        brls::StagedAppletFrame* stagedFrame = new brls::StagedAppletFrame();
        stagedFrame->setTitle("menus/common/updating"_i18n);
        stagedFrame->addStage(
            new ConfirmPage(stagedFrame, text));
        stagedFrame->addStage(
            new WorkerPage(stagedFrame, "menus/common/downloading"_i18n, []() { util::downloadArchive(APP_URL, contentType::app); }));
        stagedFrame->addStage(
            new WorkerPage(stagedFrame, "menus/common/extracting"_i18n, []() { util::extractArchive(contentType::app); }));
        stagedFrame->addStage(
            new ConfirmPage_AppUpdate(stagedFrame, "menus/common/all_done"_i18n));
        brls::Application::pushView(stagedFrame);
    });
    updateApp->setHeight(LISTITEM_HEIGHT);
    this->addView(updateApp);

    // Links
    this->addView(new brls::Header("menus/about/disclaimers_title"_i18n));
    brls::Label* links = new brls::Label(
        brls::LabelStyle::SMALL,
        "menus/about/disclaimers"_i18n + "\n" + "menus/about/donate"_i18n,
        true);
    this->addView(links);
}
