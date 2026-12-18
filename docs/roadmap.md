# Roadmap

Last updated on 2026-12-15. The issues are the reference: this page sorts them.

## Planned by the maintainers

| Project      | Item                                                                             | Issue                                                          |
|--------------|----------------------------------------------------------------------------------|----------------------------------------------------------------|
| Light player | Fix color-accurate mixing lowering FlameWarm and SkyBlue as the brightness rises | [#55](https://github.com/AuroraSyncLabs/LightPlayer/issues/55) |
| BleOTA       | Authenticate the phone before an update                                          | [BleOTA#6](https://github.com/AuroraSyncLabs/BleOTA/issues/6)  |
| BleOTA       | Bind the transfer to the connection that started it                              | [BleOTA#7](https://github.com/AuroraSyncLabs/BleOTA/issues/7)  |

## Open to contributions

| Project      | Item                                                          | Issue                                                                                                                                                                                 |
|--------------|---------------------------------------------------------------|---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| Light player | Run the examples on other ESP32 boards and report the result  | [#67](https://github.com/AuroraSyncLabs/LightPlayer/issues/67), `good first issue`                                                                                                    |
| Light player | Explain how to configure the LED GPIOs                        | [#5](https://github.com/AuroraSyncLabs/LightPlayer/issues/5), `good first issue`                                                                                                      |
| Light player | Print which call failed in the `rampup_hold_rampdown` example | [#64](https://github.com/AuroraSyncLabs/LightPlayer/issues/64), `good first issue`                                                                                                    |
| Light player | Add an ease-in curve                                          | [#65](https://github.com/AuroraSyncLabs/LightPlayer/issues/65), `good first issue`                                                                                                    |
| Light player | Add an example that loops an animation, then stops it         | [#66](https://github.com/AuroraSyncLabs/LightPlayer/issues/66), `good first issue`                                                                                                    |
| BleOTA       | Push firmware over BLE from Ubuntu, Windows and macOS         | [BleOTA#11](https://github.com/AuroraSyncLabs/BleOTA/issues/11), [#12](https://github.com/AuroraSyncLabs/BleOTA/issues/12), [#13](https://github.com/AuroraSyncLabs/BleOTA/issues/13) |

Other changes in the open areas, such as easing curves, targets or examples, are welcome too: open an issue first
(see [Scope of contributions](../CONTRIBUTING.md#scope-of-contributions)).

## After the EIP

The three maintainers keep maintaining the light player and BleOTA after the EIP, as long as AuroraSync uses
them in its firmware, under the same [rules](governance.md) and reply times.

If AuroraSync stops using one of them, or no maintainer is left, its repository is archived after a last release,
with a status report at the top of its README:

- the last version and the ESP-IDF version it was tested with,
- the open issues and the known limits,
- how to fork it under its license.

Published versions stay on the ESP Component Registry.
