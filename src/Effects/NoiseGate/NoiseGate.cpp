
#include "NoiseGate.h"

#include <algorithm>
#include <cmath>

void NoiseGate::prepare(double sampleRate, int numChannels)
{
    currentSampleRate = sampleRate > 0.0
        ? sampleRate
        : 44100.0;

    channelStates.assign(
        static_cast<size_t>(juce::jmax(1, numChannels)),
        ChannelState {}
    );
}

void NoiseGate::reset()
{
    for (auto& state : channelStates)
    {
        state = ChannelState {};
    }
}

void NoiseGate::setThreshold(float value)
{
    thresholdDb.store(
        juce::jlimit(-80.0f, 0.0f, value),
        std::memory_order_relaxed
    );
}

void NoiseGate::setAttack(float value)
{
    attackMs.store(
        juce::jlimit(0.1f, 100.0f, value),
        std::memory_order_relaxed
    );
}

void NoiseGate::setRelease(float value)
{
    releaseMs.store(
        juce::jlimit(5.0f, 1000.0f, value),
        std::memory_order_relaxed
    );
}

float NoiseGate::getThreshold() const
{
    return thresholdDb.load(std::memory_order_relaxed);
}

float NoiseGate::getAttack() const
{
    return attackMs.load(std::memory_order_relaxed);
}

float NoiseGate::getRelease() const
{
    return releaseMs.load(std::memory_order_relaxed);
}

void NoiseGate::processBlock(
    float* samples,
    int numSamples,
    int channel
)
{
    if (samples == nullptr || numSamples <= 0)
        return;

    if (channel < 0
        || channel >= static_cast<int>(channelStates.size()))
        return;

    auto& state = channelStates[static_cast<size_t>(channel)];

    const float threshold = juce::Decibels::decibelsToGain(
        getThreshold()
    );

    const float closeThreshold = threshold * 0.707946f;

    const float attackSeconds = getAttack() * 0.001f;
    const float releaseSeconds = getRelease() * 0.001f;

    const float attackCoefficient = static_cast<float>(
        std::exp(-1.0 / (attackSeconds * currentSampleRate))
    );

    const float releaseCoefficient = static_cast<float>(
        std::exp(-1.0 / (releaseSeconds * currentSampleRate))
    );

    for (int i = 0; i < numSamples; ++i)
    {
        const float input = samples[i];
        const float magnitude = std::abs(input);

        // Envelope detection
        const float envelopeCoefficient =
            magnitude > state.envelope
                ? attackCoefficient
                : releaseCoefficient;

        state.envelope =
            envelopeCoefficient * state.envelope
            + (1.0f - envelopeCoefficient) * magnitude;

        // Gate hysteresis
        if (!state.gateOpen && state.envelope >= threshold)
            state.gateOpen = true;

        else if (state.gateOpen
                 && state.envelope <= closeThreshold)
            state.gateOpen = false;

        const float targetGain = state.gateOpen ? 1.0f : 0.0f;

        // Smooth gain transitions
        const float gainCoefficient =
            targetGain > state.gain
                ? attackCoefficient
                : releaseCoefficient;

        state.gain =
            gainCoefficient * state.gain
            + (1.0f - gainCoefficient) * targetGain;

        samples[i] = input * state.gain;
    }
}
