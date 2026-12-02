# Troubleshooting

For noise, crackles and drift, see [tuning.md](tuning.md). This page covers
things that don't work at all.

The [serial console](install.md#serial-console) prints what the splitter is
doing at every step, so it's usually the quickest way to find the problem.

## The splitter doesn't show up in the Bluetooth list

- The LED should blink once about a second after power-up, when Bluetooth is
  ready.
- Pico: if the `RPI-RP2` drive is still there after copying, the copy didn't
  finish. Try another cable or USB port.
- ESP32: press EN after flashing, and make sure BOOT isn't being held down.
- iOS only lists devices while the Bluetooth settings page is open. Give it a
  few seconds.
- If it was paired before and has since been erased or renamed, remove it
  from the phone and pair again.

## Paired, but no sound

- Select the splitter as the audio output. On macOS and Windows pairing alone
  isn't enough.
- Windows sometimes shows two entries for one device. Pick the stereo one.
- Check the speakers are connected: the console prints `Speaker 1: playing`,
  and most speakers play a sound when they connect.
- For the wired output, check the amplifier is on the right input and the
  ground wire is connected. On an ESP32, `x` checks the DAC pins.

## A speaker won't pair

- It has to be in pairing mode (fast blinking), not just turned on.
- The splitter only searches while nothing is playing. Pause the music.
- Both slots may already be taken. Hold the button for 10 seconds to forget
  the old speakers.
- The speaker may still be paired to your phone. Turn the phone's Bluetooth
  off or reset the speaker's pairing list.
- `Ignoring '<name>' (class 0x...): not a speaker` in the console means the
  speaker reports an unusual device class. Set `SPEAKER_NAME_FILTER` to part
  of its name and rebuild.
- `not usable (no A2DP audio, or left pairing mode)` means it left pairing
  mode too early, or it's a headset that only does calls. The splitter skips
  that device until the next reboot, so restart the splitter before trying
  again.

## A paired speaker doesn't reconnect

- Give it a moment. Reconnecting takes a few seconds when idle and up to 15
  seconds while music is playing.
- Some speakers reconnect to the last device they used, which may be your
  phone. Turn the phone's Bluetooth off or forget the speaker on the phone.
- If the speaker was reset, it no longer knows the splitter. Hold the button
  for 10 seconds and pair both speakers again.

## It paired with the wrong speaker

It takes the first speaker it finds in pairing mode. Forget the speakers
(hold 10 s), make sure only yours are in pairing mode, and try again. Use
`SPEAKER_NAME_FILTER` if this keeps happening.

## Audio stops after a while, or the board resets

- The power bank may be switching off because the current is low. Use its
  low-current mode or a different bank.
- A weak supply or cable can brown out the board, especially an ESP32 when
  the radio is busy. Try another cable and charger.
- On an ESP32, look for `Guru Meditation` or `Brownout detector` in the
  console and include the output in an issue.

## Build errors

See [building.md](building.md). The build scripts look for the Pico SDK and
ESP-IDF in their default locations; set `PICO_SDK_PATH`, `IDF_PATH` or
`BTSTACK_ROOT` if yours are elsewhere.

## Reporting a problem

[Open an issue](https://github.com/maheshsaiganesh/bluetooth-a2dp-splitter/issues/new/choose)
and include the board, the firmware version, your phone or computer, the
speaker models, and the console output if you have it. Remove Bluetooth
addresses (`xx:xx:xx:xx:xx:xx`) from logs before posting them.
