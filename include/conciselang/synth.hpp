#pragma once
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <string>
#include <vector>

namespace conciselang {

inline std::vector<int16_t> generate_pcm(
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
        const float freq = f0 + (f1 - f0) * t;
        phase += 6.2831853f * freq / sample_rate;

        float s = 0.0f;
        if (wave == "square")        s = (std::sin(phase) >= 0.0f) ? 1.0f : -1.0f;
        else if (wave == "triangle") s = 0.63661977f * std::asin(std::sin(phase));
        else if (wave == "noise")    s = (static_cast<float>(std::rand()) / RAND_MAX) * 2.0f - 1.0f;
        else                         s = std::sin(phase);

        const float env = 1.0f - t;
        pcm[i] = static_cast<int16_t>(s * env * volume * 32767.0f);
    }
    return pcm;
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

} // namespace conciselang
