# Protocol scope

This parser is a selected-message educational subset. It expects 2-byte big-endian framing with message bytes following the length field. Verify the licensed TotalView-ITCH specification and the exact data vendor/container format before using real files.

Implemented message families in the current reader are a subset of System Event, Add Order, Execute, Cancel, Delete, Replace, Trade and Cross Trade framing. Decoding is partial for selected fields. A production reader must validate every message length/offset, sequence number, stock directory, trading state, timestamps and all supported message families. Synthetic parser tests do not establish conformance to the exchange specification.
