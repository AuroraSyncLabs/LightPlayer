# AuroraSync Light Player Component

[![CI](https://github.com/AuroraSyncLabs/LightPlayer/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/AuroraSyncLabs/LightPlayer/actions/workflows/ci.yml)

ESP-IDF component driving a 5-channel PWM LED fixture (RGB strip, FlameWarm, SkyBlue) with eased light
animations. Published on the [ESP Component Registry](https://components.espressif.com/components/aurorasynclabs/aurorasync_light_player).

## Features

- 5 LEDC PWM outputs. Pins, frequency and gains set in `idf.py menuconfig`.
- One color for the whole fixture, or each strip set independently.
- Animations of up to 4 eased segments, looped N times or forever, stoppable at any time.
- Payload helpers to control the light over BLE or any other transport.
- Runs on the ESP-IDF `linux` target, with emulated PWM outputs.

## Out of scope

- Communication stack: sending and receiving payloads is up to your application.
- Addressable LEDs, other channel layouts, several players at once.
- Frameworks other than ESP-IDF >= 6.1.

## Demonstration of examples

https://github.com/user-attachments/assets/915d31ee-7af1-4be0-b5a7-915fb8bea987
> Simple blink example

https://github.com/user-attachments/assets/5c5981b6-0fcc-4a8b-8e39-033ddf675beb
> Ramp-up hold and ramp-down example

## Quick start

```bash
idf.py add-dependency aurorasynclabs/aurorasync_light_player
```

| Documentation                  | Where                                                                                                                            |
|--------------------------------|----------------------------------------------------------------------------------------------------------------------------------|
| Installation and configuration | [`aurorasync_light_player/README.md`](aurorasync_light_player/README.md)                                                         |
| Examples, wiring and demo      | [`aurorasync_light_player/examples/`](aurorasync_light_player/examples/)                                                         |
| API reference                  | [`aurorasync_light_player/include/lightplayer/`](aurorasync_light_player/include/lightplayer/)                                   |
| Contributing                   | [`CONTRIBUTING.md`](CONTRIBUTING.md)                                                                                             |
| Scope and license              | [`docs/scope.md`](docs/scope.md), [`docs/license.md`](docs/license.md)                                                           |
| Governance and roadmap         | [`docs/governance.md`](docs/governance.md), [`docs/roadmap.md`](docs/roadmap.md)                                                 |
| Testing and quality            | [`docs/quality/`](docs/quality/)                                                                                                 |
| Error handling                 | [`docs/quality/error-handling.md`](docs/quality/error-handling.md)                                                               |
| Reproducibility test           | [`protocol`](docs/reproducibility-test.md), [`report 2026-10-28`](docs/reproducibility-test/reproducibility-test-001.md)         |
| Repository traffic             | [`traffic` branch](https://github.com/AuroraSyncLabs/LightPlayer/tree/traffic)                                                   |
| Tasks for newcomers            | [`good first issue`](https://github.com/AuroraSyncLabs/LightPlayer/issues?q=is%3Aissue+is%3Aopen+label%3A%22good+first+issue%22) |

## Maintainers

<div align="center">

| [<img src="https://github.com/AnabolicRoo.png" width="85"><br>**Julien ROIRON**](https://github.com/AnabolicRoo) | [<img src="https://github.com/PasVegan.png" width="85"><br>**Quentin FILLIAERT**](https://github.com/PasVegan) | [<img src="https://github.com/ValentinRapp.png" width="85"><br>**Valentin RAPP**](https://github.com/ValentinRapp) |
|:----------------------------------------------------------------------------------------------------------------:|:--------------------------------------------------------------------------------------------------------------:|:------------------------------------------------------------------------------------------------------------------:|

</div>

## Contributors

Thanks to everyone who contributed to the project!

Hugo Payet (EPITECH Paris) ran the [reproducibility test of 2026-10-28](docs/reproducibility-test/reproducibility-test-001.md)
on a clean machine, from the documentation alone. The two blockers found that day were fixed in
[#40](https://github.com/AuroraSyncLabs/LightPlayer/pull/40) and [#41](https://github.com/AuroraSyncLabs/LightPlayer/pull/41).

<div align="center">

[![Contributors](https://contrib.rocks/image?repo=AuroraSyncLabs/LightPlayer)](https://github.com/AuroraSyncLabs/LightPlayer/graphs/contributors)

Made with [contrib.rocks](https://contrib.rocks).

</div>
