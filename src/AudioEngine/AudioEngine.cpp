
#include "AudioEngine.h"

void AudioEngine::prepare(double sampleRate, int numChannels)
{
    noiseGate.prepare(sampleRate, numChannels);
    limiter.prepare(sampleRate, numChannels);
}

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

void AudioEngine::setNoiseGateEnabled(bool enabled)
{
    noiseGateEnabled.store(
        enabled,
        std::memory_order_relaxed
    );
}

bool AudioEngine::isNoiseGateEnabled() const
{
    return noiseGateEnabled.load(
        std::memory_order_relaxed
    );
}

void AudioEngine::setNoiseGateThreshold(float thresholdDb)
{
    noiseGate.setThreshold(thresholdDb);
}

void AudioEngine::setNoiseGateAttack(float attackMs)
{
    noiseGate.setAttack(attackMs);
}

void AudioEngine::setNoiseGateRelease(float releaseMs)
{
    noiseGate.setRelease(releaseMs);
}

// Output Gain
void AudioEngine::setOutputGain(float gainDb)
{
    outputGainDb.store(
        juce::jlimit(-60.0f, 12.0f, gainDb),
        std::memory_order_relaxed
    );
}

float AudioEngine::getOutputGain() const
{
    return outputGainDb.load(
        std::memory_order_relaxed
    );
}

// Output Limiter
void AudioEngine::setLimiterEnabled(bool enabled)
{
    limiterEnabled.store(
        enabled,
        std::memory_order_relaxed
    );
}

bool AudioEngine::isLimiterEnabled() const
{
    return limiterEnabled.load(
        std::memory_order_relaxed
    );
}

void AudioEngine::setLimiterThreshold(float thresholdDb)
{
    limiter.setThreshold(thresholdDb);
}

void AudioEngine::setLimiterAttack(float attackMs)
{
    limiter.setAttack(attackMs);
}

void AudioEngine::setLimiterRelease(float releaseMs)
{
    limiter.setRelease(releaseMs);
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

    // Clear outputs before processing.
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

    if (inputChannelData == nullptr || numInputChannels <= 0)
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

    // Apply Noise Gate after input routing.
    if (noiseGateEnabled.load(std::memory_order_relaxed))
    {
        for (int channel = 0; channel < numOutputChannels; ++channel)
        {
            if (outputChannelData[channel] != nullptr)
            {
                noiseGate.processBlock(
                    outputChannelData[channel],
                    numSamples,
                    channel
                );
            }
        }
    }

    // Apply Output Gain after all previous processing.
    const float gain = juce::Decibels::decibelsToGain(
        outputGainDb.load(std::memory_order_relaxed)
    );

    for (int channel = 0; channel < numOutputChannels; ++channel)
    {
        if (outputChannelData[channel] != nullptr)
        {
            juce::FloatVectorOperations::multiply(
                outputChannelData[channel],
                gain,
                numSamples
            );
        }
    }

    // Apply Output Limiter after Output Gain.
    if (limiterEnabled.load(std::memory_order_relaxed))
    {
        for (int channel = 0; channel < numOutputChannels; ++channel)
        {
            if (outputChannelData[channel] != nullptr)
            {
                limiter.processBlock(
                    outputChannelData[channel],
                    numSamples,
                    channel
                );
            }
        }
    }
}
