
#include "MainComponent.h"

MainComponent::MainComponent()
    : inputLevelBar(inputLevel)
{
    // Main title
    titleLabel.setText("SONICCORE", juce::dontSendNotification);
    titleLabel.setFont(juce::Font(32.0f, juce::Font::bold));
    titleLabel.setJustificationType(juce::Justification::centredLeft);

    // Subtitle
    subtitleLabel.setText(
        "Digital Guitar Processing Platform",
        juce::dontSendNotification
    );

    subtitleLabel.setFont(juce::Font(14.0f));
    subtitleLabel.setColour(
        juce::Label::textColourId,
        juce::Colour(170, 175, 185)
    );

    // Device section
    deviceLabel.setText(
        "AUDIO DEVICE CONFIGURATION",
        juce::dontSendNotification
    );

    deviceLabel.setFont(juce::Font(16.0f, juce::Font::bold));

    // Input meter
    inputLabel.setText(
        "INPUT SIGNAL LEVEL",
        juce::dontSendNotification
    );

    inputLabel.setFont(juce::Font(14.0f, juce::Font::bold));

    // Input channel selection
    inputChannelLabel.setText(
        "INPUT SOURCE",
        juce::dontSendNotification
    );

    inputChannelLabel.setFont(juce::Font(14.0f, juce::Font::bold));

    inputChannelSelector.addItem("Input 1 - Microphone", 1);
    inputChannelSelector.addItem("Input 2 - Guitar", 2);
    inputChannelSelector.addItem("Input 1 + Input 2 - Both", 3);

    // Default: Guitar on channel 2
    inputChannelSelector.setSelectedId(2, juce::dontSendNotification);

    inputChannelSelector.onChange = [this]()
    {
        selectedInputMode.store(
            inputChannelSelector.getSelectedId(),
            std::memory_order_relaxed
        );
    };

    inputLevelBar.setTextToDisplay("Input level");
    inputLevelBar.setColour(
        juce::ProgressBar::backgroundColourId,
        juce::Colour(40, 44, 52)
    );

    inputLevelBar.setColour(
        juce::ProgressBar::foregroundColourId,
        juce::Colour(55, 130, 220)
    );

    // Device status
    statusLabel.setFont(juce::Font(13.0f));
    statusLabel.setColour(
        juce::Label::textColourId,
        juce::Colour(170, 175, 185)
    );

    // Pass-through control
    passThroughButton.setButtonText("Enable Pass-Through");

    passThroughButton.setColour(
        juce::TextButton::buttonColourId,
        juce::Colour(55, 130, 220)
    );

    passThroughButton.setColour(
        juce::TextButton::textColourOffId,
        juce::Colours::white
    );

    passThroughButton.setColour(
        juce::TextButton::textColourOnId,
        juce::Colours::white
    );

    passThroughButton.onClick = [this]()
    {
        const bool newState = !audioEngine.isPassThroughEnabled();

        audioEngine.setPassThroughEnabled(newState);

        passThroughButton.setButtonText(
            newState
                ? "Disable Pass-Through"
                : "Enable Pass-Through"
        );

        passThroughButton.setColour(
            juce::TextButton::buttonColourId,
            newState
                ? juce::Colour(190, 65, 65)
                : juce::Colour(55, 130, 220)
        );
    };

    // Register interface components
    addAndMakeVisible(titleLabel);
    addAndMakeVisible(subtitleLabel);
    addAndMakeVisible(deviceLabel);
    addAndMakeVisible(inputLabel);
    addAndMakeVisible(statusLabel);
    addAndMakeVisible(inputLevelBar);
    addAndMakeVisible(inputChannelLabel);
    addAndMakeVisible(inputChannelSelector);
    addAndMakeVisible(passThroughButton);

    // Initialize audio devices
    const auto error = audioDeviceManager.initialise(
        2,
        2,
        nullptr,
        true
    );

    if (error.isNotEmpty())
    {
        statusLabel.setText(
            "Audio initialization error: " + error,
            juce::dontSendNotification
        );
    }

    // Device configuration panel
    deviceSelector = std::make_unique<
        juce::AudioDeviceSelectorComponent
    >(
        audioDeviceManager,
        1,
        2,
        1,
        2,
        false,
        false,
        true,
        false
    );

    addAndMakeVisible(*deviceSelector);

    // Register audio callback
   audioDeviceManager.addAudioCallback(this);

    // Update interface periodically
    startTimerHz(30);

    setSize(1000, 800);
}

MainComponent::~MainComponent()
{
    stopTimer();

    audioDeviceManager.removeAudioCallback(this);
}

void MainComponent::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(18, 20, 25));

    g.setColour(juce::Colour(55, 130, 220));

    g.fillRoundedRectangle(
        30.0f,
        95.0f,
        65.0f,
        4.0f,
        2.0f
    );

    g.setColour(juce::Colour(38, 42, 50));

    g.drawRoundedRectangle(
    20.0f,
    530.0f,
    getWidth() - 40.0f,
    260.0f,
    8.0f,
    1.0f
    );

    g.drawRoundedRectangle(
        20.0f,
        530.0f,
        getWidth() - 40.0f,
        150.0f,
        8.0f,
        1.0f
    );
}

void MainComponent::resized()
{
    const int width = getWidth();

    titleLabel.setBounds(30, 20, width - 60, 45);
    subtitleLabel.setBounds(30, 65, width - 60, 25);

    deviceLabel.setBounds(40, 140, width - 80, 30);
    deviceSelector->setBounds(40, 175, width - 80, 325);

    inputChannelLabel.setBounds(40, 535, width - 80, 25);
    inputChannelSelector.setBounds(40, 565, width - 80, 30);

    inputLabel.setBounds(40, 610, width - 80, 25);
    inputLevelBar.setBounds(40, 640, width - 80, 25);

    passThroughButton.setBounds(40, 680, 220, 35);

    statusLabel.setBounds(40, 730, width - 80, 30);
}

void MainComponent::audioDeviceIOCallbackWithContext(
    const float* const* inputChannelData,
    int numInputChannels,
    float* const* outputChannelData,
    int numOutputChannels,
    int numSamples,
    const juce::AudioIODeviceCallbackContext& context
)
{
    juce::ignoreUnused(context);

    float blockPeak = 0.0f;

const int selectedMode = selectedInputMode.load(
    std::memory_order_relaxed
);

int firstChannel = 0;
int lastChannel = numInputChannels;

// Mode 1: Input 1 only
if (selectedMode == 1)
{
    firstChannel = 0;
    lastChannel = juce::jmin(1, numInputChannels);
}

// Mode 2: Input 2 only
else if (selectedMode == 2)
{
    firstChannel = 1;
    lastChannel = juce::jmin(2, numInputChannels);
}

// Mode 3: Both inputs
else if (selectedMode == 3)
{
    firstChannel = 0;
    lastChannel = numInputChannels;
}

for (int channel = firstChannel; channel < lastChannel; ++channel)
{
    if (inputChannelData[channel] == nullptr)
        continue;

    for (int sample = 0; sample < numSamples; ++sample)
    {
        blockPeak = juce::jmax(
            blockPeak,
            std::abs(inputChannelData[channel][sample])
        );
    }
}

peakLevel.store(blockPeak, std::memory_order_relaxed);

// Process audio through the Audio Engine
audioEngine.processBlock(
    inputChannelData,
    numInputChannels,
    outputChannelData,
    numOutputChannels,
    numSamples,
    selectedMode
);
}

void MainComponent::audioDeviceAboutToStart(
    juce::AudioIODevice* device
)
{
    juce::ignoreUnused(device);

    peakLevel.store(0.0f, std::memory_order_relaxed);
}

void MainComponent::audioDeviceStopped()
{
    peakLevel.store(0.0f, std::memory_order_relaxed);
}

void MainComponent::timerCallback()
{
    // Smooth the input meter
    const float currentPeak = peakLevel.exchange(
        0.0f,
        std::memory_order_relaxed
    );

    inputLevel = juce::jmax(
        static_cast<double>(currentPeak),
        inputLevel * 0.85
    );

    // Display current device information
    auto* device = audioDeviceManager.getCurrentAudioDevice();

    if (device != nullptr)
    {
        statusLabel.setText(
            "Audio device: " + device->getName()
                + " | Sample rate: "
                + juce::String(device->getCurrentSampleRate(), 0)
                + " Hz | Buffer: "
                + juce::String(device->getCurrentBufferSizeSamples())
                + " samples",
            juce::dontSendNotification
        );
    }
    else
    {
        statusLabel.setText(
            "No audio device selected.",
            juce::dontSendNotification
        );
    }
}
