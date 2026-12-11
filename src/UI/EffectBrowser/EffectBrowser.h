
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

        std::function<void(const juce::String&)> onEffectSelected;

    private:
        static constexpr int categoryCount = 12;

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
    juce::Viewport effectsViewport;


    std::array<std::vector<juce::String>, categoryCount> effects
    {{
        // Dynamics
        {
            "Noise Gate",
            "Compressor",
            "Smart Gate",
            "Limiter",
            "Expander"
        },

        // Drive
        {
            "Boost",
            "Overdrive",
            "TS9",
            "Klon",
            "Blues Drive",
            "Tape Boost",
            "Preamp Drive",
            "Treble Booster",
            "Bass Driver",
            "B7k"
        },

        // Distortion / Fuzz
        {
            "DS-1",
            "RAT",
            "Big Muff",
            "Fuzz Face"
        },

        // Amp
        {
            "Capture (NAM/AM)",
            "Clean Amp",
            "Brit Amp",
            "Hi-Gain Amp"
        },

        // Cab / IR
        {
            "Cab IR",
            "TWD 1x8",
            "Viblux 1x12",
            "Voks 1x12",
            "TWD 2x12",
            "Double 2x12",
            "Star 2x12",
            "Jazz 2x12",
            "BritGN 2x12",
            "BritGN 4x12",
            "Bog 4x12",
            "Dizzy 4x12",
            "Halen 4x12",
            "Sol 4x12",
            "Dual 4x12",
            "Bass 4x10"
        },

        // EQ
        {
            "EQ",
            "Hum Filter",
            "Graphic EQ",
            "Bass EQ"
        },

        // Modulation
        {
            "A-Chorus",
            "B-Chorus",
            "Crystal Chorus",
            "Whirlcho",
            "Fullchor",
            "Flanger",
            "Jet",
            "Flangerr ST",
            "Flanser",
            "Phaser",
            "Phaser M",
            "BBD Phaser",
            "Phaser ST",
            "Vibe",
            "Tremolo",
            "Sine Trem",
            "Bias Trem",
            "Vibrato",
            "Lofi Vibrato",
            "Vibrato ST"
        },

        // Pitch
        {
            "Doubler",
            "Pitch Shifter Pro",
            "Whammy",
            "Octave",
            "Detune"
        },

        // Delay
        {
            "Delay",
            "Ping-Pong Delay",
            "Dual Delay",
            "Reverse Delay",
            "Vintage Delay",
            "Pure",
            "Slap",
            "Warm",
            "Mag",
            "Tube",
            "Analog",
            "Sweep",
            "Echo",
            "Shiny",
            "Dark",
            "Float",
            "Damage",
            "Flash",
            "Shake",
            "Glost",
            "Flutter"
        },

        // Reverb
        {
            "Hall",
            "Shimmer",
            "Room",
            "Plate",
            "Spring",
            "Cloud",
            "Drip Spring",
            "Air",
            "Church",
            "Plate 1",
            "Plate 2",
            "Light",
            "Ocean",
            "Dream"
        },

        // Wah / Filter
        {
            "Envelope Filter",
            "Obi Wah",
            "Touch Wah",
            "Auto Wah",
            "C-Wah"
        },

        // Acoustic / Utility
        {
            "AC G Simulation",
            "Rotary"
        }
    }};


    int selectedCategory = 0;

    void updateEffectList();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(EffectBrowser)
};
