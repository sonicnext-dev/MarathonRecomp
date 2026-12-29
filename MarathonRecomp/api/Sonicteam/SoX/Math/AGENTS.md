# api/Sonicteam/SoX/Math

Mapped math types used throughout the game:

- `Vector.h`, `Vector2.h`, `Vector3.h`, `Matrix.h`, `Quaternion.h`, `Transform.h`, `Distance.h`, `Math.h`.

Layouts must match the guest binary (floats, alignment) since many game functions pass these by value or pointer. Follow `api/AGENTS.md`.
