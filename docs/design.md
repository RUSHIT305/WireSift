# WireSift Protocol Design

## 1. Overview

WireSift is a compact C++20 binary market-data protocol decoder.

It decodes one complete message per call using `std::span<const std::byte>`.
The decoder does not own or copy the input buffer.

The protocol is custom and educational; it is not an implementation of an exchange-standard protocol.

## 2. Common Header

Every message starts with a 7-byte header.

| Offset | Size | Field | Description |
|---|---:|---|---|
| 0 | 1 byte | Type | Message type |
| 1 | 2 bytes | Length | Total message length |
| 3 | 4 bytes | Sequence | Message sequence number |

All multi-byte integers use big-endian byte order.

## 3. Message Types

### Trade — Type 1

Total length: 19 bytes.

| Offset | Size | Field |
|---|---:|---|
| 0 | 1 | Type |
| 1 | 2 | Length |
| 3 | 4 | Sequence |
| 7 | 8 | Price (signed 64-bit) |
| 15 | 4 | Quantity (unsigned 32-bit) |

### Quote — Type 2

Total length: 31 bytes.

| Offset | Size | Field |
|---|---:|---|
| 0 | 1 | Type |
| 1 | 2 | Length |
| 3 | 4 | Sequence |
| 7 | 8 | Bid price |
| 15 | 4 | Bid quantity |
| 19 | 8 | Ask price |
| 27 | 4 | Ask quantity |

Prices are signed 64-bit integers. Quantities are unsigned 32-bit integers.

### Heartbeat — Type 3

Total length: 15 bytes.

| Offset | Size | Field |
|---|---:|---|
| 0 | 1 | Type |
| 1 | 2 | Length |
| 3 | 4 | Sequence |
| 7 | 8 | Timestamp |

## 4. Decoder Behaviour

The decoder:

- Checks that the complete header is available.
- Rejects unknown message types.
- Validates the declared length against the message type.
- Rejects truncated payloads and trailing bytes.
- Decodes into a local Event and updates the caller's output only on success.
- Uses fixed-size fields and does not dynamically allocate memory in the decode path.

## 5. Memory and Complexity

- Input is accessed through a non-owning `std::span`.
- No intermediate payload buffer is created.
- The decoded result is written into caller-owned storage.
- Time complexity: O(1), since message sizes are fixed and bounded.
- Auxiliary space: O(1).

## 6. Scope and Limitations

WireSift is deliberately small.

It does not implement:

- TCP or UDP networking.
- Stream framing or partial-message reassembly.
- Sequence tracking across messages.
- Dynamic message schemas.
- Exchange-specific protocol compatibility.

The caller must provide exactly one complete message to each decode call.
