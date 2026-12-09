
#pragma once

#include <JuceHeader.h>

class SonicCoreTheme
{
public:
    static const juce::Colour background;
    static const juce::Colour panel;
    static const juce::Colour surface;
    static const juce::Colour accent;
    static const juce::Colour text;
    static const juce::Colour secondaryText;
    static const juce::Colour border;

    static void apply(juce::LookAndFeel_V4& lookAndFeel)
    {
        lookAndFeel.setColour(
            juce::ResizableWindow::backgroundColourId,
            background
        );

        lookAndFeel.setColour(
            juce::ListBox::backgroundColourId,
            background
        );

        lookAndFeel.setColour(
            juce::ListBox::outlineColourId,
            border
        );

        lookAndFeel.setColour(
            juce::TextButton::buttonColourId,
            surface
        );

        lookAndFeel.setColour(
            juce::TextButton::textColourOffId,
            text
        );

        lookAndFeel.setColour(
            juce::TextButton::textColourOnId,
            text
        );

        lookAndFeel.setColour(
            juce::Label::textColourId,
            text
        );

        lookAndFeel.setColour(
            juce::Slider::thumbColourId,
            accent
        );

        lookAndFeel.setColour(
            juce::Slider::trackColourId,
            accent
        );

        lookAndFeel.setColour(
            juce::Slider::backgroundColourId,
            surface
        );

        lookAndFeel.setColour(
            juce::ComboBox::backgroundColourId,
            surface
        );

        lookAndFeel.setColour(
            juce::ComboBox::textColourId,
            text
        );

        lookAndFeel.setColour(
            juce::ComboBox::arrowColourId,
            accent
        );

        lookAndFeel.setColour(
            juce::ProgressBar::backgroundColourId,
            surface
        );

        lookAndFeel.setColour(
            juce::ProgressBar::foregroundColourId,
            accent
        );

        lookAndFeel.setColour(
            juce::ScrollBar::thumbColourId,
            accent.withAlpha(0.65f)
        );
    }
};

inline const juce::Colour SonicCoreTheme::background =
    juce::Colour::fromRGB(18, 24, 32);

inline const juce::Colour SonicCoreTheme::panel =
    juce::Colour::fromRGB(32, 43, 54);

inline const juce::Colour SonicCoreTheme::surface =
    juce::Colour::fromRGB(38, 61, 73);

inline const juce::Colour SonicCoreTheme::accent =
    juce::Colour::fromRGB(57, 198, 216);

inline const juce::Colour SonicCoreTheme::text =
    juce::Colour::fromRGB(235, 242, 247);

inline const juce::Colour SonicCoreTheme::secondaryText =
    juce::Colour::fromRGB(155, 174, 187);

inline const juce::Colour SonicCoreTheme::border =
    juce::Colour::fromRGB(55, 75, 88);
