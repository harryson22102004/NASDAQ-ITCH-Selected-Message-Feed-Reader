# NASDAQ ITCH Selected-Message Feed Reader (C++)

A compact C++20 binary framing and selected-message decoder for length-prefixed TotalView-ITCH-style messages. The project focuses on byte-level parsing, endian-safe field extraction, bounds validation, and repeatable parser tests.

## Included
- 2-byte big-endian message length framing.
- Selected decoders for Add Order (A/F), Execute (E/C), Cancel (X), Delete (D), Replace (U) and Trade (P) messages.
- Big-endian 16/32/48/64-bit helpers and fixed-width stock-symbol decoding.
- Unknown-message handling that skips safely using the outer frame length.
- Synthetic frame test for Add Order parsing.

## Build
```sh
make
make test
./itch_reader path/to/itch-message-stream.bin
```

## Data
LOBSTER provides sample message/order-book data derived from NASDAQ Historical TotalView-ITCH sample data. See https://lobsterdata.com/info/DataSamples.php and review source terms and format before using. This parser expects a stream of 2-byte big-endian lengths followed by message bytes; validate the source container/header convention before feeding it.

## Limitations
This is not a complete ITCH 5.0 implementation. Message lengths and offsets are limited to the listed subset and should be checked against the licensed official protocol specification for production use. It does not reconstruct a full order book or handle all message families, sequence gaps, stock-directory state, trading-status state or all timestamp semantics. No throughput or latency claim is made without local measurement.
