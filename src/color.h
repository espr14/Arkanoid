#pragma once

#include <cstdint>

/// A simple RGB color representation with conversions to/from packed 32-bit values.
///
/// The 32-bit format used here is 0xRRGGBB.
class Color {
public:
    /// Red channel value (0-255).
    uint8_t r;

    /// Green channel value (0-255).
    uint8_t g;

    /// Blue channel value (0-255).
    uint8_t b;

    /// Default to black.
    constexpr Color() noexcept : r(0), g(0), b(0) {}

    /// Construct a color from individual 8-bit components.
    constexpr Color(uint8_t red, uint8_t green, uint8_t blue) noexcept
        : r(red), g(green), b(blue) {}

    /// Construct a color from a packed 32-bit RGB value.
    ///
    /// The expected format is 0xRRGGBB.
    explicit constexpr Color(uint32_t rgb) noexcept
        : r(static_cast<uint8_t>((rgb >> 16) & 0xFF)),
          g(static_cast<uint8_t>((rgb >> 8) & 0xFF)),
          b(static_cast<uint8_t>(rgb & 0xFF)) {}

    /// Convert the color to a packed 32-bit RGB value.
    constexpr uint32_t to_uint32() const noexcept {
        return (static_cast<uint32_t>(r) << 16) |
               (static_cast<uint32_t>(g) << 8) |
               static_cast<uint32_t>(b);
    }

    /// Create a Color from a packed 32-bit RGB value.
    static constexpr Color from_uint32(uint32_t rgb) noexcept {
        return Color(rgb);
    }

    /// Compare two colors for equality.
    constexpr bool operator==(const Color& other) const noexcept {
        return r == other.r && g == other.g && b == other.b;
    }

    /// Compare two colors for inequality.
    constexpr bool operator!=(const Color& other) const noexcept {
        return !(*this == other);
    }
};
