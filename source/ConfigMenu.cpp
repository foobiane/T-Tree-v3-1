#include "ConfigMenu.h"

#include "DefaultMenu.h"
#include "PluginEditor.h"

#include <filesystem>
#include <fstream>
#include <string>

namespace fs = std::filesystem;
using std::placeholders::_1;

ConfigMenu::ConfigMenu(PluginEditor& editor, DefaultMenu& defaultMenu) :
    editor(editor),
    defaultMenu(defaultMenu),
    incrementPortsToggle(std::make_unique<MenuToggle>(
        "Increment the port on successful config", 
        [this](){ shouldIncrementPorts = !shouldIncrementPorts; }, 
        true
    )),
    backButton(std::make_unique<MenuButton>("> Back", [this](){ backButtonTask(); }))
{
    fs::path binaryLocation = fs::current_path();
    std::cout << "Application path: " + binaryLocation.string() << std::endl;

    fs::path potentialDefaultJsonPath = binaryLocation.append("default.json");

    if (fs::exists(potentialDefaultJsonPath)) {
        std::ifstream defaultConfigStream(potentialDefaultJsonPath.string());
        config = json::parse(defaultConfigStream);
    }

    auto updateJson = [this](juce::TextEditor& e, const std::string& jsonKey, bool isNumber = false){
        if (isNumber) {
            config[jsonKey] = std::stoi(e.getText().toStdString());
        }
        else {
            config[jsonKey] = e.getText().toStdString();
        }
    };

    configTextEntries.push_back(std::make_unique<MenuTextEntry>(
        "SSID", std::bind(updateJson, _1, "wifiSSID"), "ssid", (config.contains("wifiSSID") ? config["wifiSSID"] : "")
    ));
    configTextEntries.push_back(std::make_unique<MenuTextEntry>(
        "Password", std::bind(updateJson, _1, "wifiPSK"), "password", (config.contains("wifiPSK") ? config["wifiPSK"] : "")
    ));
    configTextEntries.push_back(std::make_unique<MenuTextEntry>(
        "Destination IP", std::bind(updateJson, _1, "oscIP1"), "192.168.1.2", (config.contains("oscIP1") ? config["oscIP1"] : "")
    ));
    configTextEntries.push_back(std::make_unique<MenuTextEntry>(
        "Destination Port", std::bind(updateJson, _1, "oscPORT1", true), "8000", (config.contains("oscPORT1") ? std::to_string(config["oscPORT1"].get<unsigned>()) : "")
    ));

    for (auto& configTextEntry : configTextEntries) {
        addAndMakeVisible(*configTextEntry);
    }

    addAndMakeVisible(*incrementPortsToggle);
    addAndMakeVisible(*backButton);
}

void ConfigMenu::backButtonTask() {
    editor.setActiveMenu(defaultMenu);
}

void ConfigMenu::resized() {
    int i = 0;
    for (auto& configTextEntry : configTextEntries) {
        configTextEntry->setBounds(20, 20 + 60 * i, getWidth() - 40, 50);
        i++;
    }

    incrementPortsToggle->setBounds(20, 30 + 60 * configTextEntries.size(), getWidth() - 40, 30);
    backButton->setBounds(20, getHeight() - 70, getWidth() - 40, 50);
}

bool ConfigMenu::isConfigSet() {
    for (auto& configTextEntry : configTextEntries) {
        if (configTextEntry->getEntryText().empty()) {
            return false;
        }
    }

    return true;
}

void ConfigMenu::incrementPort() {
    int currentPort = std::stoi(configTextEntries[3]->getEntryText());
    configTextEntries[3]->setEntryText(std::to_string(currentPort++));
}