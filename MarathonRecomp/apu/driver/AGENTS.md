# apu/driver

Host audio output backends implementing `AudioDriver` (`apu/audio.h`).

- `sdl3_driver.{h,cpp}` — SDL3 `SDL_AudioStream` backend used on Windows and Linux. Constructed with the surround/stereo channel setting.
- `avfoundation_driver.{h,mm}` — macOS AVFoundation backend (Objective-C++); compiled only when `APPLE` is true (added in `MarathonRecomp/CMakeLists.txt`).

Implementations must report queued bytes (`GetQueuedBytes`) and accept interleaved float frames (`Put`). Driver selection is configured by `Config::ChannelConfiguration` (stereo/surround); `XAudioInitializeSystem` in `apu/audio.cpp` instantiates the right driver.
