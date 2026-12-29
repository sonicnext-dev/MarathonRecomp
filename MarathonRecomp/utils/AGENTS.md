# utils

Small general-purpose helpers.

- `host_thread.{h,cpp}` — `HostThread` wrapper over SDL threads (name, start/join/detach, priority, current ID, alive check).
- `ring_buffer.{h,cpp}` — ring buffer adapted from Xenia (audio/streaming buffers).
- `bit_stream.{h,cpp}` — bit-level reader/writer (codec/format parsing).
- `string_utils.{h,cpp}` — case-aware string compare.
- `message_box.{h,cpp}` — native/ImGui `SimpleMessageBox` and `ChoiceMessageBox`.
- `i_serializable.h`, `i_json_serializable.h` — generic reader/writer serialization interfaces and nlohmann json alias.
- `unique_queue.h` — queue that deduplicates/owns entries (used for pending task queues).

Keep helpers dependency-light; platform-specific code belongs in `os/`.
