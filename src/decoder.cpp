#include "wiresift/decoder.hpp"

#include <bit>

namespace wiresift {
namespace {

constexpr std::size_t HEADER_SIZE = 7;

std::uint16_t read_u16(std::span<const std::byte> data, std::size_t offset) noexcept {
    return (static_cast<std::uint16_t>(std::to_integer<std::uint8_t>(data[offset])) << 8)
         | static_cast<std::uint16_t>(std::to_integer<std::uint8_t>(data[offset + 1]));
}

std::uint32_t read_u32(std::span<const std::byte> data, std::size_t offset) noexcept {
    std::uint32_t value = 0;
    for (std::size_t i = 0; i < 4; ++i) {
        value = (value << 8) | std::to_integer<std::uint8_t>(data[offset + i]);
    }
    return value;
}

std::uint64_t read_u64(std::span<const std::byte> data, std::size_t offset) noexcept {
    std::uint64_t value = 0;
    for (std::size_t i = 0; i < 8; ++i) {
        value = (value << 8) | std::to_integer<std::uint8_t>(data[offset + i]);
    }
    return value;
}

} // namespace

DecodeStatus Decoder::decode(
    std::span<const std::byte> input,
    Event& output
) const noexcept {
    if (input.size() < HEADER_SIZE) {
        return DecodeStatus::Truncated;
    }

    const auto raw_type = std::to_integer<std::uint8_t>(input[0]);
    const auto declared_length = read_u16(input, 1);
    const auto sequence = read_u32(input, 3);

    MessageType type{};

    switch (raw_type) {
        case 1: type = MessageType::Trade; break;
        case 2: type = MessageType::Quote; break;
        case 3: type = MessageType::Heartbeat; break;
        default: return DecodeStatus::InvalidType;
    }

    std::size_t expected_length = 0;

    switch (type) {
        case MessageType::Trade:     expected_length = 19; break;
        case MessageType::Quote:     expected_length = 31; break;
        case MessageType::Heartbeat: expected_length = 15; break;
    }

    if (declared_length != expected_length) {
        return DecodeStatus::InvalidLength;
    }

    if (input.size() < declared_length) {
        return DecodeStatus::Truncated;
    }

    if (input.size() > declared_length) {
        return DecodeStatus::TrailingData;
    }

    Event decoded{};
    decoded.type = type;
    decoded.sequence = sequence;

    switch (type) {
        case MessageType::Trade:
            decoded.price = std::bit_cast<std::int64_t>(read_u64(input, 7));
            decoded.quantity = read_u32(input, 15);
            break;

        case MessageType::Quote:
            decoded.bid_price = std::bit_cast<std::int64_t>(read_u64(input, 7));
            decoded.bid_quantity = read_u32(input, 15);
            decoded.ask_price = std::bit_cast<std::int64_t>(read_u64(input, 19));
            decoded.ask_quantity = read_u32(input, 27);
            break;

        case MessageType::Heartbeat:
            decoded.timestamp = read_u64(input, 7);
            break;
    }

    output = decoded;
    return DecodeStatus::Ok;
}

} // namespace wiresift
