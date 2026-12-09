
#include "EffectBrowser.h"
#include "../Theme/SonicCoreTheme.h"

EffectBrowser::EffectBrowser()
{
    const std::array<juce::String, categoryCount> categories
    {
        "Dynamics",
        "Drive",
        "Distortion",
        "Amp",
        "Cab / IR",
        "EQ",
        "Modulation",
        "Delay",
        "Reverb"
    };

    for (int i = 0; i < categoryCount; ++i)
    {
        auto& button = categoryButtons[static_cast<size_t>(i)];

        button.setButtonText(categories[static_cast<size_t>(i)]);
        button.setClickingTogglesState(true);
        button.setRadioGroupId(1001);

        button.setColour(
            juce::TextButton::buttonColourId,
            SonicCoreTheme::surface
        );

        button.setColour(
            juce::TextButton::buttonOnColourId,
            SonicCoreTheme::accent
        );

        button.setColour(
            juce::TextButton::textColourOffId,
            SonicCoreTheme::text
        );

        button.setColour(
            juce::TextButton::textColourOnId,
            SonicCoreTheme::background
        );

        button.onClick = [this, i]()
        {
            selectedCategory = i;
            repaint();
        };

        addAndMakeVisible(button);
    }

    categoryButtons[0].setToggleState(
        true,
        juce::dontSendNotification
    );
}

void EffectBrowser::paint(juce::Graphics& g)
{
    g.fillAll(SonicCoreTheme::panel);

    g.setColour(SonicCoreTheme::text);

    g.drawText(
        "EFFECTS",
        16,
        12,
        getWidth() - 32,
        28,
        juce::Justification::centredLeft
    );

    g.setColour(SonicCoreTheme::border);

    g.drawHorizontalLine(
        48,
        12.0f,
        static_cast<float>(getWidth() - 12)
    );
}

void EffectBrowser::resized()
{
    const int margin = 12;
    const int buttonHeight = 36;
    const int spacing = 7;

    int y = 58;

    for (auto& button : categoryButtons)
    {
        button.setBounds(
            margin,
            y,
            getWidth() - (margin * 2),
            buttonHeight
        );

        y += buttonHeight + spacing;
    }
}
