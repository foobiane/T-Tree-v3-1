#include "MenuToggle.h"

#include "Globals.h"

unsigned long long MenuToggle::id = 0;

MenuToggle::MenuToggle(const std::string& text, const std::function<void()>& onClick, bool startToggled):
    juce::Button("MenuToggle-" + std::to_string(id)),
    text(text),
    toggled(startToggled)
{
    this->onClick = [this, onClick](){
        toggled = !toggled;
        onClick();
    };
    id++;
}

void MenuToggle::paintButton(juce::Graphics& g, bool isHighlighted, bool isDown) {
    const float LINE_THICKNESS = 2.0f;
    float buttonLength = getHeight(); // square button with width = height

    g.fillAll(juce::Colours::black);
    
    // Rectangular border
    g.setColour(juce::Colours::white);
    g.drawRect(0.0f, 0.0f, buttonLength, buttonLength, LINE_THICKNESS);

    if (toggled) { // toggled down
        // draw "X"
        float margin = ((float) buttonLength) * 0.25f / 2.0f;

        juce::Path leftRightHalf;
        leftRightHalf.startNewSubPath(margin, margin);
        leftRightHalf.lineTo(buttonLength - margin, buttonLength - margin);

        juce::Path rightLeftHalf;
        rightLeftHalf.startNewSubPath(buttonLength - margin, margin);
        rightLeftHalf.lineTo(margin, buttonLength - margin);

        g.strokePath(leftRightHalf, juce::PathStrokeType(LINE_THICKNESS));
        g.strokePath(rightLeftHalf, juce::PathStrokeType(LINE_THICKNESS));
    }
    else { // toggled up
        // do nothing
    }

    g.setFont(APP_FONT);
    g.drawFittedText(text, juce::Rectangle<int>(buttonLength + 10, 10, getWidth() - (buttonLength + 20), getHeight() - 20), juce::Justification::centredLeft, 1);
}