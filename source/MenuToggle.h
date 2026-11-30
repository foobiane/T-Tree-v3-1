#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

class MenuToggle : public juce::Button {
public:
    MenuToggle(const std::string& text, const std::function<void()>& onClick, bool startToggled = false);

    virtual void paintButton(juce::Graphics&, bool, bool);
private:
    bool toggled = false;
    std::string text;

    static unsigned long long id;
};