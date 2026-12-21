// cl.h — ConciseLang Zero-Clutter Single-Header C++20 SDK
// Drop cl.h next to your .cpp file and write: #include "cl.h"
#pragma once

#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <string>
#include <vector>

namespace cl {

struct Vec2 { float x = 0.0f, y = 0.0f; };
struct Vec3 { float x = 0.0f, y = 0.0f, z = 0.0f; };
struct Color { uint8_t r = 255, g = 255, b = 255, a = 255; };

inline std::vector<int16_t> beep(
    const std::string& wave,
    float f0,
    float f1,
    float duration_s,
    float volume = 0.35f,
    int sample_rate = 44100
) {
    if (duration_s <= 0.0f) return {};
    const int frames = static_cast<int>(sample_rate * duration_s);
    std::vector<int16_t> pcm(frames);
    float phase = 0.0f;

    for (int i = 0; i < frames; ++i) {
        const float t = static_cast<float>(i) / frames;
        phase += 6.2831853f * (f0 + (f1 - f0) * t) / sample_rate;

        float s = 0.0f;
        if (wave == "square")        s = (std::sin(phase) >= 0.0f) ? 1.0f : -1.0f;
        else if (wave == "triangle") s = 0.63661977f * std::asin(std::sin(phase));
        else if (wave == "noise")    s = (static_cast<float>(std::rand()) / RAND_MAX) * 2.0f - 1.0f;
        else                         s = std::sin(phase);

        pcm[i] = static_cast<int16_t>(s * (1.0f - t) * volume * 32767.0f);
    }
    return pcm;
}

inline std::vector<int16_t> noise(float duration_s, float volume = 0.4f) {
    return beep("noise", 120.0f, 40.0f, duration_s, volume);
}

inline std::vector<int16_t> sfx(const std::string& preset) {
    if (preset == "jump") return beep("square", 220.0f, 660.0f, 0.14f, 0.35f);
    if (preset == "coin") return beep("sine", 880.0f, 1320.0f, 0.12f, 0.35f);
    if (preset == "hit")  return beep("noise", 120.0f, 40.0f, 0.20f, 0.45f);
    return beep("sine", 440.0f, 440.0f, 0.10f, 0.30f);
}

inline bool write_wav(const std::string& path, const std::vector<int16_t>& pcm, int sample_rate = 44100) {
    std::ofstream out(path, std::ios::binary);
    if (!out) return false;

    const uint32_t data_bytes = static_cast<uint32_t>(pcm.size() * sizeof(int16_t));
    const uint32_t riff_size = 36 + data_bytes;
    const uint32_t byte_rate = sample_rate * 2;
    const uint32_t sr = sample_rate;
    const uint32_t sub1 = 16;
    const uint16_t fmt = 1, ch = 1, block_align = 2, bps = 16;

    out.write("RIFF", 4);     out.write(reinterpret_cast<const char*>(&riff_size), 4);
    out.write("WAVEfmt ", 8); out.write(reinterpret_cast<const char*>(&sub1), 4);
    out.write(reinterpret_cast<const char*>(&fmt), 2);
    out.write(reinterpret_cast<const char*>(&ch), 2);
    out.write(reinterpret_cast<const char*>(&sr), 4);
    out.write(reinterpret_cast<const char*>(&byte_rate), 4);
    out.write(reinterpret_cast<const char*>(&block_align), 2);
    out.write(reinterpret_cast<const char*>(&bps), 2);
    out.write("data", 4);     out.write(reinterpret_cast<const char*>(&data_bytes), 4);
    out.write(reinterpret_cast<const char*>(pcm.data()), data_bytes);
    return true;
}

} // namespace cl
