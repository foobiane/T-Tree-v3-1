#include "DefaultMenu.h"

#include "PluginEditor.h"
#include "ConfigMenu.h"

DefaultMenu::DefaultMenu(PluginEditor& editor, ConfigMenu& configMenu) :
    editor(editor),
    configMenu(configMenu),
    scanButton(std::make_unique<MenuButton>("> Scan", [this](){ scanTask(); })),
    editConfigButton(std::make_unique<MenuButton>("> Edit Config", [this](){ editConfigTask(); }))
{
    addAndMakeVisible(*scanButton);
    addAndMakeVisible(*editConfigButton);

#ifdef RASPBERRY_PI
    launchPdButton = std::move(std::make_unique<MenuButton>("> Launch Pure Data", [this](){ 
        if (!pdProcess.isRunning()) {
            pdProcess.start("pd -pa -r 44100 -audiobuf 350 -blocksize 1024"); 
        }
    }));
    addAndMakeVisible(*launchPdButton);
#endif
}

void DefaultMenu::configureTask(const std::string& name) {
    std::shared_ptr<TStickInfo> info = tStickInfos[name];

    info->configButton->toggleActivated();
    info->configButton->setText("> Configuring " + info->name + "...");

    std::shared_ptr<PuaraAPI::SerialManager::ChangeConfigProgress> progress = std::make_shared<PuaraAPI::SerialManager::ChangeConfigProgress>();

    // Config progress watch thread
    juce::Thread::launch([this, info, progress](){
        std::unique_lock lk(progress->mtx);

        {
            juce::MessageManagerLock mmLock;
            info->configButton->setSubText("0%");
        }

        do {
            progress->cv.wait(lk);
            int progressPercentage = 100.0f * ((double) progress->numFieldsChanged / (double) progress->numFieldsTotal);

            {
                juce::MessageManagerLock mmLock;
                info->configButton->setSubText(std::to_string(progressPercentage) + "%");
            }
        }
        while (progress->numFieldsChanged < progress->numFieldsTotal);
    });

    // Main configuration thread
    juce::Thread::launch([this, info, progress](){
        // config menu has blank entries: refuse to configure
        if (!configMenu.isConfigSet()) {
            {
                juce::MessageManagerLock mmLock;
                info->configButton->setText("> Failed to config " + info->name + ": Config Not Set", juce::Colours::red);
                info->configButton->setSubText("");
                resized();
            }

            juce::Thread::sleep(3'000);

            {
                juce::MessageManagerLock mmLock;
                info->configButton->setText("> Configure " + info->name);
                info->configButton->toggleActivated();
                resized();
            }
        }
        else {
            info->isConfiguring = true;
            PuaraAPI::SerialManager::ChangeConfigResult res = PuaraAPI::SerialManager::changeConfig(info->port, configMenu.getConfig(), progress.get());

            {
                juce::MessageManagerLock mmLock;

                switch (res) {
                    case PuaraAPI::SerialManager::ChangeConfigResult::SUCCESS: {
                        info->configButton->setText("> Configured " + info->name + "!");

                        if (configMenu.getShouldIncrementPorts()) {
                            configMenu.incrementPort();
                        }

                        break;
                    }
                    case PuaraAPI::SerialManager::ChangeConfigResult::TIMEOUT: {
                        info->configButton->setText("> Failed to Configure " + info->name + ": Timeout", juce::Colours::red);
                        break;
                    }
                    case PuaraAPI::SerialManager::ChangeConfigResult::COMMAND_LENGTH_EXCEEDED: {
                        info->configButton->setText("> Failed to Configure " + info->name + ": Command Length Exceeded", juce::Colours::red);
                        break;
                    }
                }
                
                info->configButton->setSubText("");
                info->isConfiguring = false;
                resized();
            }

            juce::Thread::sleep(3'000);

            {
                juce::MessageManagerLock mmLock;
                tStickInfos.erase(info->name);
                resized();
            }
        }
    }); 
}

void DefaultMenu::scanTask() {
    scanButton->setText("> Scanning...");

    juce::Thread::launch([&](){
        std::vector<PuaraAPI::SerialManager::SerialPort> ports; 

        // Skipping ports that are already being configured
        std::vector<PuaraAPI::SerialManager::SerialPort> configuringPorts;
        for (auto& [k, v] : tStickInfos) {
            if (v->isConfiguring) {
                configuringPorts.push_back(v->port);
            }
        }

        PuaraAPI::SerialManager::scan(ports, configuringPorts);

        std::vector<std::string> names = PuaraAPI::SerialManager::sendCommandMultiple(ports, "whatareyou");

        for (size_t i = 0; i < names.size(); i++) {
            std::string& name = names[i];

            if (name != "ERROR" && !tStickInfos.contains(name)) {
                auto configButton = std::make_shared<MenuButton>("> Configure " + names[i], [this, name](){configureTask(name);});
                
                tStickInfos[name] = std::make_shared<TStickInfo>(
                    name,
                    ports[i],
                    false,
                    configButton
                );

                {
                    juce::MessageManagerLock mmLock;
                    addAndMakeVisible(*configButton);
                }
            }
        }

        {
            juce::MessageManagerLock mmLock;
            scanButton->setText("> Scan");
            resized();
        }
    });
}

void DefaultMenu::editConfigTask() {
    editor.setActiveMenu(configMenu);
}

void DefaultMenu::resized() {
    scanButton->setBounds(20, 20, getWidth() - 40, 50);
    editConfigButton->setBounds(20, 20 + 60, getWidth() - 40, 50);

    int i = 2;
    for (auto& [k, v] : tStickInfos) {
        v->configButton->setBounds(20, 20 + 60 * i, getWidth() - 40, 50);
        i++;
    }

#ifdef RASPBERRY_PI
    launchPdButton->setBounds(20, getHeight() - 70, getWidth() - 40, 50);
#endif
}

void DefaultMenu::paint(juce::Graphics& g) {
    // nothing
}