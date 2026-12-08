
#include "MainComponent.h"

MainComponent::MainComponent()
{
    titleLabel.setText("SONICCORE", juce::dontSendNotification);
    titleLabel.setFont(juce::Font(36.0f, juce::Font::bold));
    titleLabel.setJustificationType(juce::Justification::centred);

    subtitleLabel.setText(
        "Open-Source Digital Guitar Processing Platform",
        juce::dontSendNotification
    );

    subtitleLabel.setFont(juce::Font(15.0f));
    subtitleLabel.setJustificationType(juce::Justification::centred);

    addAndMakeVisible(titleLabel);
    addAndMakeVisible(subtitleLabel);

    setSize(900, 600);
}

void MainComponent::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(18, 20, 25));

    g.setColour(juce::Colour(55, 130, 220));
    g.fillRoundedRectangle(
        getWidth() / 2.0f - 45.0f,
        220.0f,
        90.0f,
        4.0f,
        2.0f
    );
}

void MainComponent::resized()
{
    titleLabel.setBounds(50, 240, getWidth() - 100, 55);
    subtitleLabel.setBounds(50, 305, getWidth() - 100, 35);
}
