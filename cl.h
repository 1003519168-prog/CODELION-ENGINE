// cl.h — ConciseLang Zero-Clutter Single-Header C++20 SDK
// Drop cl.h next to your .cpp file and write: #include "cl.h"
#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <string>
#include <vector>

namespace cl {

struct Vec2 {
    float x = 0.0f, y = 0.0f;
    float length() const { return std::sqrt(x * x + y * y); }
};

struct Vec3 { float x = 0.0f, y = 0.0f, z = 0.0f; };

struct Color { uint8_t r = 255, g = 255, b = 255, a = 255; };

// ── Hex helper: cl::hex(0x38BDF8) ────────────────────────────────────────────
inline constexpr Color hex(uint32_t rgb, uint8_t a = 255) {
    return {
        static_cast<uint8_t>((rgb >> 16) & 0xFF),
        static_cast<uint8_t>((rgb >> 8)  & 0xFF),
        static_cast<uint8_t>(rgb & 0xFF),
        a
    };
}

// ── Expanded Color Palette ───────────────────────────────────────────────────
namespace color {
    inline constexpr Color white    = hex(0xF8FAFC);
    inline constexpr Color silver   = hex(0xCBD5E1);
    inline constexpr Color gray     = hex(0x64748B);
    inline constexpr Color slate    = hex(0x334155);
    inline constexpr Color charcoal = hex(0x1E293B);
    inline constexpr Color dark     = hex(0x0F172A);
    inline constexpr Color black    = hex(0x000000);

    inline constexpr Color red      = hex(0xEF4444);
    inline constexpr Color crimson  = hex(0xDC2626);
    inline constexpr Color rose     = hex(0xF43F5E);
    inline constexpr Color pink     = hex(0xEC4899);
    inline constexpr Color fuchsia  = hex(0xD946EF);
    inline constexpr Color purple   = hex(0xA855F7);
    inline constexpr Color violet   = hex(0x8B5CF6);
    inline constexpr Color indigo   = hex(0x6366F1);

    inline constexpr Color blue     = hex(0x3B82F6);
    inline constexpr Color sky      = hex(0x38BDF8);
    inline constexpr Color cyan     = hex(0x06B6D4);
    inline constexpr Color teal     = hex(0x14B8A6);
    inline constexpr Color emerald  = hex(0x10B981);
    inline constexpr Color green    = hex(0x22C55E);
    inline constexpr Color lime     = hex(0x84CC16);

    inline constexpr Color yellow   = hex(0xEAB308);
    inline constexpr Color amber    = hex(0xF59E0B);
    inline constexpr Color orange   = hex(0xF97316);
    inline constexpr Color brown    = hex(0x92400E);
}

// ── Extended Keys ────────────────────────────────────────────────────────────
enum class Key : int {
    None = 0,
    // Letters
    A, B, C, D, E, F, G, H, I, J, K, L, M,
    N, O, P, Q, R, S, T, U, V, W, X, Y, Z,
    // Numbers
    Num0, Num1, Num2, Num3, Num4, Num5, Num6, Num7, Num8, Num9,
    // Arrows
    Left, Right, Up, Down,
    // Action / Modifiers
    Space, Enter, Escape, Tab, Backspace,
    Shift, Ctrl, Alt,
    // Function keys
    F1, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12
};

// ── Joystick (works for virtual touch sticks & hardware thumbsticks) ─────────
struct Joystick {
    Vec2 origin{};       // Center position (for touch/virtual stick)
    Vec2 value{};        // Normalized output in [-1, 1]
    float radius = 64.0f;
    float deadzone = 0.12f;
    bool active = false;

    // Update from a raw pointer/touch position relative to origin
    Vec2 update_touch(Vec2 pointer_pos) {
        if (!active) { value = {0.0f, 0.0f}; return value; }
        float dx = (pointer_pos.x - origin.x) / radius;
        float dy = (pointer_pos.y - origin.y) / radius;
        float mag = std::sqrt(dx * dx + dy * dy);

        if (mag < deadzone) {
            value = {0.0f, 0.0f};
        } else if (mag > 1.0f) {
            value = {dx / mag, dy / mag};
        } else {
            value = {dx, dy};
        }
        return value;
    }

    // Update from raw hardware axis values in [-1, 1]
    Vec2 update_axis(float raw_x, float raw_y) {
        float mag = std::sqrt(raw_x * raw_x + raw_y * raw_y);
        if (mag < deadzone) {
            value = {0.0f, 0.0f};
        } else {
            float clamped = std::min(mag, 1.0f);
            value = {(raw_x / mag) * clamped, (raw_y / mag) * clamped};
        }
        return value;
    }

    void reset() { active = false; value = {0.0f, 0.0f}; }
};

// ── Procedural Audio ─────────────────────────────────────────────────────────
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
