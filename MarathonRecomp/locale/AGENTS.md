# locale

Localisation for the port's own strings (custom menus, installer, message boxes) and achievements.

- `locale.{h,cpp}` — `ELanguage` (Unknown, English, Japanese, German, French, Spanish, Italian), `g_locale` string map (key → language → text), and `Localise(key)` with `<missing string>` fallback.
- `config_locale.cpp` — localised names/descriptions for configuration options defined in `user/config.cpp`.
- `achievement_locale.{h,cpp}` — achievement name/locked/unlocked descriptions per language (`GetAchievementLocale`).

Keys are English identifiers such as `System_MemoryAllocationFailed`, `Video_BackendError`, `IntegrityCheck_GameError`. The in-game original text is localised by the game itself in `patches/text_patches.*`.
