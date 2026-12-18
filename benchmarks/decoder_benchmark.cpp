#include "wiresift/decoder.hpp"

#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iostream>

int main() {
    using namespace wiresift;

    constexpr std::array<std::byte, 19> message{
        std::byte{1}, std::byte{0}, std::byte{19},
        std::byte{0}, std::byte{0}, std::byte{0}, std::byte{42},
        std::byte{0}, std::byte{0}, std::byte{0}, std::byte{0},
        std::byte{0}, std::byte{1}, std::byte{0x86}, std::byte{0xA0},
        std::byte{0}, std::byte{0}, std::byte{0}, std::byte{10}
    };

    constexpr std::uint64_t iterations = 5'000'000;

    Decoder decoder;
    Event event{};
    std::uint64_t checksum = 0;

    const auto start = std::chrono::steady_clock::now();

    for (std::uint64_t i = 0; i < iterations; ++i) {
        if (decoder.decode(message, event) != DecodeStatus::Ok) {
            std::cerr << "Unexpected decode failure\n";
            return 1;
        }

        checksum += event.sequence;
    }

    const auto end = std::chrono::steady_clock::now();

    const auto elapsed =
        std::chrono::duration<double>(end - start).count();

    std::cout << "WireSift decoder benchmark\n";
    std::cout << "Iterations: " << iterations << '\n';
    std::cout << "Elapsed: " << elapsed << " seconds\n";
    std::cout << "Throughput: "
              << static_cast<double>(iterations) / elapsed
              << " messages/second\n";
    std::cout << "Checksum: " << checksum << '\n';

    return 0;
}
