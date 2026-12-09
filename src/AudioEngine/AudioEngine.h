
#pragma once

#include <JuceHeader.h>
#include <atomic>

#include "../Effects/NoiseGate/NoiseGate.h"
#include "../Effects/Limiter/Limiter.h"

class AudioEngine
{
public:
    AudioEngine() = default;

    void prepare(double sampleRate, int numChannels);

    void setPassThroughEnabled(bool enabled);
    bool isPassThroughEnabled() const;

    void setNoiseGateEnabled(bool enabled);
    bool isNoiseGateEnabled() const;

    void setNoiseGateThreshold(float thresholdDb);
    void setNoiseGateAttack(float attackMs);
    void setNoiseGateRelease(float releaseMs);

    // Output Gain
    void setOutputGain(float gainDb);
    float getOutputGain() const;

    // Output Limiter
    void setLimiterEnabled(bool enabled);
    bool isLimiterEnabled() const;

    void setLimiterThreshold(float thresholdDb);
    void setLimiterAttack(float attackMs);
    void setLimiterRelease(float releaseMs);

    void processBlock(
        const float* const* inputChannelData,
        int numInputChannels,
        float* const* outputChannelData,
        int numOutputChannels,
        int numSamples,
        int selectedInputMode
    );

private:
    std::atomic<bool> passThroughEnabled { false };
    std::atomic<bool> noiseGateEnabled { false };
    std::atomic<bool> limiterEnabled { false };

    std::atomic<float> outputGainDb { 0.0f };

    NoiseGate noiseGate;
    Limiter limiter;
};