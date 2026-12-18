#pragma once

// Maps to OS language order.
enum class ELanguage : uint32_t
{
    Unknown,
    English,
    Japanese,
    German,
    French,
    Spanish,
    Italian
};

inline std::string g_localeMissing = "<missing string>";

extern std::unordered_map<std::string_view, std::unordered_map<ELanguage, std::string>> g_locale;

std::string& Localise(const std::string_view& key);
