
#include "MainComponent.h"

MainComponent::MainComponent()
    : inputLevelBar(inputLevel)
{

    // Add Effect button
    addEffectButton.setButtonText("+ ADD EFFECT");

    addEffectButton.setColour(
        juce::TextButton::buttonColourId,
        SonicCoreTheme::accent
    );

    addEffectButton.setColour(
        juce::TextButton::textColourOffId,
        SonicCoreTheme::background
    );

    addEffectButton.onClick = [this]()
    {
        const bool shouldShow = !effectBrowser.isVisible();

        effectBrowser.setVisible(shouldShow);

        addEffectButton.setButtonText(
            shouldShow ? "CLOSE EFFECTS" : "+ ADD EFFECT"
        );

        if (shouldShow)
            effectBrowser.toFront(false);

        resized();
    };

    // Connect Effect Browser to Pedalboard
    effectBrowser.onEffectSelected = [this](const juce::String& effectName)
    {
        contentComponent.addEffect(effectName);

        addEffectButton.setButtonText("+ ADD EFFECT");
        resized();
    };

    // Apply SonicCore visual theme
    SonicCoreTheme::apply(sonicCoreLookAndFeel);
    setLookAndFeel(&sonicCoreLookAndFeel);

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

    // Audio settings button
    audioSettingsButton.setButtonText("AUDIO SETTINGS");

    audioSettingsButton.onClick = [this]()
    {
        showAudioSettings();
    };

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

    // Noise Gate section
    noiseGateLabel.setText(
        "NOISE GATE",
        juce::dontSendNotification
    );

    noiseGateLabel.setFont(
        juce::Font(16.0f, juce::Font::bold)
    );

    // Noise Gate button
    noiseGateButton.setButtonText("Enable Noise Gate");

    noiseGateButton.setColour(
        juce::TextButton::buttonColourId,
        juce::Colour(55, 130, 220)
    );

    noiseGateButton.setColour(
        juce::TextButton::textColourOffId,
        juce::Colours::white
    );

    noiseGateButton.setColour(
        juce::TextButton::textColourOnId,
        juce::Colours::white
    );

    noiseGateButton.onClick = [this]()
    {
        const bool newState = !audioEngine.isNoiseGateEnabled();

        audioEngine.setNoiseGateEnabled(newState);

        noiseGateButton.setButtonText(
            newState
                ? "Disable Noise Gate"
                : "Enable Noise Gate"
        );

        noiseGateButton.setColour(
            juce::TextButton::buttonColourId,
            newState
                ? juce::Colour(190, 65, 65)
                : juce::Colour(55, 130, 220)
        );
    };

    // Threshold
    thresholdLabel.setText(
        "Threshold (dB)",
        juce::dontSendNotification
    );

    thresholdSlider.setSliderStyle(
        juce::Slider::LinearHorizontal
    );

    thresholdSlider.setRange(-80.0, 0.0, 1.0);
    thresholdSlider.setValue(-45.0);

    thresholdSlider.setTextBoxStyle(
        juce::Slider::TextBoxRight,
        false,
        70,
        25
    );

    thresholdSlider.onValueChange = [this]()
    {
        audioEngine.setNoiseGateThreshold(
            static_cast<float>(thresholdSlider.getValue())
        );
    };

    // Attack
    attackLabel.setText(
        "Attack (ms)",
        juce::dontSendNotification
    );

    attackSlider.setSliderStyle(
        juce::Slider::LinearHorizontal
    );

    attackSlider.setRange(0.1, 100.0, 0.1);
    attackSlider.setValue(5.0);

    attackSlider.setTextBoxStyle(
        juce::Slider::TextBoxRight,
        false,
        70,
        25
    );

    attackSlider.onValueChange = [this]()
    {
        audioEngine.setNoiseGateAttack(
            static_cast<float>(attackSlider.getValue())
        );
    };

    // Release
    releaseLabel.setText(
        "Release (ms)",
        juce::dontSendNotification
    );

    releaseSlider.setSliderStyle(
        juce::Slider::LinearHorizontal
    );

    releaseSlider.setRange(5.0, 1000.0, 1.0);
    releaseSlider.setValue(150.0);

    releaseSlider.setTextBoxStyle(
        juce::Slider::TextBoxRight,
        false,
        70,
        25
    );

    releaseSlider.onValueChange = [this]()
    {
        audioEngine.setNoiseGateRelease(
            static_cast<float>(releaseSlider.getValue())
        );
    };

    // Output Gain section
    outputGainLabel.setText(
        "OUTPUT GAIN",
        juce::dontSendNotification
    );

    outputGainLabel.setFont(
        juce::Font(16.0f, juce::Font::bold)
    );

    // Output Gain slider
    outputGainSlider.setSliderStyle(
        juce::Slider::LinearHorizontal
    );

    outputGainSlider.setRange(-60.0, 12.0, 0.1);

    outputGainSlider.setValue(
        0.0,
        juce::dontSendNotification
    );

    outputGainSlider.setTextBoxStyle(
        juce::Slider::TextBoxRight,
        false,
        70,
        25
    );

    outputGainSlider.onValueChange = [this]()
    {
        audioEngine.setOutputGain(
            static_cast<float>(outputGainSlider.getValue())
        );
    };

    // Output Limiter section
    limiterLabel.setText(
        "OUTPUT LIMITER",
        juce::dontSendNotification
    );

    limiterLabel.setFont(
        juce::Font(16.0f, juce::Font::bold)
    );

    // Limiter button
    limiterButton.setButtonText("Enable Limiter");

    limiterButton.setColour(
        juce::TextButton::buttonColourId,
        juce::Colour(55, 130, 220)
    );

    limiterButton.setColour(
        juce::TextButton::textColourOffId,
        juce::Colours::white
    );

    limiterButton.setColour(
        juce::TextButton::textColourOnId,
        juce::Colours::white
    );

    limiterButton.onClick = [this]()
    {
        const bool newState = !audioEngine.isLimiterEnabled();

        audioEngine.setLimiterEnabled(newState);

        limiterButton.setButtonText(
            newState
                ? "Disable Limiter"
                : "Enable Limiter"
        );

        limiterButton.setColour(
            juce::TextButton::buttonColourId,
            newState
                ? juce::Colour(190, 65, 65)
                : juce::Colour(55, 130, 220)
        );
    };

    // Limiter Threshold
    limiterThresholdLabel.setText(
        "Threshold (dB)",
        juce::dontSendNotification
    );

    limiterThresholdSlider.setSliderStyle(
        juce::Slider::LinearHorizontal
    );

    limiterThresholdSlider.setRange(-24.0, 0.0, 0.1);
    limiterThresholdSlider.setValue(
        -1.0,
        juce::dontSendNotification
    );

    limiterThresholdSlider.setTextBoxStyle(
        juce::Slider::TextBoxRight,
        false,
        70,
        25
    );

    limiterThresholdSlider.onValueChange = [this]()
    {
        audioEngine.setLimiterThreshold(
            static_cast<float>(
                limiterThresholdSlider.getValue()
            )
        );
    };

    // Limiter Attack
    limiterAttackLabel.setText(
        "Attack (ms)",
        juce::dontSendNotification
    );

    limiterAttackSlider.setSliderStyle(
        juce::Slider::LinearHorizontal
    );

    limiterAttackSlider.setRange(0.1, 50.0, 0.1);
    limiterAttackSlider.setValue(
        1.0,
        juce::dontSendNotification
    );

    limiterAttackSlider.setTextBoxStyle(
        juce::Slider::TextBoxRight,
        false,
        70,
        25
    );

    limiterAttackSlider.onValueChange = [this]()
    {
        audioEngine.setLimiterAttack(
            static_cast<float>(
                limiterAttackSlider.getValue()
            )
        );
    };

    // Limiter Release
    limiterReleaseLabel.setText(
        "Release (ms)",
        juce::dontSendNotification
    );

    limiterReleaseSlider.setSliderStyle(
        juce::Slider::LinearHorizontal
    );

    limiterReleaseSlider.setRange(10.0, 1000.0, 1.0);
    limiterReleaseSlider.setValue(
        100.0,
        juce::dontSendNotification
    );

    limiterReleaseSlider.setTextBoxStyle(
        juce::Slider::TextBoxRight,
        false,
        70,
        25
    );

    limiterReleaseSlider.onValueChange = [this]()
    {
        audioEngine.setLimiterRelease(
            static_cast<float>(
                limiterReleaseSlider.getValue()
            )
        );
    };

    // Scrollable interface
    viewport.setViewedComponent(&contentComponent, false);
    viewport.setScrollBarsShown(true, false);
    viewport.setScrollBarThickness(12);

    addAndMakeVisible(viewport);    

    // Register UI components
    contentComponent.addAndMakeVisible(addEffectButton);
    contentComponent.addAndMakeVisible(effectBrowser);

    // Browser starts hidden
    effectBrowser.setVisible(false);

    // Register interface components
    contentComponent.addAndMakeVisible(titleLabel);
    contentComponent.addAndMakeVisible(subtitleLabel);
    contentComponent.addAndMakeVisible(audioSettingsButton);

    contentComponent.addAndMakeVisible(inputLabel);
    contentComponent.addAndMakeVisible(statusLabel);
    contentComponent.addAndMakeVisible(inputLevelBar);
    contentComponent.addAndMakeVisible(inputChannelLabel);
    contentComponent.addAndMakeVisible(inputChannelSelector);
    contentComponent.addAndMakeVisible(passThroughButton);
    contentComponent.addAndMakeVisible(noiseGateLabel);
    contentComponent.addAndMakeVisible(noiseGateButton);

    contentComponent.addAndMakeVisible(thresholdLabel);
    contentComponent.addAndMakeVisible(thresholdSlider);

    contentComponent.addAndMakeVisible(attackLabel);
    contentComponent.addAndMakeVisible(attackSlider);

    contentComponent.addAndMakeVisible(releaseLabel);
    contentComponent.addAndMakeVisible(releaseSlider);

    contentComponent.addAndMakeVisible(outputGainLabel);
    contentComponent.addAndMakeVisible(outputGainSlider);

    contentComponent.addAndMakeVisible(limiterLabel);
    contentComponent.addAndMakeVisible(limiterButton);

    contentComponent.addAndMakeVisible(limiterThresholdLabel);
    contentComponent.addAndMakeVisible(limiterThresholdSlider);

    contentComponent.addAndMakeVisible(limiterAttackLabel);
    contentComponent.addAndMakeVisible(limiterAttackSlider);

    contentComponent.addAndMakeVisible(limiterReleaseLabel);
    contentComponent.addAndMakeVisible(limiterReleaseSlider);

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

    // Register audio callback
   audioDeviceManager.addAudioCallback(this);

    // Update interface periodically
    startTimerHz(30);

    setSize(1250, 700);
}

MainComponent::~MainComponent()
{
    stopTimer();

    // Destroy audio settings window before the AudioDeviceManager
    audioSettingsWindow.reset();

    audioDeviceManager.removeAudioCallback(this);

    setLookAndFeel(nullptr);
}

void MainComponent::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(18, 20, 25));

    // Title accent
    g.setColour(juce::Colour(55, 130, 220));

    g.fillRoundedRectangle(
        30.0f,
        95.0f,
        65.0f,
        4.0f,
        2.0f
    );

    // Input configuration panel
    g.setColour(juce::Colour(38, 42, 50));

    g.drawRoundedRectangle(
        20.0f,
        530.0f,
        getWidth() - 40.0f,
        260.0f,
        8.0f,
        1.0f
    );

    // Noise Gate panel
    g.drawRoundedRectangle(
        20.0f,
        805.0f,
        getWidth() - 40.0f,
        125.0f,
        8.0f,
        1.0f
    );

    // Output Gain panel
    g.drawRoundedRectangle(
        20.0f,
        945.0f,
        getWidth() - 40.0f,
        60.0f,
        8.0f,
        1.0f
    );

    // Output Limiter panel
    g.drawRoundedRectangle(
        20.0f,
        1020.0f,
        getWidth() - 40.0f,
        150.0f,
        8.0f,
        1.0f
    );
}

void MainComponent::showAudioSettings()
{
    // If the window already exists, show it and bring it to front
    if (audioSettingsWindow != nullptr)
    {
        audioSettingsWindow->setVisible(true);
        audioSettingsWindow->toFront(true);
        return;
    }

    juce::DialogWindow::LaunchOptions options;
    options.dialogBackgroundColour = SonicCoreTheme::background;

    // Create audio device selector using the existing AudioDeviceManager
    auto* selector = new juce::AudioDeviceSelectorComponent(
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

    selector->setSize(560, 460);

    selector->setLookAndFeel(&sonicCoreLookAndFeel);

    selector->setColour(
        juce::ResizableWindow::backgroundColourId,
        SonicCoreTheme::background
    );

    options.content.setOwned(selector);

    options.dialogTitle = "SonicCore - Audio Settings";
    options.componentToCentreAround = this;
    options.useNativeTitleBar = true;
    options.resizable = false;
    options.escapeKeyTriggersCloseButton = true;

    audioSettingsWindow.reset(options.create());

    if (audioSettingsWindow != nullptr)
    {
        audioSettingsWindow->setLookAndFeel(&sonicCoreLookAndFeel);
        audioSettingsWindow->setVisible(true);
    }
}

void MainComponent::resized()
{
    // Main viewport
    viewport.setBounds(getLocalBounds());

    const int width = juce::jmax(
        1000,
        viewport.getWidth() - 12
    );

    const int height = 1200;

    contentComponent.setSize(width, height);

    // Header
    titleLabel.setBounds(25, 15, width - 270, 40);
    subtitleLabel.setBounds(25, 55, width - 270, 25);

    audioSettingsButton.setBounds(
        width - 225,
        20,
        200,
        36
    );

    // Main interface layout
    const int margin = 20;
    const int headerHeight = 100;

    // Pedalboard - Add Effect button
    addEffectButton.setBounds(
        margin,
        headerHeight + 45,
        160,
        36
    );

    // Effect Browser popup
    effectBrowser.setBounds(
        margin,
        headerHeight + 88,
        440,
        650
    );

    // Input configuration
    const int mainX = margin;
    const int mainWidth = width - mainX - margin;

    inputChannelLabel.setBounds(
        mainX, 325, mainWidth, 25
    );

    inputChannelSelector.setBounds(
        mainX, 350, mainWidth, 30
    );

    inputLabel.setBounds(
        mainX, 390, mainWidth, 25
    );

    inputLevelBar.setBounds(
        mainX, 415, mainWidth, 25
    );

    passThroughButton.setBounds(
        mainX, 455, 220, 35
    );

    // Noise Gate
    noiseGateLabel.setBounds(
        mainX, 515, 200, 25
    );

    noiseGateButton.setBounds(
        width - margin - 200, 512, 200, 30
    );

    thresholdLabel.setBounds(
        mainX, 550, 130, 25
    );

    thresholdSlider.setBounds(
        mainX + 130, 550, mainWidth - 130, 25
    );

    attackLabel.setBounds(
        mainX, 580, 130, 25
    );

    attackSlider.setBounds(
        mainX + 130, 580, mainWidth - 130, 25
    );

    releaseLabel.setBounds(
        mainX, 610, 130, 25
    );

    releaseSlider.setBounds(
        mainX + 130, 610, mainWidth - 130, 25
    );

    // Output Gain
    outputGainLabel.setBounds(
        mainX, 660, 130, 25
    );

    outputGainSlider.setBounds(
        mainX + 130, 660, mainWidth - 130, 25
    );

    // Output Limiter
    limiterLabel.setBounds(
        mainX, 700, 200, 25
    );

    limiterButton.setBounds(
        width - margin - 200, 697, 200, 30
    );

    limiterThresholdLabel.setBounds(
        mainX, 735, 130, 25
    );

    limiterThresholdSlider.setBounds(
        mainX + 130, 735, mainWidth - 130, 25
    );

    limiterAttackLabel.setBounds(
        mainX, 765, 130, 25
    );

    limiterAttackSlider.setBounds(
        mainX + 130, 765, mainWidth - 130, 25
    );

    limiterReleaseLabel.setBounds(
        mainX, 795, 130, 25
    );

    limiterReleaseSlider.setBounds(
        mainX + 130, 795, mainWidth - 130, 25
    );

    // Status
    statusLabel.setBounds(
        mainX, 825, mainWidth, 20
    );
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
    if (device != nullptr)
    {
        const double sampleRate = device->getCurrentSampleRate();

        const int outputChannels =
            device->getActiveOutputChannels().countNumberOfSetBits();

        audioEngine.prepare(
            sampleRate,
            juce::jmax(1, outputChannels)
        );
    }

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

void MainComponent::ContentComponent::addEffect(
    const juce::String& effectName)
{
    pedalboardEffects.push_back(effectName);
    repaint();
}

void MainComponent::ContentComponent::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(18, 20, 25));

    // Title accent
    g.setColour(juce::Colour(55, 130, 220));

    g.fillRoundedRectangle(
        30.0f, 95.0f, 65.0f, 4.0f, 2.0f
    );

    // Pedalboard panel
    g.setColour(juce::Colour(32, 43, 54));

    g.fillRoundedRectangle(
        20.0f, 140.0f,
        getWidth() - 40.0f, 180.0f,
        8.0f
    );

    g.setColour(juce::Colour(55, 75, 88));

    g.drawRoundedRectangle(
        20.0f, 140.0f,
        getWidth() - 40.0f, 180.0f,
        8.0f, 1.0f
    );

    // Pedalboard title
    g.setColour(juce::Colour(235, 242, 247));
    g.setFont(juce::Font(17.0f, juce::Font::bold));

    g.drawText(
        "PEDALBOARD",
        38, 153, 220, 25,
        juce::Justification::centredLeft
    );


    // Pedalboard effects
    if (pedalboardEffects.empty())
    {
        g.setColour(juce::Colour(155, 174, 187));
        g.setFont(juce::Font(13.0f));

        g.drawText(
            "Add effects to build your signal chain",
            38, 205, getWidth() - 76, 30,
            juce::Justification::centred
        );
    }
    else
    {
        const int pedalWidth = 130;
        const int pedalHeight = 90;
        const int pedalGap = 15;

        int x = 38;
        const int y = 190;

        for (const auto& effectName : pedalboardEffects)
        {
            g.setColour(juce::Colour(38, 61, 73));

            g.fillRoundedRectangle(
                (float)x, (float)y,
                (float)pedalWidth, (float)pedalHeight,
                8.0f
            );

            g.setColour(juce::Colour(57, 198, 216));

            g.drawRoundedRectangle(
                (float)x, (float)y,
                (float)pedalWidth, (float)pedalHeight,
                8.0f, 1.5f
            );

            g.setColour(juce::Colour(235, 242, 247));
            g.setFont(juce::Font(13.0f, juce::Font::bold));

            g.drawFittedText(
                effectName,
                x + 6, y + 20,
                pedalWidth - 12, 45,
                juce::Justification::centred,
                2
            );

            x += pedalWidth + pedalGap;
        }
    }


    // Input configuration panel
    g.setColour(juce::Colour(38, 42, 50));

    g.drawRoundedRectangle(
        20.0f, 530.0f,
        getWidth() - 40.0f, 260.0f,
        8.0f, 1.0f
    );

    // Noise Gate panel
    g.drawRoundedRectangle(
        20.0f, 805.0f,
        getWidth() - 40.0f, 125.0f,
        8.0f, 1.0f
    );

    // Output Gain panel
    g.drawRoundedRectangle(
        20.0f, 945.0f,
        getWidth() - 40.0f, 60.0f,
        8.0f, 1.0f
    );

    // Output Limiter panel
    g.drawRoundedRectangle(
        20.0f, 1020.0f,
        getWidth() - 40.0f, 150.0f,
        8.0f, 1.0f
    );
}