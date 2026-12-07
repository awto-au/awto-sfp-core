# peerwatch

Peer-liveness rule shared by `awto-tl-st1008f` and `awto-unifi-us48` (and `awto-unvr` later). Decision: awto-au/awto-unifi-us48#198, awto-tl-st1008f#206 / #200.

## Why here
- Interim home: this repo is already the vendored shared area (copy + drift check, `sync_shared.py check|stage`).
- Move to its own repo or awto-dan if it outgrows the SFP scope.

## Rule
- Link state is the primary liveness signal.
- Rx-silence (no rx frames) counts as a hang only on a port with a known periodic sender (heartbeat below), threshold `RX_SILENCE_S` (>= 3-4x the sender interval).
- A quiet port with no heartbeat is exempt; it must never be reset on rx-silence alone (sw2-lan3 / US-48 ge1: reset every ~25 s, st1008f#206).

## Heartbeat
- Default: `lldpd`, tx 1 s, hold 4 (dead peer ~4 s). 1 s is the floor: 802.1AB range is 1..3600 s.
- Opt-in per port, off by default:
  - RSTP hello 1 s (needs `mstpd`; kernel bridge STP is 802.1D; never on a mgmt port by default).
  - LACP fast 1 s (needs bonding 802.3ad; the peer must speak it).

## Files
- `peerwatch.conf`: knob defaults, plain `key=value`.
- Core stays distro-neutral: plain config + small script, no uci/procd/OpenWrt.
- Consumers wrap it: st1008f as an OpenWrt feed + uci mapping; us48 installs the files from `scripts/build_rootfs.py`.
- Module-specific parts (DDM temperature, SFP hang reset) stay in the consumer repo.

## Status
- Scaffold only: config + README. The rx-silence script is not written.
