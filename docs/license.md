# License

The component is licensed under the [Mozilla Public License 2.0](../LICENSE) (MPL-2.0).

## Why MPL-2.0

| License         | Effect on the component                                                                     | Verdict  |
|-----------------|---------------------------------------------------------------------------------------------|----------|
| GPL             | Any firmware linking the component must be GPL, including AuroraSync's closed firmware      | Rejected |
| MIT, Apache-2.0 | Anyone can ship a modified copy of the component closed, and fixes never come back          | Rejected |
| MPL-2.0         | Copyleft on our files only: changes to the component stay open, the code around it does not | Chosen   |

Contributions arrive under MPL-2.0 too, so AuroraSync keeps using the component, contributions included,
in its closed firmware. Under the GPL it could not, without the agreement of every contributor.

## What it allows and forbids

| You want to                           | Allowed | Conditions                                                                                             |
|---------------------------------------|---------|--------------------------------------------------------------------------------------------------------|
| Use the component in your project     | Yes     | Any license for your own code. When you ship a binary, say where the component source is (§3.2)        |
| Modify it                             | Yes     | Modified files stay MPL-2.0. If you distribute them, in source or binary, publish their source         |
| Add your own files next to it         | Yes     | Files holding none of our code can use any license (§1.10, §3.3)                                       |
| Ship it in a commercial product       | Yes     | Your product code stays closed. Only the component files must be available as source                   |
| Combine it with GPL code              | Yes     | No Exhibit B notice, so it can be distributed under the GPL inside a GPL project (§3.3)                |
| Use the AuroraSync name or logo       | No      | No trademark rights are granted (§2.3)                                                                 |
| Keep your license after a patent suit | No      | Each contributor grants their patents (§2.1); suing over a patent in the code ends your license (§5.2) |

The component comes with no warranty and no liability (§6, §7).

## License file

- `LICENSE` and `aurorasync_light_player/LICENSE` hold the full, unmodified MPL-2.0 text. The second one ships
  in the registry package.
- `aurorasync_light_player/idf_component.yml` declares `license: "MPL-2.0"`, and GitHub detects it.
- Source files carry no license notice of their own: as Exhibit A allows, the notice is in the `LICENSE` file
  of the component.

## Dependency check

Checked against ESP-IDF v6.1 on 2026-10-22.

| Dependency                                                  | Used by                                           | License                        | Compatible |
|-------------------------------------------------------------|---------------------------------------------------|--------------------------------|------------|
| ESP-IDF `esp_timer`, `esp_driver_ledc`, `log`, `esp_common` | `light_player.c`, `port/esp/led_pwm_port.c`, logs | Apache-2.0                     | Yes        |
| FreeRTOS kernel (ESP-IDF)                                   | `led_pwm.c`                                       | MIT                            | Yes        |
| picolibc (default with GCC), newlib (with clang)            | Every file (C library)                            | BSD-style                      | Yes        |
| Unity (ESP-IDF `unity`)                                     | `test/` only                                      | MIT                            | Yes        |
| pytest, pytest-embedded                                     | Test runner                                       | MIT                            | Not linked |
| idf-ci                                                      | Test runner                                       | Apache-2.0                     | Not linked |
| clang-format, clang-tidy                                    | CI                                                | Apache-2.0 WITH LLVM-exception | Not linked |

picolibc also ships GPL and AGPL files, but only a test case and a build script: they are not part of the library.

MPL-2.0 is compatible with Apache-2.0, MIT and BSD licenses: their code can sit in the same firmware, each
file keeping its own license and notices. No dependency imposes its license on the component or on the
firmware using it.

## Ownership

- Each author keeps the copyright of the code they wrote: Julien ROIRON and Quentin FILLIAERT, as named in the
  file headers. Files without a header are traced through the git history.
- There is no contributor license agreement and no copyright assignment. Contributors keep their copyright
  and license their contributions under MPL-2.0, the license of the files they change.
- Relicensing the component would need the agreement of every copyright holder. MPL-2.0 still lets the code
  move to a later MPL version (§10.2).
- The maintainers hold the `AuroraSyncLabs` GitHub organization and the `aurorasynclabs` namespace on the
  ESP Component Registry.

## BleOTA: Apache-2.0

[BleOTA](https://github.com/AuroraSyncLabs/BleOTA) is a fork of Espressif's `ble_ota`, licensed under Apache-2.0.
Most of its code is Espressif's, so its license follows upstream instead of the light player's. A modified copy
can then ship closed, which MPL-2.0 prevents for the light player: we accept it to stay mergeable with upstream.

| License    | Effect on BleOTA                                                                                                | Verdict  |
|------------|-----------------------------------------------------------------------------------------------------------------|----------|
| GPL        | AuroraSync's closed firmware, which links BleOTA, would have to be GPL                                          | Rejected |
| MPL-2.0    | Only on our changes (Apache-2.0 §4): changed files would mix two licenses, and fixes could not go back upstream | Rejected |
| MIT        | Only on our changes too, and without the patent grant of Apache-2.0 (§3)                                        | Rejected |
| Apache-2.0 | Same as upstream: one license for every file, and fixes can go back upstream                                    | Chosen   |

Its obligations are met as follows:

- `LICENSE` and `ble_ota/license.txt` hold the full Apache-2.0 text. The second one ships in the registry package.
- A file changed from upstream keeps its Espressif SPDX header and gets a `SPDX-FileContributor` line (§4(b)).
- Upstream ships no `NOTICE` file, so there is none to carry (§4(d)).
- Espressif keeps the copyright of its code, contributors keep theirs. Contributions arrive under Apache-2.0 (§5),
  with no contributor license agreement.

### Dependency check

Checked against ESP-IDF v6.1 and the ESP Component Registry on 2026-12-11.

| Dependency                                                            | Used by                           | License                         | Compatible |
|-----------------------------------------------------------------------|-----------------------------------|---------------------------------|------------|
| ESP-IDF `bt` (NimBLE host and port), `nvs_flash`, `log`, `esp_common` | `nimble_ota.c`                    | Apache-2.0                      | Yes        |
| FreeRTOS kernel (ESP-IDF)                                             | `nimble_ota.c`                    | MIT                             | Yes        |
| picolibc (default with GCC), newlib (with clang)                      | Every file (C library)            | BSD-style                       | Yes        |
| `espressif/esp_encrypted_img`, `espressif/esp_secure_cert_mgr`        | Pre-encrypted OTA                 | Apache-2.0                      | Yes        |
| mbed TLS (ESP-IDF, through `esp_encrypted_img`)                       | Pre-encrypted OTA                 | Apache-2.0 OR GPL-2.0-or-later  | Yes        |
| `espressif/cmake_utilities`                                           | Build (component version)         | Apache-2.0                      | Not linked |
| Unity (ESP-IDF `unity`)                                               | `test/` only                      | MIT                             | Yes        |
| bleak, cryptography                                                   | `tools/ble_ota.py`, not published | MIT, Apache-2.0 OR BSD-3-Clause | Not linked |
| Test runner and CI tools                                              | Test runner, CI                   | See the light player above      | Not linked |

mbed TLS is taken under its Apache-2.0 option. Every other dependency is Apache-2.0, MIT or BSD-style: all can be
combined with Apache-2.0 code, each keeping its own notices.
