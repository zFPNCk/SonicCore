
#pragma once

#include <JuceHeader.h>
#include <atomic>
#include <vector>

class Limiter
{
public:
    Limiter() = default;

    void prepare(double sampleRate, int numChannels);
    void reset();

    void setThreshold(float thresholdDb);
    void setAttack(float attackMs);
    void setRelease(float releaseMs);

    float getThreshold() const;
    float getAttack() const;
    float getRelease() const;

    void processBlock(
        float* channelData,
        int numSamples,
        int channel
    );

private:
    struct ChannelState
    {
        float envelope = 0.0f;
        float gain = 1.0f;
    };

    std::atomic<float> thresholdDb { -1.0f };
    std::atomic<float> attackMs { 1.0f };
    std::atomic<float> releaseMs { 100.0f };

    double currentSampleRate = 44100.0;

    std::vector<ChannelState> channelStates;

    float calculateCoefficient(float timeMs) const;
};
