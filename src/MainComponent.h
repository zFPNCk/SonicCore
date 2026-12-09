
#pragma once

#include <JuceHeader.h>
#include "AudioEngine/AudioEngine.h"
#include <atomic>
#include <memory>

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
    // Scrollable interface content
    class ContentComponent : public juce::Component
    {
    public:
        void paint(juce::Graphics& g) override;
    };

    ContentComponent contentComponent;
    juce::Viewport viewport;

    // Audio
    juce::AudioDeviceManager audioDeviceManager;
    AudioEngine audioEngine;

    std::unique_ptr<juce::AudioDeviceSelectorComponent> deviceSelector;

    std::atomic<float> peakLevel { 0.0f };
    double inputLevel = 0.0;

    std::atomic<int> selectedInputMode { 2 };

    // Interface
    juce::Label titleLabel;
    juce::Label subtitleLabel;
    juce::Label deviceLabel;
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

