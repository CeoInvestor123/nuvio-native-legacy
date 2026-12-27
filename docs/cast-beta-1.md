# Nuvio Cast Beta 1 — Legacy

Baseline v2.1.0 (645b923). The first code change adds a standalone bounded receiver command decoder and replay checks. It is **not yet connected to the network, UI, or playback**.

The existing player_abrir API binds playback to a catalog index; directly passing an arbitrary URL with an unrelated index could corrupt tracking or bypass profile restrictions. The receiver should resolve an approved media ID in the active profile and use the app's normal playback entrance. The future pairing screen should require confirmation on the TV, generate a short-lived cryptographically random session token and use a confidential authenticated channel. Only after an accepted command may the sequence advance; all playback dispatch must occur on the app's main thread. No changes to existing profile selection or PIN enforcement.

Run the standalone validation test: `cc -std=c11 -Wall -Wextra -Werror src/cast_beta_protocol.c tests/cast_beta_protocol.c -o /tmp/cast_beta_protocol && /tmp/cast_beta_protocol`.

Remaining: integrate pairing, LAN discovery, receiver lifecycle and authorized playback dispatch; mobile adapter; Tizen package rebuild and physical test on Freestyle Gen 2 and Samsung TV. Roku is a separate experimental receiver, and DLNA requires a compatible native target.
