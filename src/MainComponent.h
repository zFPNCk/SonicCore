
#pragma once

#include <JuceHeader.h>
#include "AudioEngine/AudioEngine.h"
#include "UI/Theme/SonicCoreTheme.h"
#include "UI/EffectBrowser/EffectBrowser.h"

#include <atomic>
#include <memory>
#include <vector>

class MainComponent : public juce::Component,
                      private juce::AudioIODeviceCallback,
                      private juce::Timer
{
public:
    MainComponent();
    ~MainComponent() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

private:
    juce::LookAndFeel_V4 sonicCoreLookAndFeel;

    // Scrollable interface content
    class ContentComponent : public juce::Component
    {
    public:
        void paint(juce::Graphics& g) override;

        // Pedalboard
        void addEffect(const juce::String& effectName);

    private:
        std::vector<juce::String> pedalboardEffects;
    };

    ContentComponent contentComponent;
    juce::Viewport viewport;

    // Audio
    juce::AudioDeviceManager audioDeviceManager;
    AudioEngine audioEngine;

    std::atomic<float> peakLevel { 0.0f };
    double inputLevel = 0.0;

    std::atomic<int> selectedInputMode { 2 };

    // Interface

    // UI Components
    juce::TextButton addEffectButton;
    EffectBrowser effectBrowser;

    juce::Label titleLabel;
    juce::Label subtitleLabel;
    juce::TextButton audioSettingsButton;
    juce::Label inputLabel;
    juce::Label statusLabel;

    juce::ProgressBar inputLevelBar;

    juce::Label inputChannelLabel;
    juce::ComboBox inputChannelSelector;

    juce::TextButton passThroughButton;

    // Noise Gate controls
    juce::Label noiseGateLabel;
    juce::TextButton noiseGateButton;

    juce::Label thresholdLabel;
    juce::Slider thresholdSlider;

    juce::Label attackLabel;
    juce::Slider attackSlider;

    juce::Label releaseLabel;
    juce::Slider releaseSlider;

    // Output Gain controls
    juce::Label outputGainLabel;
    juce::Slider outputGainSlider;

    // Output Limiter controls
    juce::Label limiterLabel;
    juce::TextButton limiterButton;

    juce::Label limiterThresholdLabel;
    juce::Slider limiterThresholdSlider;

    juce::Label limiterAttackLabel;
    juce::Slider limiterAttackSlider;

    juce::Label limiterReleaseLabel;
    juce::Slider limiterReleaseSlider;

    // Audio settings window
    void showAudioSettings();

    std::unique_ptr<juce::DialogWindow> audioSettingsWindow;

    // AudioIODeviceCallback
    void audioDeviceIOCallbackWithContext(
        const float* const* inputChannelData,
        int numInputChannels,
        float* const* outputChannelData,
        int numOutputChannels,
        int numSamples,
        const juce::AudioIODeviceCallbackContext& context
    ) override;

    void audioDeviceAboutToStart(
        juce::AudioIODevice* device
    ) override;

    void audioDeviceStopped() override;

    // Timer
    void timerCallback() override;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};
