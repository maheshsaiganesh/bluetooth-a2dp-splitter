# Changelog

All notable changes to this project are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added

- Firmware for the Raspberry Pi Pico W, Pico 2 W and ESP32: one A2DP source
  forwarded to up to two Bluetooth speakers plus a delayed wired output.
- Automatic speaker discovery by Bluetooth device class, with an optional name
  filter.
- Speaker sync: joint restarts on play and automatic re-sync in quiet gaps.
- Wired output delay, gain and noise shaping, adjustable at runtime and saved
  in flash.
- Button controls for delay, re-sync and forgetting speakers.
- Build-time configuration in `config/splitter_config.h`.
- CI builds and release packaging.

[Unreleased]: https://github.com/maheshsaiganesh/bluetooth-a2dp-splitter/commits/main
