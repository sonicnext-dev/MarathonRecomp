# apu

Audio processing unit: emulates the Xbox 360 XAudio2/XMA stack and drives host audio output.

- `audio.h` — audio constants (48 kHz, 6 channels, 256-sample frames) and the `AudioDriver` interface (`GetQueuedBytes`, `Put`).
- `audio.cpp` — implements `XAudioInitializeSystem`, `XAudioRegisterRenderDriverClient`, `XAudioUnregisterRenderDriverClient`, `XAudioSubmitRenderDriverFrame` and the mixing/volume callback used by guest audio. Selects a host driver (`SDL3AudioDriver` or `AVFoundationDriver`) and exposes guest-facing render driver callbacks.
- `xma_decoder.cpp` — Xbox 360 XMA audio decoder, adapted from Xenia Canary and using the bundled FFmpeg (libavcodec from `ffmpeg-core`) for decoding.
- `embedded_player.{h,cpp}` — plays embedded audio (installer music and other built-in sounds) through SDL_mixer; loads embedded OGG data compiled into `res/music/`.
- `driver/sdl3_driver.{h,cpp}` — cross-platform SDL3 audio stream backend (used on Windows and Linux).
- `driver/avfoundation_driver.{h,mm}` — macOS native AVFoundation backend (Objective-C++, compiled only on Apple).

Config callbacks: `XAudioConfigValueChangedCallback` applies volume/channel settings. Guest code reaches audio through `Sonicteam::AudioEngineXenon` (see `api/Sonicteam/AudioEngineXenon.h`) and `api/XAudio`.
