#pragma once
// Conscise Engine Darkslate Palette & Axmol Alias Wrappers
namespace color {
    struct RGBA { int r, g, b, a; };
    inline constexpr RGBA deep_slate = {15, 23, 42, 255};   // #0F172A
    inline constexpr RGBA slate      = {30, 41, 59, 255};   // #1E293B
    inline constexpr RGBA border     = {51, 65, 85, 255};   // #334155
    inline constexpr RGBA text       = {248, 250, 252, 255};// #F8FAFC
    inline constexpr RGBA accent     = {56, 189, 248, 255}; // #38BDF8
    inline constexpr RGBA white      = {255, 255, 255, 255};
}
