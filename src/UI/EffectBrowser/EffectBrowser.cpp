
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
        "Distortion / Fuzz",
        "Amp",
        "Cab / IR",
        "EQ",
        "Modulation",
        "Pitch",
        "Delay",
        "Reverb",
        "Wah / Filter",
        "Acoustic / Utility"
    };

    effectsViewport.setViewedComponent(&effectsPanel, false);
    effectsViewport.setScrollBarsShown(true, false);
    effectsViewport.setVisible(false);

    addAndMakeVisible(effectsViewport);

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

        button.onHover = [this]()
        {
            effectsViewport.setVisible(true);
            effectsViewport.toFront(false);
        };

        button.onClick = [this, i]()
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

        button->onClick = [this, effectName]()
        {
            if (onEffectSelected)
                onEffectSelected(effectName);

            setVisible(false);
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
    g.fillRoundedRectangle(
        8.0f, 58.0f, 204.0f,
        static_cast<float>(getHeight() - 70),
        8.0f
    );
}


void EffectBrowser::resized()
{
    const int margin = 12;
    const int buttonHeight = 34;
    const int spacing = 5;

    int y = 78;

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


    effectsViewport.setBounds(
        effectsX,
        effectsY,
        effectsWidth,
        getHeight() - effectsY - margin
    );

    const int contentWidth = effectsViewport.getMaximumVisibleWidth();
    const int visibleHeight = effectsViewport.getMaximumVisibleHeight();

    const int contentHeight = juce::jmax(
        visibleHeight,
        40 + effectButtons.size() * 46 + 12
    );

    effectsPanel.setSize(contentWidth, contentHeight);

    y = 40;

    for (auto* button : effectButtons)
    {
        button->setBounds(
            12,
            y,
            contentWidth - 24,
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
        effectsViewport.setVisible(false);
    }
}