# api/XAudio

Guest-side **XAudio2** interface mappings:

- `XAudioVoice.h`, `XAudioSourceVoice.h` — voice objects (virtual tables, state).
- `XAUDIOPACKET.h` — XAudio packet buffer description passed to voice submission.

Used together with the host XAudio emulation in `apu/audio.*`.
