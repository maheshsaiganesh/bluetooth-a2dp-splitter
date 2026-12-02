# Contributing

Thanks for your interest in bluetooth-a2dp-splitter. Contributions of all
sizes are welcome, including test reports.

## Reporting bugs

Search the [existing issues](https://github.com/maheshsaiganesh/bluetooth-a2dp-splitter/issues)
first. If nothing matches, open a new one with the bug report template. The
most useful reports include:

- the board and the firmware version or commit
- the phone or computer and its OS version
- the speaker models
- the serial console output while the problem happens (press `s` for a status line)

Remove Bluetooth addresses from logs before posting them.

## Compatibility reports

Reports that a phone, speaker or board works (or doesn't) are useful,
especially for the Pico 2 W, Windows and Android, which haven't been tested
much. Use the compatibility report template.

## Pull requests

1. Fork the repository and create a branch from `main`.
2. Keep each change focused. Open an issue first for anything large, so we can
   agree on the approach before you put time in.
3. Make sure it builds for every target you touched:
   ```sh
   pico/build.sh && pico/build.sh pico2_w
   esp32/build.sh
   ```
4. If you changed behaviour, test it on hardware and say which board, phone
   and speakers you used in the PR description. If you couldn't test it on
   hardware, say that too.
5. Update the docs in `docs/` if the change affects users.
6. Run `sh scripts/check-private.sh` and make sure nothing personal (MAC
   addresses, home paths, emails) is in your commits.

CI builds every target on each pull request.

## Code style

- C11, four-space indentation, lines up to about 120 characters.
- Follow the style of the code around your change.
- The Pico and ESP32 versions of `hub.c` share most of their logic. If you fix
  something in one, check whether the other needs the same fix.
- Settings that users might want to change belong in
  `config/splitter_config.h`, with a comment explaining them.

## License

By contributing, you agree that your contributions are licensed under the
[MIT License](LICENSE).
