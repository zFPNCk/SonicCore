
#pragma once

#include <JuceHeader.h>
#include <atomic>

class AudioEngine
{
public:
    AudioEngine() = default;

    void setPassThroughEnabled(bool enabled);

    bool isPassThroughEnabled() const;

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
};
