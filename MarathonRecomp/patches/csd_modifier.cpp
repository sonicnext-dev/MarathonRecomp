#include "csd_modifier.h"
#include <patches/aspect_ratio_patches.h>
#include <ui/black_bar.h>
#include <user/config.h>

std::map<uint64_t, const char*> g_CsdFlagsNames =
{
    { CSD_ALIGN_CENTER, "CSD_ALIGN_CENTER" },
    { CSD_ALIGN_TOP, "CSD_ALIGN_TOP" },
    { CSD_ALIGN_LEFT, "CSD_ALIGN_LEFT" },
    { CSD_ALIGN_BOTTOM, "CSD_ALIGN_BOTTOM" },
    { CSD_ALIGN_RIGHT, "CSD_ALIGN_RIGHT" },
    { CSD_ALIGN_IGNORE_PREFERENCE_H, "CSD_ALIGN_IGNORE_PREFERENCE_H" },
    { CSD_ALIGN_IGNORE_PREFERENCE_V, "CSD_ALIGN_IGNORE_PREFERENCE_V" },
    { CSD_STRETCH_H, "CSD_STRETCH_H" },
    { CSD_STRETCH_V, "CSD_STRETCH_V" },
    { CSD_EXTEND_LEFT, "CSD_EXTEND_LEFT" },
    { CSD_EXTEND_RIGHT, "CSD_EXTEND_RIGHT" },
    { CSD_EXTEND_UP, "CSD_EXTEND_UP" },
    { CSD_EXTEND_DOWN, "CSD_EXTEND_DOWN" },
    { CSD_REPEAT_LEFT, "CSD_REPEAT_LEFT" },
    { CSD_REPEAT_RIGHT, "CSD_REPEAT_RIGHT" },
    { CSD_REPEAT_UP, "CSD_REPEAT_UP" },
    { CSD_REPEAT_DOWN, "CSD_REPEAT_DOWN" },
    { CSD_CORNER_EXTRACT, "CSD_CORNER_EXTRACT" },
    { CSD_STORE_CORNER_TOP_LEFT, "CSD_STORE_CORNER_TOP_LEFT" },
    { CSD_STORE_CORNER_BOTTOM_RIGHT, "CSD_STORE_CORNER_BOTTOM_RIGHT" },
    { CSD_OFFSET_SCALE_TOP_LEFT, "CSD_OFFSET_SCALE_TOP_LEFT" },
    { CSD_OFFSET_SCALE_BOTTOM_RIGHT, "CSD_OFFSET_SCALE_BOTTOM_RIGHT" },
    { CSD_POSITION_MODIFIER, "CSD_POSITION_MODIFIER" },
    { CSD_UV_MODIFIER, "CSD_UV_MODIFIER" },
    { CSD_COLOR_MODIFIER, "CSD_COLOR_MODIFIER" },
    { CSD_FLIP_H, "CSD_FLIP_H" },
    { CSD_FLIP_V, "CSD_FLIP_V" },
    { CSD_CROP_TO_FIT, "CSD_CROP_TO_FIT" },
    { CSD_CROP_TO_WIDESCREEN, "CSD_CROP_TO_WIDESCREEN" },
    { CSD_3D, "CSD_3D" },
    { CSD_BUTTON_WINDOW, "CSD_BUTTON_WINDOW" },
    { CSD_CHEVRON, "CSD_CHEVRON" },
    { CSD_CRI_LOGO, "CSD_CRI_LOGO" },
    { CSD_EVENT, "CSD_EVENT" },
    { CSD_LIFE_COUNTER, "CSD_LIFE_COUNTER" },
    { CSD_MULTIPLAYER, "CSD_MULTIPLAYER" },
    { CSD_POD_BASE, "CSD_POD_BASE" },
    { CSD_POD_CLONE, "CSD_POD_CLONE" },
    { CSD_RADARMAP, "CSD_RADARMAP" },
    { CSD_SCENE_DISABLE_MOTION, "CSD_SCENE_DISABLE_MOTION" },
    { CSD_SKIP, "CSD_SKIP" }
};

template <typename T>
static uint64_t ReadFlags(const nlohmann::json& in_rReader, const std::string_view in_key, const std::map<T, const char*>& in_rNameMap)
{
    uint64_t result{};

    if (!in_rReader.contains(in_key) || !in_rReader[in_key].is_array())
        return result;

    for (const auto& item : in_rReader[in_key])
    {
        const auto flagName = item.get<std::string_view>();

        for (const auto& [rFlagValue, rFlagName] : in_rNameMap)
        {
            if (flagName == rFlagName)
            {
                result |= rFlagValue;
                break;
            }
        }
    }

    return result;
}

template <typename T>
static bool WriteFlags(nlohmann::json& in_rWriter, const std::string_view in_key, const uint64_t in_flags, const std::map<T, const char*>& in_rNameMap)
{
    std::vector<std::string> flagNames{};

    for (const auto& [rFlagValue, rFlagName] : in_rNameMap)
    {
        if ((in_flags & rFlagValue) != 0)
            flagNames.push_back(rFlagName);
    }

    in_rWriter[in_key] = flagNames;

    return true;
}

static bool ReadRGBAF32(const nlohmann::json& in_rReader, const std::string_view in_key, Sonicteam::SoX::RGBAF32& io_rColor)
{
    if (!in_rReader.contains(in_key))
        return false;

    if (in_rReader[in_key].contains("R"))
        io_rColor.Data[0] = in_rReader[in_key]["R"];

    if (in_rReader[in_key].contains("G"))
        io_rColor.Data[1] = in_rReader[in_key]["G"];

    if (in_rReader[in_key].contains("B"))
        io_rColor.Data[2] = in_rReader[in_key]["B"];

    if (in_rReader[in_key].contains("A"))
        io_rColor.Data[3] = in_rReader[in_key]["A"];

    return true;
}

static bool WriteRGBAF32(nlohmann::json& in_rWriter, const std::string_view in_key, const Sonicteam::SoX::RGBAF32& in_rColor)
{
    in_rWriter[in_key] =
    {
        { "R", in_rColor.Data[0].get() },
        { "G", in_rColor.Data[1].get() },
        { "B", in_rColor.Data[2].get() },
        { "A", in_rColor.Data[3].get() }
    };

    return true;
}

bool CsdVector2::Read(const nlohmann::json& in_rReader)
{
    if (in_rReader.contains("X"))
        X = in_rReader["X"];

    if (in_rReader.contains("Y"))
        Y = in_rReader["Y"];

    return true;
}

bool CsdVector2::Write(nlohmann::json& in_rWriter)
{
    if (X)
        in_rWriter["X"] = X;

    if (Y)
        in_rWriter["Y"] = Y;

    return true;
}

bool CsdOffsetTransform::Read(const nlohmann::json& in_rReader)
{
    if (in_rReader.contains("X"))
        X = in_rReader["X"];

    if (in_rReader.contains("Y"))
        Y = in_rReader["Y"];

    if (in_rReader.contains("U"))
        U = in_rReader["U"];

    if (in_rReader.contains("V"))
        V = in_rReader["V"];

    return true;
}

bool CsdOffsetTransform::Write(nlohmann::json& in_rWriter)
{
    if (X)
        in_rWriter["X"] = X;

    if (Y)
        in_rWriter["Y"] = Y;

    if (U)
        in_rWriter["U"] = U;

    if (V)
        in_rWriter["V"] = V;

    return true;
}

bool CsdVertexModifier::Read(const nlohmann::json& in_rReader)
{
    CsdOffsetTransform::Read(in_rReader);

    ReadRGBAF32(in_rReader, "Color", Color);

    if (in_rReader.contains("ColorMode"))
        ColorMode = in_rReader["ColorMode"];

    return true;
}

bool CsdVertexModifier::Write(nlohmann::json& in_rWriter)
{
    CsdOffsetTransform::Write(in_rWriter);

    if (Color != Sonicteam::SoX::RGBAF32{ { 1.0f, 1.0f, 1.0f, 1.0f } })
        WriteRGBAF32(in_rWriter, "Color", Color);

    if (ColorMode != ColorMode::Multiply)
        in_rWriter["ColorMode"] = ColorMode;

    return true;
}

bool CsdExtendTransform::Read(const nlohmann::json& in_rReader)
{
    if (in_rReader.contains("TopLeft"))
        TopLeft.Read(in_rReader["TopLeft"]);

    if (in_rReader.contains("BottomRight"))
        BottomRight.Read(in_rReader["BottomRight"]);

    return true;
}

bool CsdExtendTransform::Write(nlohmann::json& in_rWriter)
{
    if (TopLeft != CsdVector2(1.0f, 1.0f))
        TopLeft.Write(in_rWriter);

    if (BottomRight != CsdVector2(1.0f, 1.0f))
        BottomRight.Write(in_rWriter);

    return true;
}

bool CsdVertexModifierGroup::Read(const nlohmann::json& in_rReader)
{
    Flags |= ReadFlags(in_rReader, "Flags", g_CsdFlagsNames);

    if (in_rReader.contains("TL"))
        TL.Read(in_rReader["TL"]);

    if (in_rReader.contains("BL"))
        BL.Read(in_rReader["BL"]);

    if (in_rReader.contains("TR"))
        TR.Read(in_rReader["TR"]);

    if (in_rReader.contains("BR"))
        BR.Read(in_rReader["BR"]);

    if (in_rReader.contains("Offset"))
        Offset.Read(in_rReader["Offset"]);

    if (in_rReader.contains("Extend"))
        Extend.Read(in_rReader["Extend"]);

    if (in_rReader.contains("Slices"))
    {
        for (const auto& [rIndex, rSlice] : in_rReader["Slices"].items())
        {
            CsdVertexModifierGroup slice{};

            if (!rSlice.is_null())
                slice.Read(rSlice);

            Slices.push_back(slice);
        }
    }

    return true;
}

bool CsdVertexModifierGroup::Write(nlohmann::json& in_rWriter)
{
    if (Flags != 0)
        WriteFlags(in_rWriter, "Flags", Flags, g_CsdFlagsNames);

    if (!TL.IsDefault())
        TL.Write(in_rWriter["TL"]);

    if (!BL.IsDefault())
        BL.Write(in_rWriter["BL"]);

    if (!TR.IsDefault())
        TR.Write(in_rWriter["TR"]);

    if (!BR.IsDefault())
        BR.Write(in_rWriter["BR"]);

    if (!Offset.IsDefault())
        Offset.Write(in_rWriter["Offset"]);

    if (!Extend.IsDefault())
        Extend.Write(in_rWriter["Extend"]);

    if (!Slices.empty())
    {
        for (size_t i = 0; i < Slices.size(); i++)
            Slices[i].Write(in_rWriter["Slices"][i]);
    }

    return true;
}

bool CsdAlignmentModifier::Read(const nlohmann::json& in_rReader)
{
    Flags |= ReadFlags(in_rReader, "Flags", g_CsdFlagsNames);

    if (in_rReader.contains("Base"))
        Base.Read(in_rReader["Base"]);

    if (in_rReader.contains("Repeat"))
        Repeat.Read(in_rReader["Repeat"]);

    return true;
}

bool CsdAlignmentModifier::Write(nlohmann::json& in_rWriter)
{
    if (Flags)
        WriteFlags(in_rWriter, "Flags", Flags, g_CsdFlagsNames);

    if (!Base.IsDefault())
        Base.Write(in_rWriter["Base"]);

    if (!Repeat.IsDefault())
        Repeat.Write(in_rWriter["Repeat"]);

    return true;
}

bool CsdAlignmentModifierGroup::Read(const nlohmann::json& in_rReader)
{
    Flags |= ReadFlags(in_rReader, "Flags", g_CsdFlagsNames);

    if (in_rReader.contains("Any"))
    {
        CsdAlignmentModifier modifier{};

        modifier.Read(in_rReader["Any"]);

        Edge = Center = modifier;
    }
    else
    {
        if (in_rReader.contains("Edge"))
            Edge.Read(in_rReader["Edge"]);

        if (in_rReader.contains("Center"))
            Center.Read(in_rReader["Center"]);
    }

    if (in_rReader.contains("CornerMax"))
        CornerMax = in_rReader["CornerMax"];

    if (in_rReader.contains("CornerIndex"))
        CornerIndex = std::clamp(size_t(in_rReader["CornerIndex"]), size_t(0), g_csdCorners.size());

    return true;
}

bool CsdAlignmentModifierGroup::Write(nlohmann::json& in_rWriter)
{
    if (Flags)
        WriteFlags(in_rWriter, "Flags", Flags, g_CsdFlagsNames);

    if (Edge == Center && !Edge.IsDefault())
    {
        Edge.Write(in_rWriter["Any"]);
    }
    else
    {
        if (!Edge.IsDefault())
            Edge.Write(in_rWriter["Edge"]);

        if (!Center.IsDefault())
            Center.Write(in_rWriter["Center"]);
    }

    if (CornerMax)
        in_rWriter["CornerMax"] = CornerMax;

    if (CornerIndex)
        in_rWriter["CornerIndex"] = CornerIndex;

    return true;
}

bool CsdModifier::Read(const nlohmann::json& in_rReader)
{
    Flags |= ReadFlags(in_rReader, "Flags", g_CsdFlagsNames);

    if (in_rReader.contains("Ultrawide"))
        Ultrawide.Read(in_rReader["Ultrawide"]);

    if (in_rReader.contains("Narrow"))
        Narrow.Read(in_rReader["Narrow"]);

    return true;
}

bool CsdModifier::Write(nlohmann::json& in_rWriter)
{
    WriteFlags(in_rWriter, "Flags", Flags, g_CsdFlagsNames);

    Ultrawide.Write(in_rWriter["Ultrawide"]);
    Narrow.Write(in_rWriter["Narrow"]);

    return true;
}

uint64_t CsdModifier::GetFlags() const
{
    auto result = Flags;

    const auto setAspectRatioFlags = [&](const CsdAlignmentModifierGroup& in_rModifier)
    {
        auto& rAlignment = Config::UIAlignmentMode == EUIAlignmentMode::Edge
            ? in_rModifier.Edge
            : in_rModifier.Center;

        result |= in_rModifier.Flags | rAlignment.Flags | rAlignment.Base.Flags;
    };

    if (g_aspectRatio > WIDE_ASPECT_RATIO)
    {
        setAspectRatioFlags(Ultrawide);
    }
    else if (g_aspectRatio < WIDE_ASPECT_RATIO)
    {
        setAspectRatioFlags(Narrow);
    }
    else
    {
        // Remove all flags if the aspect ratio is 16:9.
        result &= ~(result & ~CSD_RETAINED_SPECIAL_FLAGS);
        return result;
    }

    if (Config::UIAlignmentMode == EUIAlignmentMode::Centre || BlackBar::IsVisible())
    {
        if (g_aspectRatio > WIDE_ASPECT_RATIO && (result & CSD_ALIGN_IGNORE_PREFERENCE_H) == 0)
        {
            // Remove horizontal alignments at wide aspect ratios.
            result &= ~(CSD_ALIGN_LEFT | CSD_ALIGN_RIGHT);
        }
        else if (g_aspectRatio < WIDE_ASPECT_RATIO && (result & CSD_ALIGN_IGNORE_PREFERENCE_V) == 0)
        {
            // Remove vertical alignments at narrow aspect ratios.
            result &= ~(CSD_ALIGN_TOP | CSD_ALIGN_BOTTOM);
        }

        // Don't adjust CRI logo at 16:9 or ultrawide, or when using centre alignment.
        if (g_aspectRatio >= WIDE_ASPECT_RATIO || Config::UIAlignmentMode == EUIAlignmentMode::Centre)
            result &= ~CSD_CRI_LOGO;
    }

    return result;
}

std::string CsdModifier::ToString()
{
    nlohmann::json json{};

    Write(json);

    return json.dump(4);
}
