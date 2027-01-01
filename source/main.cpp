#include <switch.h>

#include <borealis.hpp>
#include <filesystem>
#include <json.hpp>

#include "constants.hpp"
#include "current_cfw.hpp"
#include "fs.hpp"
#include "main_frame.hpp"
#include "warning_page.hpp"

namespace i18n = brls::i18n;
using namespace i18n::literals;

//TimeServiceType __nx_time_service_type = TimeServiceType_System;

CFW CurrentCfw::running_cfw;

int main(int argc, char* argv[])
{
    // Init the app
    if (!brls::Application::init(APP_TITLE)) {
        brls::Logger::error("Unable to init Borealis application");
        return EXIT_FAILURE;
    }

    // Apply Phantom Store custom dark & electric blue theme
    brls::Theme* theme = brls::Application::getTheme();
    if (theme) {
        theme->backgroundColor[0] = 13.0f / 255.0f;
        theme->backgroundColor[1] = 17.0f / 255.0f;
        theme->backgroundColor[2] = 28.0f / 255.0f;
        theme->backgroundColorRGB = nvgRGB(13, 17, 28);
        theme->sidebarColor = nvgRGB(18, 24, 40);
        theme->dialogColor = nvgRGB(18, 24, 40);

        // High-contrast crisp white & light-blue text (works in both Switch Light & Dark mode)
        theme->textColor = nvgRGB(255, 255, 255);
        theme->descriptionColor = nvgRGB(190, 215, 245);
        theme->notificationTextColor = nvgRGB(255, 255, 255);
        theme->buttonPrimaryEnabledTextColor = nvgRGB(255, 255, 255);
        theme->buttonBorderedTextColor = nvgRGB(0, 195, 255);
        theme->dialogButtonColor = nvgRGB(0, 195, 255);

        theme->highlightColor1 = nvgRGB(0, 174, 255);
        theme->highlightColor2 = nvgRGB(37, 99, 235);
        theme->highlightBackgroundColor = nvgRGB(22, 34, 58);
        theme->activeTabColor = nvgRGB(0, 174, 255);
        theme->headerRectangleColor = nvgRGB(0, 174, 255);
        theme->separatorColor = nvgRGB(30, 64, 120);
        theme->sidebarSeparatorColor = nvgRGB(30, 64, 120);
        theme->listItemSeparatorColor = nvgRGB(30, 64, 120);
        theme->listItemValueColor = nvgRGB(0, 174, 255);
        theme->spinnerBarColor = nvgRGB(0, 174, 255);
        theme->buttonPrimaryEnabledBackgroundColor = nvgRGB(0, 140, 255);
        theme->buttonBorderedBorderColor = nvgRGB(0, 174, 255);
    }

    nlohmann::ordered_json languageFile = fs::parseJsonFile(LANGUAGE_JSON);
    if (languageFile.find("language") != languageFile.end())
        i18n::loadTranslations(languageFile["language"]);
    else
        i18n::loadTranslations();

        //appletInitializeGamePlayRecording();

        // Setup verbose logging on PC
#ifndef __SWITCH__
    brls::Logger::setLogLevel(brls::LogLevel::DEBUG);
#endif

    setsysInitialize();
    plInitialize(PlServiceType_User);
    nsInitialize();
    socketInitializeDefault();
    nxlinkStdio();
    pmdmntInitialize();
    pminfoInitialize();
    splInitialize();
    romfsInit();

    CurrentCfw::running_cfw = CurrentCfw::getCFW();

    fs::createTree(CONFIG_PATH);

    brls::Logger::setLogLevel(brls::LogLevel::DEBUG);
    brls::Logger::debug("Start");

    if (std::filesystem::exists(HIDDEN_AIO_FILE)) {
        brls::Application::pushView(new MainFrame());
    }
    else {
        brls::Application::pushView(new WarningPage("menus/main/launch_warning"_i18n));
    }

    while (brls::Application::mainLoop())
        ;

    romfsExit();
    splExit();
    pminfoExit();
    pmdmntExit();
    socketExit();
    nsExit();
    setsysExit();
    plExit();
    return EXIT_SUCCESS;
}
