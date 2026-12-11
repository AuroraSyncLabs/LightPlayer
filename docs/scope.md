# Scope of the opening

AuroraSync is a commercial smart light: a 5-channel LED fixture, its firmware and a mobile app.
We open the light player and BleOTA, and keep the rest closed.

## Changes since September

In September, we planned to open the product design. We kept it closed for commercial reasons, since
the design is what sets the product apart, and published BleOTA instead, because an up-to-date BLE
firmware update component is useful to other ESP32 projects.

## Open

### Light player: this repository

The `aurorasync_light_player` ESP-IDF component, with its examples, tests and CI:

- 5-channel LEDC PWM driver, with an emulated backend for the ESP-IDF `linux` target,
- light state and color mixing (`light_control`),
- eased animation sequences and their player (`easing`, `light_sequence`, `light_player`),
- payload helpers to encode and decode light commands and states.

### BleOTA

[BleOTA](https://github.com/AuroraSyncLabs/BleOTA) is our fork of Espressif's `ble_ota` component, published as
`aurorasynclabs/ble_ota` under [Apache-2.0](license.md#bleota-apache-20). AuroraSync uses it for firmware
updates over BLE.

It is open to contributions under its own [contributing guide](https://github.com/AuroraSyncLabs/BleOTA/blob/main/CONTRIBUTING.md)
and the same [governance](governance.md), with no promised reply time.

## Closed

| Part                 | Content                                                      |
|----------------------|--------------------------------------------------------------|
| Application firmware | BLE service, pairing and encryption, alarms, OTA integration |
| Mobile app           | Android app controlling the light                            |
| Hardware             | PCB module and LED selection                                 |

## Why

The closed parts are the product: the user experience, the behavior of the light and the device
people buy. Opening them would give the product away.

The light player is the reusable part:

- **Bounded**: it only depends on ESP-IDF. No BLE, app or AuroraSync code is needed to use it.
- **Reusable**: anyone driving PWM LED strips from an ESP32 can use it. Pins, frequency and gains are
  set in `idf.py menuconfig`, without changing the code.
- **Separated**: it has its own repository and is published on the
  [ESP Component Registry](https://components.espressif.com/components/aurorasynclabs/aurorasync_light_player).

Opening it costs the product nothing. The payload format is public, but sending and receiving it
(the BLE service, pairing and encryption) stays in the closed firmware.

BleOTA is reusable the same way: any ESP32 firmware on NimBLE can update over BLE with it. It only transfers
the image: AuroraSync's firmware stays closed.

## Limits

- The 5-channel layout mirrors the AuroraSync fixture. Other layouts need code changes and are out of scope
  (see the [README](../README.md#out-of-scope)).
- The payload format and the calibration defaults stay under maintainer control, since the AuroraSync app
  depends on them (see [Scope of contributions](../CONTRIBUTING.md#scope-of-contributions)).
