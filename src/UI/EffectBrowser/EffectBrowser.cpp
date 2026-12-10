
#include "EffectBrowser.h"
#include "../Theme/SonicCoreTheme.h"

void EffectBrowser::EffectsPanel::paint(juce::Graphics& g)
{
    g.fillAll(SonicCoreTheme::background);

    g.setColour(SonicCoreTheme::secondaryText);
    g.setFont(juce::Font(12.0f, juce::Font::bold));

    g.drawText(
        "AVAILABLE EFFECTS",
        12,
        8,
        getWidth() - 24,
        24,
        juce::Justification::centredLeft
    );
}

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

    effectsPanel.setVisible(false);
    addAndMakeVisible(effectsPanel);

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

        button.onHover = [this, i]()
        {
            selectedCategory = i;
            updateEffectList();

            effectsPanel.setVisible(true);
            effectsPanel.toFront(false);
        };

        addAndMakeVisible(button);
    }

    categoryButtons[0].setToggleState(
        true,
        juce::dontSendNotification
    );

    updateEffectList();
}

void EffectBrowser::updateEffectList()
{
    effectButtons.clear();

    for (const auto& effectName :
         effects[static_cast<size_t>(selectedCategory)])
    {
        auto* button = effectButtons.add(
            new juce::TextButton(effectName)
        );

        button->setColour(
            juce::TextButton::buttonColourId,
            SonicCoreTheme::surface
        );

        button->setColour(
            juce::TextButton::textColourOffId,
            SonicCoreTheme::text
        );

        button->onClick = [effectName]()
        {
            juce::Logger::writeToLog(
                "Selected effect: " + effectName
            );
        };

        effectsPanel.addAndMakeVisible(button);
    }

    resized();
    repaint();
}


void EffectBrowser::paint(juce::Graphics& g)
{
    g.fillAll(SonicCoreTheme::panel);

    // Main browser title
    g.setColour(SonicCoreTheme::text);
    g.setFont(juce::Font(16.0f, juce::Font::bold));
    g.drawText(
        "ADD EFFECT",
        16, 12, getWidth() - 32, 28,
        juce::Justification::centredLeft
    );

    // Header separator
    g.setColour(SonicCoreTheme::border);
    g.drawHorizontalLine(
        48, 12.0f, static_cast<float>(getWidth() - 12)
    );

    // Category panel
    g.setColour(SonicCoreTheme::background);
    g.fillRoundedRectangle(
        8.0f, 58.0f, 204.0f,
        static_cast<float>(getHeight() - 70),
        8.0f
    );
}


void EffectBrowser::resized()
{
    const int margin = 12;
    const int buttonHeight = 36;
    const int spacing = 7;

    int y = 90;

    for (auto& button : categoryButtons)
    {
        button.setBounds(
            margin,
            y,
            190,
            buttonHeight
        );

        y += buttonHeight + spacing;
    }

    const int effectsX = 222;
    const int effectsY = 72;
    const int effectsWidth = getWidth() - effectsX - margin;

    effectsPanel.setBounds(
        effectsX,
        effectsY,
        effectsWidth,
        getHeight() - effectsY - margin
    );

    y = 40;

    for (auto* button : effectButtons)
    {
        button->setBounds(
            12,
            y,
            effectsWidth - 24,
            38
        );

        y += 46;
    }
}

void EffectBrowser::mouseExit(const juce::MouseEvent& event)
{
    juce::Component::mouseExit(event);

    if (!isMouseOver(true))
    {
        effectsPanel.setVisible(false);
    }
}