# Contributing to e-Minimal firmware

Contributions are welcome: bug reports, fixes, new dashboard tiles, new games, documentation.

## Where a change belongs

- **Specific to e-Minimal** (the IT8951 display, the five-key controls, dashboard, Game Night, phone setup,
  firmware update from the SD card): here.
- **General reader behaviour** (EPUB rendering, fonts, library, file transfer): consider sending it to
  [CrossPoint Reader](https://github.com/crosspoint-reader/crosspoint-reader) first. The fix then reaches
  more devices, and this fork picks it up from upstream.
- **Display or board driver**: the code lives in the `freeink-sdk` submodule
  ([SaiduthE/freeink-sdk](https://github.com/SaiduthE/freeink-sdk), branch `eminimal-7in8`). Open the pull
  request there, then a second one here that moves the submodule pointer.

## Getting set up

1. Read the [README](README.md) for the hardware and the build commands. You can develop on an
   ESP32-S3-DevKitC-1 (N16R8) wired to an IT8951 display board. Logic that does not touch hardware (game
   engines, parsers, stores) is covered by host unit tests and needs no device.
2. Read the coding rules below.

## Making a change

1. Fork the repository and branch from `master`.
2. Keep a pull request to one topic. Small pull requests are reviewed faster.
3. Build the target and run the unit tests:

   ```sh
   pio run -e eminimal
   pio run -e eminimal -t unit-tests
   ```

4. Format C++ with the repository's clang-format configuration (`bin/clang-format-fix`, clang-format 21 or
   newer). CI checks formatting.
5. If the change affects behaviour described in the README, update the README in the same pull request.
6. Say in the pull request how you tested it: on a device, on a development board, or by unit test only.
   Changes to display refresh, sleep and power need a test on hardware. Say so if you could not do one.

## Coding rules

The device has little RAM, and the firmware runs without exceptions. These rules prevent most crashes.

- **Memory:** do not use a bare `new`. Use `makeUniqueNoThrow<T>()` (`lib/Memory/Memory.h`) and check the result
  for null. Allocate in `onEnter()` and free in `onExit()`. Keep stack locals below 256 bytes.
- **Strings:** do not use `std::string` or Arduino `String` in render loops. Use `string_view` and `snprintf`
  into a `char` array. A `string_view` has no null terminator: convert it before a C API.
- **Size:** do not use `std::function` or extra templates in library or render code. Use function pointers.
- **Text and logs:** put user text through `tr(STR_*)`. Log with `LOG_ERR`, `LOG_INF` or `LOG_DBG`, not
  `Serial`.
- **Errors:** do not use exceptions or `abort()`. Log the error, then return `false` or use a fallback.
- **SD card:** use only `HalStorage` (`Storage`) and `HalFile`. Do not use SdFat directly. SdFat is not
  thread-safe.
- **Tasks:** delete FreeRTOS tasks in `onExit()` before the activity is destroyed.
- **Interrupts:** mark ISRs `IRAM_ATTR`. Do not lock a mutex in an ISR.
- **UI:** draw through the `GUI` theme. Use the screen size from the renderer, not fixed numbers. Test all four
  orientations.
- **Keys:** read keys through `MappedInputManager`. Use `five_button::active()` (`src/util/FiveButtonInput.h`) to
  find this board. `Button::Left` and `Button::Right` do not exist on it.
- **Style:** PascalCase classes and file names, camelCase members, UPPER_SNAKE constants, `#pragma once`.
- **Cache formats:** before you change a binary cache layout, increase `BOOK_CACHE_VERSION`
  (`lib/Epub/Epub/BookMetadataCache.cpp`) or `SECTION_FILE_VERSION` (`lib/Epub/Epub/Section.cpp`).
- **Generated files:** do not edit or commit `*.generated.h` or `lib/I18n/I18nKeys.h` and
  `lib/I18n/I18nStrings.*`. Edit `src/network/html/*.html` and `lib/I18n/translations/english.yaml`.
- **Commits:** write `<type>: <summary>` with `feat`, `fix`, `refactor`, `docs`, `test`, `chore` or `perf`.

## Reporting a bug

Open an issue with the firmware version (Settings, About), what you did, what you expected, what happened,
and a serial log if you have one (`pio device monitor -e eminimal`). For a book that renders wrongly, name
the book or attach a small sample if its licence allows.

## Security

Do not open a public issue for a security problem in the network features. Use GitHub's private
vulnerability reporting on this repository (Security tab, "Report a vulnerability").

## Licence of contributions

By contributing you agree that your contribution is licensed under the MIT licence of this repository.
Do not add code, fonts, images or word lists that you do not have the right to publish under it.
