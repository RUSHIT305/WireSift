#include "wiresift/decoder.hpp"

#include <array>
#include <cstddef>
#include <iostream>

namespace {

int passed = 0;
int failed = 0;

void check(bool condition, const char* name) {
    if (condition) {
        ++passed;
        std::cout << "[PASS] " << name << '\n';
    } else {
        ++failed;
        std::cout << "[FAIL] " << name << '\n';
    }
}

void test_trade() {
    using namespace wiresift;

    constexpr std::array<std::byte, 19> message{
        std::byte{1}, std::byte{0}, std::byte{19},
        std::byte{0}, std::byte{0}, std::byte{0}, std::byte{42},
        std::byte{0}, std::byte{0}, std::byte{0}, std::byte{0},
        std::byte{0}, std::byte{1}, std::byte{0x86}, std::byte{0xA0},
        std::byte{0}, std::byte{0}, std::byte{0}, std::byte{10}
    };

    Decoder decoder;
    Event event{};

    check(decoder.decode(message, event) == DecodeStatus::Ok,
          "Valid trade decodes");

    check(event.type == MessageType::Trade &&
          event.sequence == 42 &&
          event.price == 100000 &&
          event.quantity == 10,
          "Trade fields are decoded correctly");
}

void test_quote() {
    using namespace wiresift;

    constexpr std::array<std::byte, 31> message{
        std::byte{2}, std::byte{0}, std::byte{31},
        std::byte{0}, std::byte{0}, std::byte{0}, std::byte{9},

        std::byte{0}, std::byte{0}, std::byte{0}, std::byte{0},
        std::byte{0}, std::byte{0}, std::byte{0x27}, std::byte{0x10},

        std::byte{0}, std::byte{0}, std::byte{0}, std::byte{5},

        std::byte{0}, std::byte{0}, std::byte{0}, std::byte{0},
        std::byte{0}, std::byte{0}, std::byte{0x27}, std::byte{0x20},

        std::byte{0}, std::byte{0}, std::byte{0}, std::byte{8}
    };

    Decoder decoder;
    Event event{};

    check(decoder.decode(message, event) == DecodeStatus::Ok,
          "Valid quote decodes");

    check(event.sequence == 9 &&
          event.bid_price == 10000 &&
          event.bid_quantity == 5 &&
          event.ask_price == 10016 &&
          event.ask_quantity == 8,
          "Quote fields are decoded correctly");
}

void test_heartbeat() {
    using namespace wiresift;

    constexpr std::array<std::byte, 15> message{
        std::byte{3}, std::byte{0}, std::byte{15},
        std::byte{0}, std::byte{0}, std::byte{0}, std::byte{7},
        std::byte{0}, std::byte{0}, std::byte{0}, std::byte{0},
        std::byte{0}, std::byte{0}, std::byte{3}, std::byte{0xE8}
    };

    Decoder decoder;
    Event event{};

    check(decoder.decode(message, event) == DecodeStatus::Ok,
          "Valid heartbeat decodes");

    check(event.sequence == 7 && event.timestamp == 1000,
          "Heartbeat fields are decoded correctly");
}

void test_invalid_input() {
    using namespace wiresift;

    Decoder decoder;
    Event event{};

    constexpr std::array<std::byte, 3> short_header{
        std::byte{1}, std::byte{0}, std::byte{19}
    };

    constexpr std::array<std::byte, 7> unknown_type{
        std::byte{99}, std::byte{0}, std::byte{7},
        std::byte{0}, std::byte{0}, std::byte{0}, std::byte{1}
    };

    constexpr std::array<std::byte, 19> invalid_length{
        std::byte{1}, std::byte{0}, std::byte{18},
        std::byte{0}, std::byte{0}, std::byte{0}, std::byte{1},
        std::byte{0}, std::byte{0}, std::byte{0}, std::byte{0},
        std::byte{0}, std::byte{0}, std::byte{0}, std::byte{0},
        std::byte{0}, std::byte{0}, std::byte{0}, std::byte{0}
    };

    constexpr std::array<std::byte, 10> truncated_payload{
        std::byte{1}, std::byte{0}, std::byte{19},
        std::byte{0}, std::byte{0}, std::byte{0}, std::byte{1},
        std::byte{0}, std::byte{0}, std::byte{0}
    };

    constexpr std::array<std::byte, 20> trailing_data{
        std::byte{1}, std::byte{0}, std::byte{19},
        std::byte{0}, std::byte{0}, std::byte{0}, std::byte{1},
        std::byte{0}, std::byte{0}, std::byte{0}, std::byte{0},
        std::byte{0}, std::byte{1}, std::byte{0x86}, std::byte{0xA0},
        std::byte{0}, std::byte{0}, std::byte{0}, std::byte{10},
        std::byte{0}
    };

    check(decoder.decode(short_header, event) == DecodeStatus::Truncated,
          "Truncated header rejected");

    check(decoder.decode(unknown_type, event) == DecodeStatus::InvalidType,
          "Unknown message type rejected");

    check(decoder.decode(invalid_length, event) == DecodeStatus::InvalidLength,
          "Invalid declared length rejected");

    check(decoder.decode(truncated_payload, event) == DecodeStatus::Truncated,
          "Truncated payload rejected");

    check(decoder.decode(trailing_data, event) == DecodeStatus::TrailingData,
          "Trailing bytes rejected");
}

void test_output_unchanged() {
    using namespace wiresift;

    constexpr std::array<std::byte, 3> invalid_message{
        std::byte{99}, std::byte{0}, std::byte{0}
    };

    Decoder decoder;
    Event event{};
    event.sequence = 999;

    const auto status = decoder.decode(invalid_message, event);

    check(status != DecodeStatus::Ok && event.sequence == 999,
          "Failed decode leaves output unchanged");
}

} // namespace

int main() {
    test_trade();
    test_quote();
    test_heartbeat();
    test_invalid_input();
    test_output_unchanged();

    std::cout << "\n============================\n";
    std::cout << "Passed: " << passed << '\n';
    std::cout << "Failed: " << failed << '\n';

    return failed == 0 ? 0 : 1;
}
