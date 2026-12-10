
#pragma once

#include <JuceHeader.h>
#include <array>
#include <vector>
#include <functional>

class EffectBrowser : public juce::Component
{
    public:
        EffectBrowser();

        void paint(juce::Graphics& g) override;
        void resized() override;
        void mouseExit(const juce::MouseEvent& event) override;

    private:
        static constexpr int categoryCount = 9;

    class CategoryButton : public juce::TextButton
    {
    public:
        std::function<void()> onHover;

        void mouseEnter(const juce::MouseEvent& event) override
        {
            juce::TextButton::mouseEnter(event);

            if (onHover)
                onHover();
        }
    };

    class EffectsPanel : public juce::Component
    {
    public:
        void paint(juce::Graphics& g) override;
    };

    std::array<CategoryButton, categoryCount> categoryButtons;

    juce::OwnedArray<juce::TextButton> effectButtons;
    EffectsPanel effectsPanel;

    std::array<std::vector<juce::String>, categoryCount> effects
    {{
        { "Noise Gate", "Compressor", "Limiter", "Expander" },
        { "Overdrive", "Boost" },
        { "Distortion", "Fuzz" },
        { "Clean Amp", "Crunch Amp", "Lead Amp" },
        { "Cabinet", "IR Loader" },
        { "Parametric EQ", "Graphic EQ" },
        { "Chorus", "Flanger", "Phaser", "Tremolo" },
        { "Digital Delay", "Analog Delay" },
        { "Room Reverb", "Hall Reverb", "Spring Reverb" }
    }};

    int selectedCategory = 0;

    void updateEffectList();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(EffectBrowser)
};
