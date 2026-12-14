# e-Minimal firmware

e-Minimal is open-source firmware for a home-built e-ink reader. The reader uses an ESP32-S3 and a 7.8" e-ink
panel (1872 x 1404) with an IT8951 controller.

This firmware is based on [CrossPoint Reader](https://github.com/crosspoint-reader/crosspoint-reader). Refer to
[Acknowledgements](#acknowledgements).

e-Minimal is not affiliated with or endorsed by the CrossPoint Reader project, Xteink or Waveshare.

## Features

From CrossPoint:

- Read EPUB 2 and 3, XTC and XTCH, TXT and Markdown files from a microSD card.
- Use hyphenation, kerning, bookmarks, footnotes, dictionary lookup and custom fonts.
- Find books in a library with covers, recent books, series and genre views.
- Send files from a phone or a computer over Wi-Fi (web page or WebDAV).
- Read OPDS catalogues.

Added by e-Minimal:

- **Display driver:** an IT8951 driver with partial updates and automatic waveform selection.
- **Five keys:** four keys below the screen and a power key, with a power menu and an app switcher.
- **Dashboard:** a screen of tiles (date, weather, to-do list, pictures). It updates on a timer and sleeps
  between updates.
- **Game Night:** party games (Find the Spy, Code Spies, War Ships and Ludo). The reader is the shared board. Each player uses a phone as a private hand. The
  players scan a QR code to join. The games do not need the internet.
- **Phone setup:** set up Wi-Fi and enter text from a phone. The device has no keyboard.
- **SD card update:** install a new firmware version from the SD card. The device shows a confirm screen first.
- **Web access control:** an access code and access levels for the file transfer pages.

## Hardware

| Part | Requirement |
|---|---|
| MCU | ESP32-S3 module with 8 MB octal PSRAM: **N16R8** (16 MB flash) or **N8R8** (8 MB flash). Example: ESP32-S3-DevKitC-1 |
| Display | 7.8" e-ink panel, 1872 x 1404, with an IT8951 controller board (SPI) |
| Storage | microSD card on the SDMMC pins (1-bit mode) |
| Keys | Five push buttons, each connected to ground |
| Battery (optional) | LiPo cell with a MAX17048 fuel gauge on I2C |

Do not use a module with less than 8 MB of PSRAM. Do not use a module with quad PSRAM (for example N8R2).

The flash size sets which build to use:

| Flash | Build | Updates |
|---|---|---|
| 16 MB (N16R8) | `eminimal` | From the SD card, or over USB |
| 8 MB (N8R8) | `eminimal_8mb` | Over USB only |

The firmware is approximately 4.9 MB. A 16 MB flash holds two copies, so the device can install an update from
the SD card. An 8 MB flash holds one copy only, so you must update it over USB.

### Pin connections

| Signal | GPIO | | Signal | GPIO |
|---|---|---|---|---|
| Display SCLK | 14 | | Key Back | 7 |
| Display MOSI | 16 | | Key Confirm | 6 |
| Display MISO | 17 | | Key Up | 4 |
| Display CS | 18 | | Key Down | 5 |
| Display HRDY (busy) | 38 | | Key Power | 15 |
| Display reset | 40 | | SD CLK / CMD / D0 | 12 / 11 / 13 |
| Display power enable | 39 | | SD power switch | 21 |
| Fuel gauge SDA / SCL | 41 / 42 | | USB detect | 9 |

Keep GPIO 33 to 37 free. The PSRAM uses these pins. For the full table with notes, refer to
[docs/eminimal/01-system-overview.md](docs/eminimal/01-system-overview.md).

## Install

Get the files from the [Releases](https://github.com/SaiduthE/e-Minimal/releases) page. Use the files for your
flash size.

| File | Use |
|---|---|
| `e-minimal-<version>-full.bin` | First install on a 16 MB module, over USB |
| `e-minimal-<version>-update.bin` | Update on a 16 MB module, from the SD card |
| `e-minimal-<version>-8mb-full.bin` | First install on an 8 MB module, over USB |
| `e-minimal-<version>-8mb-update.bin` | Update on an 8 MB module, over USB |
| `SHA256SUMS.txt` | Checksums of the files |

### First install over USB

1. Install [esptool](https://docs.espressif.com/projects/esptool/).
2. Connect the board to the computer with a USB cable.
3. Write the full file at address 0x0:

   ```sh
   esptool --chip esp32s3 write-flash 0x0 e-minimal-<version>-full.bin
   ```

The full file replaces all data in the flash. Your books and settings on the SD card do not change.

### Update from the SD card (16 MB only)

1. Copy the update file to the SD card.
2. On the device, open **Global Settings > Display & System > SD Card Firmware Update**.
3. Select the file.
4. Compare the SHA-256 on the screen with the value in `SHA256SUMS.txt`.
5. Confirm the update.

If the device does not start, use recovery mode: hold **Up** and press **Power**. Then select the file.

### Update over USB (8 MB)

Write the update file at address 0x10000:

```sh
esptool --chip esp32s3 write-flash 0x10000 e-minimal-<version>-8mb-update.bin
```

## Build from source

You need [PlatformIO](https://platformio.org/) and git.

```sh
git clone --recursive https://github.com/SaiduthE/e-Minimal.git
cd e-Minimal
pio run -e eminimal              # build for 16 MB flash
pio run -e eminimal -t upload    # build and write over USB
pio device monitor -e eminimal   # serial console
```

For an 8 MB module, use `-e eminimal_8mb`.

`eminimal` is the default environment, so `pio run` without `-e` also builds it. This repository builds firmware
for e-Mini only.

For partitions, release steps and troubleshooting, refer to
[docs/eminimal/06-build-flash-release.md](docs/eminimal/06-build-flash-release.md).

## Known limits

- The firmware images are not signed. The confirm screen and the SHA-256 are the only checks.
- The firmware does not verify HTTPS certificates (weather, OPDS and font downloads).
- Saved passwords on the SD card are obfuscated, not encrypted.

For the full list, refer to [docs/eminimal/TECH_DEBT.md](docs/eminimal/TECH_DEBT.md).

## Documentation

| Topic | Document |
|---|---|
| Keys and menus | [docs/eminimal-controls.md](docs/eminimal-controls.md) |
| Party games | [docs/party-games.md](docs/party-games.md) |
| Reader features from CrossPoint | [USER_GUIDE.md](USER_GUIDE.md) (written for the CrossPoint devices) |
| How the code works | [docs/eminimal/](docs/eminimal/README.md) |
| How to contribute | [CONTRIBUTING.md](CONTRIBUTING.md) |

## Repository layout

| Path | Contents |
|---|---|
| `src/` | The application: activities (screens), stores, network servers |
| `lib/` | Libraries: EPUB engine, renderer, fonts, HAL, party-game engines |
| `freeink-sdk/` | Submodule: display, input, storage and board support (a fork of FreeInk SDK) |
| `docs/eminimal/` | Developer documentation for e-Minimal |
| `docs/` | CrossPoint user and file format documentation |
| `scripts/` | Build-time generators (web pages, fonts, translations) |
| `test/` | Host unit tests |

## Acknowledgements

e-Minimal is built on the work of these projects. Each project uses the MIT licence.

- [CrossPoint Reader](https://github.com/crosspoint-reader/crosspoint-reader): the reading engine, the user
  interface and the web tools. e-Minimal started as a fork of the CrossPoint `develop` branch.
- FreeInk SDK: board profiles, display drivers, input and power. The `freeink-sdk/` submodule is a fork of it
  ([SaiduthE/freeink-sdk](https://github.com/SaiduthE/freeink-sdk)). Its own `NOTICE` names the original
  authors.

e-Minimal keeps some CrossPoint documents, so that changes from CrossPoint can come across easily. For
example, `USER_GUIDE.md` is a CrossPoint document. If a problem is not specific to e-Minimal (for example EPUB
layout or fonts), report it to CrossPoint.

For third-party components and their licences, refer to [NOTICE.md](NOTICE.md).

## Licence

MIT. Refer to [LICENSE](LICENSE) and [NOTICE.md](NOTICE.md).

The circuit board and case designs of the device are not in this repository.
