
#pragma once

#include <JuceHeader.h>
#include <array>

class EffectBrowser : public juce::Component
{
public:
    EffectBrowser();

    void paint(juce::Graphics& g) override;
    void resized() override;

private:
    static constexpr int categoryCount = 9;

    std::array<juce::TextButton, categoryCount> categoryButtons;

    int selectedCategory = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(EffectBrowser)
};
