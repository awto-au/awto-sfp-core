# sfpwatch

Runtime SFP module watch, plain POSIX sh (busybox ash ok), shared by `awto-unifi-us48` (and `awto-tl-st1008f` later). Decision: awto-au/awto-unifi-us48#139.

## Rule
- Temperature (every 60 s): WARN >= 90 %, ERR >= 100 % of the module's rated temperature (own `temp1_crit` if 40..110 C, else 70 C); edge-triggered, 5 % hysteresis, reminder every 10 cycles.
- Link (every 5 s, reset after 3 checks = 15 s), admin-up ports only:
  - carrier up but copper-SFP PHY unreadable
  - RX light (`power2_input` >= 5 uW) but no carrier on a fibre port
  - reset = `ip link set <p> down; up`, spaced 15 s; skipped while the port carries the only carrier-up path of the default-route bridge
- No trigger on rx packet counts (peerwatch rule, awto-tl-st1008f#206).

## Files
- `sfpwatch`: the script (`once`, `dry-run` args).
- `sfpwatch.conf`: knob defaults. The consumer ships its own `/etc/sfpwatch.conf` with `SFPWATCH_PORTS`.
- Test hooks: `SFPWATCH_ROOT` (mock sysfs), `SFPWATCH_STATE`, `SFPWATCH_NOW`, `SFPWATCH_LOGFILE`, `SFPWATCH_CONF`.
- Host test: `awto-unifi-us48/scripts/test_sfpwatch.py` (mock sysfs, fake `ip`, injected clock).

## Consumers
- us48: `build_rootfs.py` installs `/usr/sbin/sfpwatch` from here; `S08us48-sfpwatch` starts it with `/etc/sfpwatch.conf` for xe49..xe52.
- st1008f keeps its own `st1008f-sfpwatch` (lan* naming, uci); moving it onto this core is open.
