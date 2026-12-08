
#include "AudioEngine.h"

void AudioEngine::setPassThroughEnabled(bool enabled)
{
    passThroughEnabled.store(
        enabled,
        std::memory_order_relaxed
    );
}

bool AudioEngine::isPassThroughEnabled() const
{
    return passThroughEnabled.load(
        std::memory_order_relaxed
    );
}

void AudioEngine::processBlock(
    const float* const* inputChannelData,
    int numInputChannels,
    float* const* outputChannelData,
    int numOutputChannels,
    int numSamples,
    int selectedInputMode
)
{
    if (outputChannelData == nullptr || numOutputChannels <= 0)
        return;

    // Keep every output silent by default.
    for (int channel = 0; channel < numOutputChannels; ++channel)
    {
        if (outputChannelData[channel] != nullptr)
        {
            juce::FloatVectorOperations::clear(
                outputChannelData[channel],
                numSamples
            );
        }
    }

    if (!passThroughEnabled.load(std::memory_order_relaxed))
        return;

    if (inputChannelData == nullptr || outputChannelData == nullptr)
        return;

    if (numInputChannels <= 0 || numOutputChannels <= 0)
        return;

    // Input 1: duplicate microphone signal to outputs.
    if (selectedInputMode == 1)
    {
        if (inputChannelData[0] == nullptr)
            return;

        for (int channel = 0; channel < numOutputChannels; ++channel)
        {
            if (outputChannelData[channel] != nullptr)
            {
                juce::FloatVectorOperations::copy(
                    outputChannelData[channel],
                    inputChannelData[0],
                    numSamples
                );
            }
        }
    }

    // Input 2: duplicate guitar signal to outputs.
    else if (selectedInputMode == 2)
    {
        if (numInputChannels < 2 || inputChannelData[1] == nullptr)
            return;

        for (int channel = 0; channel < numOutputChannels; ++channel)
        {
            if (outputChannelData[channel] != nullptr)
            {
                juce::FloatVectorOperations::copy(
                    outputChannelData[channel],
                    inputChannelData[1],
                    numSamples
                );
            }
        }
    }

    // Both inputs: preserve stereo channel separation.
    else if (selectedInputMode == 3)
    {
        const int channelsToCopy = juce::jmin(
            numInputChannels,
            numOutputChannels
        );

        for (int channel = 0; channel < channelsToCopy; ++channel)
        {
            if (inputChannelData[channel] != nullptr
                && outputChannelData[channel] != nullptr)
            {
                juce::FloatVectorOperations::copy(
                    outputChannelData[channel],
                    inputChannelData[channel],
                    numSamples
                );
            }
        }
    }
}
