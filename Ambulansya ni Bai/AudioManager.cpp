#include "AudioManager.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

namespace {
    constexpr unsigned int SAMPLE_RATE = 44100;
    constexpr float TWO_PI = 6.2831853f;

    bool makeBuffer(sf::SoundBuffer& buf, const std::vector<std::int16_t>& samples)
    {
        return buf.loadFromSamples(
            samples.data(),
            samples.size(),
            1,
            SAMPLE_RATE,
            { sf::SoundChannel::Mono }
        );
    }

    std::int16_t toSample(float v)
    {
        return static_cast<std::int16_t>(std::clamp(v, -1.0f, 1.0f) * 32000.0f);
    }
}

bool AudioManager::init()
{

    {
        const std::size_t n = static_cast<std::size_t>(SAMPLE_RATE * 0.90f);
        std::vector<std::int16_t> s(n);
        float phase = 0.0f;
        for (std::size_t i = 0; i < n; ++i) {
            const float t = static_cast<float>(i) / SAMPLE_RATE;
            const float sweep = 0.5f - 0.5f * std::cos(TWO_PI * (t / 0.90f));
            const float freq = 560.0f + 240.0f * sweep;
            phase += TWO_PI * freq / SAMPLE_RATE;
            const float wave = 0.65f * std::sin(phase) + 0.25f * std::sin(phase * 2.0f);
            s[i] = toSample(wave * 0.35f);
        }
        if (!makeBuffer(sirenBuf, s)) return false;
        sirenSound.emplace(sirenBuf);
        sirenSound->setLooping(true);
        sirenSound->setVolume(28.0f);
    }

    {
        const std::size_t n = static_cast<std::size_t>(SAMPLE_RATE * 0.45f);
        std::vector<std::int16_t> s(n);
        unsigned int rng = 0x12345678u;
        float phase = 0.0f;
        float lp = 0.0f;
        for (std::size_t i = 0; i < n; ++i) {
            const float p = static_cast<float>(i) / n;
            const float env = std::sin(3.1415926f * p);
            rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5;
            const float white = (static_cast<float>(rng & 0xFFFFu) / 32768.0f) - 1.0f;
            lp += (white - lp) * 0.18f;
            const float freq = 240.0f + 620.0f * p;
            phase += TWO_PI * freq / SAMPLE_RATE;
            const float tone = std::sin(phase) * 0.3f;
            s[i] = toSample((lp * 0.7f + tone) * env * 0.65f);
        }
        if (!makeBuffer(turboBuf, s)) return false;
        turboSound.emplace(turboBuf);
        turboSound->setVolume(55.0f);
    }

    {
        const std::size_t n = static_cast<std::size_t>(SAMPLE_RATE * 0.22f);
        std::vector<std::int16_t> s(n);
        unsigned int rng = 0x9E3779B9u;
        float phase = 0.0f;
        for (std::size_t i = 0; i < n; ++i) {
            const float p = static_cast<float>(i) / n;
            const float env = std::exp(-p * 9.0f);
            const float freq = 145.0f * (1.0f - p * 0.7f);
            phase += TWO_PI * freq / SAMPLE_RATE;
            rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5;
            const float noise = (static_cast<float>(rng & 0xFFFFu) / 32768.0f) - 1.0f;
            s[i] = toSample((std::sin(phase) * 0.75f + noise * 0.35f) * env * 0.85f);
        }
        if (!makeBuffer(crashBuf, s)) return false;
        crashSound.emplace(crashBuf);
        crashSound->setVolume(65.0f);
    }

    {
        const std::size_t n = static_cast<std::size_t>(SAMPLE_RATE * 0.14f);
        std::vector<std::int16_t> s(n);
        float phase = 0.0f;
        for (std::size_t i = 0; i < n; ++i) {
            const float p = static_cast<float>(i) / n;
            const float env = std::sin(3.1415926f * p);
            const float freq = (p < 0.45f) ? 660.0f : 990.0f;
            phase += TWO_PI * freq / SAMPLE_RATE;
            s[i] = toSample(std::sin(phase) * env * 0.45f);
        }
        if (!makeBuffer(nearMissBuf, s)) return false;
        nearMissSound.emplace(nearMissBuf);
        nearMissSound->setVolume(45.0f);
    }

    {
        const std::size_t n = static_cast<std::size_t>(SAMPLE_RATE * 0.24f);
        std::vector<std::int16_t> s(n);
        float phase = 0.0f;
        for (std::size_t i = 0; i < n; ++i) {
            const float p = static_cast<float>(i) / n;
            const float env = std::min(1.0f, p * 12.0f) * (1.0f - p);
            const float freq = (p < 0.5f) ? 523.25f : 783.99f;
            phase += TWO_PI * freq / SAMPLE_RATE;
            s[i] = toSample(std::sin(phase) * env * 0.5f);
        }
        if (!makeBuffer(pickupBuf, s)) return false;
        pickupSound.emplace(pickupBuf);
        pickupSound->setVolume(50.0f);
    }

    {
        const std::size_t n = static_cast<std::size_t>(SAMPLE_RATE * 0.40f);
        std::vector<std::int16_t> s(n);
        float phase = 0.0f;
        for (std::size_t i = 0; i < n; ++i) {
            const float p = static_cast<float>(i) / n;
            const float env = std::min(1.0f, p * 15.0f) * (1.0f - p * 0.8f);
            const float freq = (p < 0.33f) ? 523.25f : (p < 0.66f) ? 659.25f : 1046.5f;
            phase += TWO_PI * freq / SAMPLE_RATE;
            s[i] = toSample((std::sin(phase) * 0.7f + std::sin(phase * 2.0f) * 0.2f) * env * 0.5f);
        }
        if (!makeBuffer(deliverBuf, s)) return false;
        deliverSound.emplace(deliverBuf);
        deliverSound->setVolume(55.0f);
    }

    {
        const std::size_t n = static_cast<std::size_t>(SAMPLE_RATE * 0.10f);
        std::vector<std::int16_t> s(n);
        float phase = 0.0f;
        for (std::size_t i = 0; i < n; ++i) {
            const float p = static_cast<float>(i) / n;
            const float env = std::sin(3.1415926f * p);
            phase += TWO_PI * 920.0f / SAMPLE_RATE;
            s[i] = toSample(std::sin(phase) * env * 0.4f);
        }
        if (!makeBuffer(beepBuf, s)) return false;
        beepSound.emplace(beepBuf);
        beepSound->setVolume(32.0f);
    }

    initialized = true;
    return true;
}

void AudioManager::updateSiren(bool active)
{
    if (!initialized || !sirenSound) return;
    const bool playing = (sirenSound->getStatus() == sf::SoundSource::Status::Playing);
    if (active && !playing)
        sirenSound->play();
    else if (!active && playing)
        sirenSound->stop();
}

void AudioManager::playTurbo()
{
    if (!initialized || !turboSound) return;
    turboSound->play();
}

void AudioManager::playCrash()
{
    if (!initialized || !crashSound) return;
    crashSound->play();
}

void AudioManager::playNearMiss(int flowMultiplier)
{
    if (!initialized || !nearMissSound) return;
    nearMissSound->setPitch(1.0f + 0.12f * static_cast<float>(std::clamp(flowMultiplier - 1, 0, 4)));
    nearMissSound->play();
}

void AudioManager::playPickup()
{
    if (!initialized || !pickupSound) return;
    pickupSound->play();
}

void AudioManager::playDeliver()
{
    if (!initialized || !deliverSound) return;
    deliverSound->play();
}

void AudioManager::playMonitorBeep()
{
    if (!initialized || !beepSound) return;
    beepSound->play();
}
