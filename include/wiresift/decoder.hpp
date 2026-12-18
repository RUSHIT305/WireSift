#pragma once

#include <cstddef>
#include <cstdint>
#include <span>

namespace wiresift {

enum class MessageType : std::uint8_t {
    Trade = 1,
    Quote = 2,
    Heartbeat = 3
};

enum class DecodeStatus {
    Ok,
    Truncated,
    InvalidType,
    InvalidLength,
    TrailingData
};

struct Event {
    MessageType type{};
    std::uint32_t sequence{};

    std::int64_t price{};
    std::uint32_t quantity{};

    std::int64_t bid_price{};
    std::uint32_t bid_quantity{};

    std::int64_t ask_price{};
    std::uint32_t ask_quantity{};

    std::uint64_t timestamp{};
};

class Decoder {
public:
    [[nodiscard]] DecodeStatus decode(
        std::span<const std::byte> input,
        Event& output
    ) const noexcept;
};

} // namespace wiresift
