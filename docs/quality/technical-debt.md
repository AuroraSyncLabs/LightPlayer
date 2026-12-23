# Technical debt log

Last updated on 2026-12-23. What we know we should fix, why it is not done, and roughly what it would cost.
The figures come from the [final quality measurement](final-2026-12-23.md).

Costs use the [issue sizes](../../CONTRIBUTING.md#issue-size) of the contributing guide: XS is less than a day, S a day,
M 2 to 3 days, L 4 to 7 days. They are estimates, made before starting the work.

## Light player

### Code

| # | What to fix                                                                                                                                                            | Why it is not done                                                         | Cost | Tracking                                   |
|---|------------------------------------------------------------------------------------------------------------------------------------------------------------------------|----------------------------------------------------------------------------|------|--------------------------------------------|
| 1 | `light_control_apply_command()` and the `light_control_set_*()` setters check nothing: a `NULL` state crashes, and a payload not validated first is read past its end. | Calling `light_control_validate_command()` first is the documented use.    | S    | [Known gaps](error-handling.md#known-gaps) |
| 2 | `light_seq_clear()`, `light_seq_is_active()` and `light_seq_request_stop()` crash on a `NULL` player.                                                                  | Found on 2026-12-15, while documenting the error handling.                 | XS   | [Known gaps](error-handling.md#known-gaps) |
| 3 | `light_seq_start()`, `light_seq_start_from_frame()` and `light_seq_step()` reject a `NULL` argument without a log.                                                     | Found at the same time.                                                    | XS   | [Known gaps](error-handling.md#known-gaps) |
| 4 | After a failed `esp_timer_start_once()`, the sequence stays active with no step pending.                                                                               | Chosen: no automatic retry, the application can schedule the player again. | S    | [Known gaps](error-handling.md#known-gaps) |
| 5 | 8 clang-tidy findings are tolerated.                                                                                                                                   | The limit in CI stops new ones. These 8 date from the baseline.            | XS   | `MAX_WARNINGS` in CI                       |
| 6 | The LEDC driver setup uses `intr_type`, deprecated in ESP-IDF.                                                                                                         | It still builds without a warning.                                         | XS   | None                                       |

### Tests and CI

| #  | What to fix                                                                     | Why it is not done                                                                                  | Cost      | Tracking                                                     |
|----|---------------------------------------------------------------------------------|-----------------------------------------------------------------------------------------------------|-----------|--------------------------------------------------------------|
| 7  | Two GitHub Actions are behind their latest version.                             | The update is approved, not merged.                                                                 | XS        | [#61](https://github.com/AuroraSyncLabs/LightPlayer/pull/61) |
| 8  | No coverage threshold blocks a merge.                                           | Planned once the critical path was tested. It has been since 2026-11-06, the threshold was not set. | XS        | [Testing policy](testing-policy.md#coverage-target)          |
| 9  | `light_player.c` counts for 0% of coverage: 43 lines, against 24 on 2026-11-06. | ESP-IDF has no `esp_timer` on the linux target. It needs a fake timer.                              | M, 3 days | None                                                         |
| 10 | Failures of the LEDC driver and of the timer are never tested.                  | It needs fakes of both services. Doing it with item 9 shares the fake timer.                        | M, 3 days | None                                                         |
| 11 | The light itself (colors, smoothness, flicker) is only checked by eye.          | It needs a light sensor or an oscilloscope.                                                         | L, 5 days | None                                                         |

## BleOTA

| #  | What to fix                                                                                                             | Why it is not done                                                                           | Cost      | Tracking                                                      |
|----|-------------------------------------------------------------------------------------------------------------------------|----------------------------------------------------------------------------------------------|-----------|---------------------------------------------------------------|
| 12 | The phone is not authenticated before an update: any nearby device can pair and send a signed image, even an older one. | The protocol has to change, and the phone application with it.                               | L, 5 days | [BleOTA#6](https://github.com/AuroraSyncLabs/BleOTA/issues/6) |
| 13 | The transfer is not bound to the connection that started it.                                                            | It only matters when the application accepts several connections. The change breaks the API. | M         | [BleOTA#7](https://github.com/AuroraSyncLabs/BleOTA/issues/7) |

## Light player release

| #  | What to fix                                                                                                                                                                           | Why it is not done                                                                                                                                                                            | Cost | Tracking |
|----|---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|------|----------|
| 14 | The published version, 2.2.0, dates from 2026-10-20. It does not have the fixes merged since: `NULL` payload, timer leak on a second init, brightness lowering FlameWarm and SkyBlue. | The next version is a major one: `light_player_module_init()` now returns an error. It needs the manual check of the light on a board first. Planned for 2026-12-23, once this log is merged. | XS   | None     |

## Total

| Size | Items                   | Days        |
|------|-------------------------|-------------|
| XS   | 7: 2, 3, 5, 6, 7, 8, 14 | Less than 7 |
| S    | 2: 1, 4                 | 2           |
| M    | 3: 9, 10, 13            | 8 to 9      |
| L    | 2: 11, 12               | 10          |

So 20 to 21 days, plus 7 tasks of less than a day each.

## Order

1. Items 14 and 8: under a day each. The first gives users the fixes, the second keeps coverage from going down again.
2. Items 1 to 3: they remove the crashes we know about.
3. Items 9 and 10 together, then 4, which needs the same fake timer to be tested.
4. Item 12, before any product uses BleOTA outside the team.
