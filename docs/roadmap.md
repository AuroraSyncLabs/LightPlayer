# Roadmap

Last updated on 2026-12-11. The issues are the reference: this page sorts them.

## Planned by the maintainers

| Project      | Item                                                                             | Issue                                                          |
|--------------|----------------------------------------------------------------------------------|----------------------------------------------------------------|
| Light player | Fix color-accurate mixing lowering FlameWarm and SkyBlue as the brightness rises | [#55](https://github.com/AuroraSyncLabs/LightPlayer/issues/55) |
| Light player | Handle the `esp_timer` errors in the player                                      | [#32](https://github.com/AuroraSyncLabs/LightPlayer/issues/32) |
| BleOTA       | Authenticate the phone before an update                                          | [BleOTA#6](https://github.com/AuroraSyncLabs/BleOTA/issues/6)  |
| BleOTA       | Bind the transfer to the connection that started it                              | [BleOTA#7](https://github.com/AuroraSyncLabs/BleOTA/issues/7)  |

## Open to contributions

| Project      | Item                                                    | Issue                                                                                                                                                                                 |
|--------------|---------------------------------------------------------|---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| Light player | Explain how to configure the LED GPIOs                  | [#5](https://github.com/AuroraSyncLabs/LightPlayer/issues/5), `good first issue`                                                                                                      |
| Light player | Integration tests for the command and animation flows   | [#29](https://github.com/AuroraSyncLabs/LightPlayer/issues/29), [#30](https://github.com/AuroraSyncLabs/LightPlayer/issues/30)                                                        |
| Light player | Log the rejected calls in `light_control` and `led_pwm` | [#33](https://github.com/AuroraSyncLabs/LightPlayer/issues/33)                                                                                                                        |
| Light player | Document input validation and error handling            | [#34](https://github.com/AuroraSyncLabs/LightPlayer/issues/34)                                                                                                                        |
| BleOTA       | Push firmware over BLE from Ubuntu, Windows and macOS   | [BleOTA#11](https://github.com/AuroraSyncLabs/BleOTA/issues/11), [#12](https://github.com/AuroraSyncLabs/BleOTA/issues/12), [#13](https://github.com/AuroraSyncLabs/BleOTA/issues/13) |

Other changes in the open areas, such as easing curves, targets or examples, are welcome too: open an issue first
(see [Scope of contributions](../CONTRIBUTING.md#scope-of-contributions)).
