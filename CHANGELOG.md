# Changelog

All notable changes to this project are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

## [0.1.0-beta.1] - 2026-12-02

First public pre-release.

Not yet verified on hardware: the Pico 2 W build, speaker discovery by
device class (earlier builds matched one speaker brand by name), freeing a
slot when a new speaker can't stream, holding the button 10 s to forget
speakers, saved gain and noise shaping, and Windows and Android as sources.
The Pico W and ESP32 audio path itself has been in daily use. Please report
what works and what doesn't with a compatibility report.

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

[Unreleased]: https://github.com/maheshsaiganesh/bluetooth-a2dp-splitter/compare/v0.1.0-beta.1...HEAD
[0.1.0-beta.1]: https://github.com/maheshsaiganesh/bluetooth-a2dp-splitter/releases/tag/v0.1.0-beta.1
