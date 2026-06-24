#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>

namespace wsbridge {

enum class CanChannel : std::uint8_t {
    Channel1 = 1,
    Channel2 = 2
};

enum class CanIdType : std::uint8_t {
    Standard11,
    Extended29
};

struct CanFrame {
    static constexpr std::size_t kMaxDataLength = 8;
    static constexpr std::uint32_t kStandardIdMax = 0x7FFU;
    static constexpr std::uint32_t kExtendedIdMax = 0x1FFFFFFFU;

    CanChannel channel {CanChannel::Channel1};
    std::uint32_t id {0};
    CanIdType id_type {CanIdType::Standard11};
    std::uint8_t dlc {0};
    std::array<std::uint8_t, kMaxDataLength> data {};

    [[nodiscard]] constexpr bool is_standard() const
    {
        return id_type == CanIdType::Standard11;
    }

    [[nodiscard]] constexpr bool is_extended() const
    {
        return id_type == CanIdType::Extended29;
    }

    [[nodiscard]] constexpr bool id_in_range() const
    {
        if (is_standard()) {
            return id <= kStandardIdMax;
        }
        return id <= kExtendedIdMax;
    }

    [[nodiscard]] constexpr bool dlc_in_range() const
    {
        return dlc <= kMaxDataLength;
    }

    [[nodiscard]] constexpr bool is_valid() const
    {
        return id_in_range() && dlc_in_range();
    }
};

struct ChannelPolicy {
    bool allow_standard {true};
    bool allow_extended {true};

    [[nodiscard]] constexpr bool allows(const CanFrame& frame) const
    {
        if (frame.is_standard()) {
            return allow_standard;
        }
        return allow_extended;
    }
};

inline constexpr ChannelPolicy kExtendedOnlyPolicy {
    .allow_standard = false,
    .allow_extended = true,
};

inline constexpr ChannelPolicy kStandardOnlyPolicy {
    .allow_standard = true,
    .allow_extended = false,
};

[[nodiscard]] constexpr std::optional<ChannelPolicy> default_policy_for_channel(const CanChannel channel)
{
    switch (channel) {
    case CanChannel::Channel1:
        return kExtendedOnlyPolicy;
    case CanChannel::Channel2:
        return kStandardOnlyPolicy;
    default:
        return std::nullopt;
    }
}

} // namespace wsbridge
