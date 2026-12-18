# WireSift

**WireSift** is a compact C++20 binary protocol decoder designed to demonstrate safe, allocation-free parsing of fixed-layout market-data messages.

It uses `std::span`, explicit big-endian decoding, strict message validation, and caller-owned output structures.

## Features

- C++20 implementation
- Zero-copy input parsing using `std::span`
- Big-endian integer decoding
- Fixed-layout Trade, Quote, and Heartbeat messages
- Strict header, type, and length validation
- No dynamic allocation in the decoding path
- Output remains unchanged when decoding fails
- Unit tests, CLI demonstration, and a microbenchmark
- Cross-platform CMake build and GitHub Actions CI

## Build

```bash
cmake -S . -B build
cmake --build build --config Release
```

## Test

```bash
ctest --test-dir build -C Release --output-on-failure
```

## Run

Windows:

```powershell
.\build\Release\wiresift_demo.exe
.\build\Release\wiresift_benchmark.exe
```

Linux:

```bash
./build/wiresift_demo
./build/wiresift_benchmark
```

## Protocol

Each message contains a 7-byte header:

| Field | Size |
|---|---:|
| Message type | 1 byte |
| Total message length | 2 bytes |
| Sequence number | 4 bytes |

Supported message types:

| Type | Payload | Total size |
|---|---|---:|
| Trade | Price (`int64`) + quantity (`uint32`) | 19 bytes |
| Quote | Bid price/quantity + ask price/quantity | 31 bytes |
| Heartbeat | Timestamp (`uint64`) | 15 bytes |

All multibyte fields use network byte order (big-endian).

## Design

The decoder accepts a non-owning byte span and writes decoded values into a caller-provided `Event`.

It validates message type and exact message length before decoding. Parsing uses fixed-size integer operations and does not allocate memory or copy the input payload.

See [`docs/design.md`](docs/design.md) for the protocol layout, implementation details, complexity, and limitations.

## Benchmark

The included benchmark runs five million Trade message decodes. Results are hardware- and compiler-dependent; it is intended as a basic performance sanity check, not a rigorous benchmark.

## Scope and limitations

WireSift is an educational custom-protocol decoder, not an implementation of an exchange protocol.

- Decodes one complete message per call.
- Does not implement TCP/UDP networking or stream reassembly.
- Does not perform cross-message sequence validation.
- Does not support variable-length messages or dynamic schemas.

## License

MIT
