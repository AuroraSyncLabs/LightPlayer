# Regressions caught by the tests

A bug fix starts with a test that fails before the fix ([testing policy](testing-policy.md#conventions)).
Each bug a test caught is logged here: what was broken, the test that detected it, the date and the failing output.

| Date       | What was broken                                                                       | Detected by                                                 | Issue                                                          | Fix       |
|------------|---------------------------------------------------------------------------------------|-------------------------------------------------------------|----------------------------------------------------------------|-----------|
| 2026-11-06 | Color-accurate mixing lowers FlameWarm or SkyBlue when the brightness rises           | [`higher brightness never lowers a level`][control]         | [#55](https://github.com/AuroraSyncLabs/LightPlayer/issues/55) | Open      |
| 2026-12-15 | `light_control_validate_command()` does not return `-EINVAL` on every `NULL` payload | [`validate rejects a NULL payload`][control]                | [#31](https://github.com/AuroraSyncLabs/LightPlayer/issues/31) | `1c1967e` |
| 2026-12-15 | A second `light_player_module_init()` leaks a timer                                   | [`second init keeps the timer and loses no memory`][player] | [#32](https://github.com/AuroraSyncLabs/LightPlayer/issues/32) | `b9d4b29` |

## 1. A higher brightness lowers a level (#55)

- **Broken**: `mix_global_color_accurate()` rounds each component on its own after the brightness scaling, so the
  red or blue boost jumps between 0 and one step as the brightness rises. A scan of 1.9 million colors finds a drop
  for 63% of them, up to 517 counts.
- **Detected**: on 2026-11-06, while writing the test for #26: it failed on mixed colors. Mixing policies are
  maintainers only and need a check on hardware, so the test kept to white, red and blue until #55 was fixed.
- **Output**: reproduced on 2026-12-15 at `756fa5a` (linux), with orange (255, 128, 0) added to the colors of the test.
  A level drops from 40 to 39 counts:

```
test/test_light_control.c:106:higher brightness never lowers a level:FAIL: Expected 39 to be greater than or equal to 40. Function [light_control]
```

- **Fix**: `apply_brightness()` keeps `component * brightness` unrounded and interpolates the sRGB table, in 1/255
  linear counts. `mix_global_color_accurate()` computes the boosts and the bases from these values and rounds each
  once, at the end, as suggested in the issue. The test now also covers orange, rgb (242, 0, 243) and
  rgb (243, 242, 0). A host scan of every (dominant, larger other) pair at every brightness finds no drop in any
  mode, with the default gains and four other sets. Before the fix, 30,524 of the 32,640 pairs had one, up to
  517 counts.

## 2. A `NULL` payload is not always rejected (#31)

- **Broken**: PR #45 (`6c1fb7c`) checks the pointer after the length, so `light_control_validate_command(NULL, 0)`
  returns `-EMSGSIZE`. Without that check, a `NULL` payload with a length crashes the device.
- **Detected**: on 2026-12-15, by the test written before the fix (`a3f002d`). `EMSGSIZE` is 90 in glibc and 122 in
  newlib:

```
# linux
test/test_light_control.c:121:validate rejects a NULL payload:FAIL: Expected -22 Was -90. Function [light_control]
# QEMU esp32c3
test/test_light_control.c:121:validate rejects a NULL payload:FAIL: Expected -22 Was -122. Function [light_control]
```

  With `6c1fb7c` reverted, the same test crashes in `light_control_validate_command()` (`light_control.c:462`,
  from `addr2line`). On QEMU, `MTVAL` 0 is the read at address 0:

```
# linux
Running validate rejects a NULL payload...
ERROR: Segmentation Fault, here's your backtrace:
# QEMU esp32c3
Running validate rejects a NULL payload...
Guru Meditation Error: Core  0 panic'ed (Load access fault). Exception was unhandled.
MSTATUS : 0x00001880  MTVEC   : 0x40380001  MCAUSE  : 0x00000005  MTVAL   : 0x00000000
```

- **Fix**: `1c1967e` checks the pointer first. The test passes on QEMU and linux.

## 3. A second init leaks a timer (#32)

- **Broken**: `light_player_module_init()` creates a new `esp_timer` on each call and loses the previous one.
- **Detected**: on 2026-12-15, by the test written before the fix (`89a33f2`, QEMU only: no `esp_timer` on linux).
  It measures the free heap around a second call, which loses 36 bytes:

```
test/test_light_player.c:121:second init keeps the timer and loses no memory:FAIL: Expected 328332 Was 328296. Function [light_player]
```

- **Fix**: `b9d4b29` keeps the timer and only replaces the step callback. The test passes on QEMU.

[control]: ../../aurorasync_light_player/test/test_light_control.c
[player]: ../../aurorasync_light_player/test/test_light_player.c
