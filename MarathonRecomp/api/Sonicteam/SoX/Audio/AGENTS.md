# api/Sonicteam/SoX/Audio

Mapped engine audio layer (`Sonicteam::SoX::Audio`):

- `IAudioEngine.h` — audio engine interface (implemented by `Sonicteam::AudioEngineXenon`).
- `Sound.h`, `SoundInfo.h`, `SoundBank.h`, `SoundBankInfo.h`, `SoundBankMgr.h` — sound objects, banks and management.
- `Cue.h` — audio cue.
- `Listener.h` — 3D listener.
- `Player.h`, `PlayerImpl.h` — audio player.
- `ObjectManager.h` — audio object registry.

Host audio emulation is in `apu/`; audio patches (`patches/audio_patches.*`) adjust attenuation, volume and language selection.
