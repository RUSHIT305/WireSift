#include "wiresift/decoder.hpp"

#include <array>
#include <cstddef>
#include <iostream>

int main() {
    using namespace wiresift;

    constexpr std::array<std::byte, 19> message{
        std::byte{0x01},
        std::byte{0x00}, std::byte{0x13},
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x2A},
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x00}, std::byte{0x01}, std::byte{0x86}, std::byte{0xA0},
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x0A}
    };

    Decoder decoder;
    Event event{};

    const auto status = decoder.decode(message, event);

    if (status != DecodeStatus::Ok) {
        std::cerr << "Decode failed. Status: "
                  << static_cast<int>(status) << '\n';
        return 1;
    }

    std::cout << "WireSift - Binary Protocol Decoder\n";
    std::cout << "-----------------------------------\n";
    std::cout << "Status: SUCCESS\n";
    std::cout << "Message: TRADE\n";
    std::cout << "Sequence: " << event.sequence << '\n';
    std::cout << "Price: " << event.price << '\n';
    std::cout << "Quantity: " << event.quantity << '\n';

    return 0;
}
