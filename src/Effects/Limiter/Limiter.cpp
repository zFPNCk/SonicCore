
#include "Limiter.h"

void Limiter::prepare(double sampleRate, int numChannels)
{
    currentSampleRate = juce::jmax(1.0, sampleRate);

    channelStates.resize(
        static_cast<size_t>(juce::jmax(1, numChannels))
    );

    reset();
}

void Limiter::reset()
{
    for (auto& state : channelStates)
    {
        state.envelope = 0.0f;
        state.gain = 1.0f;
    }
}

void Limiter::setThreshold(float value)
{
    thresholdDb.store(
        juce::jlimit(-24.0f, 0.0f, value),
        std::memory_order_relaxed
    );
}

void Limiter::setAttack(float value)
{
    attackMs.store(
        juce::jlimit(0.1f, 50.0f, value),
        std::memory_order_relaxed
    );
}

void Limiter::setRelease(float value)
{
    releaseMs.store(
        juce::jlimit(10.0f, 1000.0f, value),
        std::memory_order_relaxed
    );
}

float Limiter::getThreshold() const
{
    return thresholdDb.load(std::memory_order_relaxed);
}

float Limiter::getAttack() const
{
    return attackMs.load(std::memory_order_relaxed);
}

float Limiter::getRelease() const
{
    return releaseMs.load(std::memory_order_relaxed);
}

float Limiter::calculateCoefficient(float timeMs) const
{
    const float timeSeconds = timeMs * 0.001f;

    return std::exp(
        -1.0f / (timeSeconds * static_cast<float>(currentSampleRate))
    );
}

void Limiter::processBlock(
    float* channelData,
    int numSamples,
    int channel
)
{
    if (channelData == nullptr || numSamples <= 0)
        return;

    if (channel < 0
        || channel >= static_cast<int>(channelStates.size()))
        return;

    auto& state = channelStates[static_cast<size_t>(channel)];

    const float threshold = juce::Decibels::decibelsToGain(
        thresholdDb.load(std::memory_order_relaxed)
    );

    const float attackCoefficient = calculateCoefficient(
        attackMs.load(std::memory_order_relaxed)
    );

    const float releaseCoefficient = calculateCoefficient(
        releaseMs.load(std::memory_order_relaxed)
    );

    for (int sample = 0; sample < numSamples; ++sample)
    {
        const float input = channelData[sample];
        const float magnitude = std::abs(input);

        // Peak envelope detector.
        const float detectorCoefficient =
            magnitude > state.envelope
                ? attackCoefficient
                : releaseCoefficient;

        state.envelope =
            detectorCoefficient * state.envelope
            + (1.0f - detectorCoefficient) * magnitude;

        // Calculate the required gain reduction.
        float targetGain = 1.0f;

        if (state.envelope > threshold)
        {
            targetGain = threshold / state.envelope;
        }

        // Smooth gain reduction and recovery.
        const float gainCoefficient =
            targetGain < state.gain
                ? attackCoefficient
                : releaseCoefficient;

        state.gain =
            gainCoefficient * state.gain
            + (1.0f - gainCoefficient) * targetGain;

        float output = input * state.gain;

        // Final safety ceiling.
        output = juce::jlimit(-threshold, threshold, output);

        channelData[sample] = output;
    }
}
