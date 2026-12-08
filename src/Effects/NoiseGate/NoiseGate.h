
#pragma once

#include <JuceHeader.h>
#include <atomic>
#include <vector>

class NoiseGate
{
public:
    NoiseGate() = default;

    void prepare(double sampleRate, int numChannels);

    void reset();

    void setThreshold(float thresholdDb);
    void setAttack(float attackMs);
    void setRelease(float releaseMs);

    float getThreshold() const;
    float getAttack() const;
    float getRelease() const;

    void processBlock(
        float* samples,
        int numSamples,
        int channel
    );

private:
    struct ChannelState
    {
        float envelope = 0.0f;
        float gain = 0.0f;
        bool gateOpen = false;
    };

    double currentSampleRate = 44100.0;

    std::vector<ChannelState> channelStates;

    std::atomic<float> thresholdDb { -45.0f };
    std::atomic<float> attackMs { 5.0f };
    std::atomic<float> releaseMs { 150.0f };
};
