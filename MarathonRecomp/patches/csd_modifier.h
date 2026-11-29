#pragma once

#include <api/Marathon.h>
#include <utils/i_json_serializable.h>

enum CsdFlags : uint64_t
{
    CSD_ALIGN_CENTER = (0 << 0),
    CSD_ALIGN_TOP = (1 << 0),
    CSD_ALIGN_LEFT = (1 << 1),
    CSD_ALIGN_BOTTOM = (1 << 2),
    CSD_ALIGN_RIGHT = (1 << 3),
    CSD_ALIGN_TOP_LEFT = CSD_ALIGN_TOP | CSD_ALIGN_LEFT,
    CSD_ALIGN_TOP_RIGHT = CSD_ALIGN_TOP | CSD_ALIGN_RIGHT,
    CSD_ALIGN_BOTTOM_LEFT = CSD_ALIGN_BOTTOM | CSD_ALIGN_LEFT,
    CSD_ALIGN_BOTTOM_RIGHT = CSD_ALIGN_BOTTOM | CSD_ALIGN_RIGHT,
    CSD_ALIGN_IGNORE_PREFERENCE_H = (1 << 4),
    CSD_ALIGN_IGNORE_PREFERENCE_V = (1 << 5),
    CSD_ALIGN_IGNORE_PREFERENCE = CSD_ALIGN_IGNORE_PREFERENCE_H | CSD_ALIGN_IGNORE_PREFERENCE_V,

    CSD_STRETCH_H = (1 << 6),
    CSD_STRETCH_V = (1 << 7),
    CSD_STRETCH = CSD_STRETCH_H | CSD_STRETCH_V,

    CSD_EXTEND_LEFT = (1 << 8),
    CSD_EXTEND_RIGHT = (1 << 9),
    CSD_EXTEND_UP = (1 << 10),
    CSD_EXTEND_DOWN = (1 << 11),
    CSD_EXTEND_H = CSD_EXTEND_LEFT | CSD_EXTEND_RIGHT,
    CSD_EXTEND_V = CSD_EXTEND_UP | CSD_EXTEND_DOWN,
    CSD_EXTEND = CSD_EXTEND_H | CSD_EXTEND_V,

    CSD_REPEAT_LEFT = (1 << 12),
    CSD_REPEAT_RIGHT = (1 << 13),
    CSD_REPEAT_UP = (1 << 14),
    CSD_REPEAT_DOWN = (1 << 15),
    CSD_REPEAT_H = CSD_REPEAT_LEFT | CSD_REPEAT_RIGHT,
    CSD_REPEAT_V = CSD_REPEAT_UP | CSD_REPEAT_DOWN,
    CSD_REPEAT_ALL = CSD_REPEAT_H | CSD_REPEAT_V,

    CSD_CORNER_EXTRACT = (1 << 16),
    CSD_STORE_CORNER_TOP_LEFT = (1 << 17),
    CSD_STORE_CORNER_BOTTOM_RIGHT = (1 << 18),
    CSD_OFFSET_SCALE_TOP_LEFT = (1 << 19),
    CSD_OFFSET_SCALE_BOTTOM_RIGHT = (1 << 20),

    CSD_POSITION_MODIFIER = (1 << 21),
    CSD_UV_MODIFIER = (1 << 22),
    CSD_COLOR_MODIFIER = (1 << 23),

    CSD_FLIP_H = (1 << 24),
    CSD_FLIP_V = (1 << 25),
    CSD_FLIP = CSD_FLIP_H | CSD_FLIP_V,

    CSD_CROP_TO_FIT = (1 << 26),
    CSD_CROP_TO_WIDESCREEN = (1 << 27),

    CSD_3D = (1 << 28),
    CSD_BUTTON_WINDOW = (1 << 29),
    CSD_CHEVRON = (1 << 30),
    CSD_CRI_LOGO = (1U << 31),
    CSD_EVENT = (1ULL << 32),
    CSD_LIFE_COUNTER = (1ULL << 33),
    CSD_MULTIPLAYER = (1ULL << 34),
    CSD_POD_BASE = (1ULL << 35),
    CSD_POD_CLONE = (1ULL << 36),
    CSD_RADARMAP = (1ULL << 37),
    CSD_RETAINED_SPECIAL_FLAGS = CSD_BUTTON_WINDOW | CSD_RADARMAP | CSD_LIFE_COUNTER,

    CSD_SCENE_DISABLE_MOTION = (1ULL << 38),
    CSD_SKIP = (1ULL << 39)
};

extern std::map<uint64_t, const char*> g_CsdFlagsNames;

enum CsdVertexID
{
    CSD_TL,
    CSD_BL,
    CSD_TR,
    CSD_BR
};

class CsdVector2 : public IJsonSerializable
{
public:
    float X{};
    float Y{};

    CsdVector2() = default;
    CsdVector2(float in_x, float in_y) : X(in_x), Y(in_y) {}

    virtual bool Read(const nlohmann::json& in_rReader) override;
    virtual bool Write(nlohmann::json& in_rWriter) override;

    bool IsZero() const
    {
        return X == 0 && Y == 0;
    }

    bool operator==(const CsdVector2& in_rOther) const
    {
        return X == in_rOther.X && Y == in_rOther.Y;
    }
};

class CsdOffsetTransform : public IJsonSerializable
{
public:
    float X{};
    float Y{};
    float U{};
    float V{};

    virtual bool Read(const nlohmann::json& in_rReader) override;
    virtual bool Write(nlohmann::json& in_rWriter) override;

    bool IsDefault() const
    {
        return X == 0 && Y == 0 && U == 0 && V == 0;
    }

    bool operator==(const CsdOffsetTransform& in_rOther) const
    {
        return X == in_rOther.X &&
               Y == in_rOther.Y &&
               U == in_rOther.U &&
               V == in_rOther.V;
    }
};

class CsdVertexModifier : public CsdOffsetTransform
{
public:
    enum class ColorMode
    {
        Multiply,
        Set
    };

    Sonicteam::SoX::RGBAF32 Color{};
    ColorMode ColorMode{};

    virtual bool Read(const nlohmann::json& in_rReader) override;
    virtual bool Write(nlohmann::json& in_rWriter) override;

    void ApplyColorModifier(Chao::CSD::Vertex* in_pVertex) const
    {
        switch (ColorMode)
        {
            case ColorMode::Multiply:
                in_pVertex->Color *= Color;
                break;

            case ColorMode::Set:
                in_pVertex->Color.SetChannelNormalized(Sonicteam::SoX::ColorChannel_R, Color.Data[0]);
                in_pVertex->Color.SetChannelNormalized(Sonicteam::SoX::ColorChannel_G, Color.Data[1]);
                in_pVertex->Color.SetChannelNormalized(Sonicteam::SoX::ColorChannel_B, Color.Data[2]);
                in_pVertex->Color.SetChannelNormalized(Sonicteam::SoX::ColorChannel_A, Color.Data[3]);
                break;
        }
    }

    bool IsDefault() const
    {
        return CsdOffsetTransform::IsDefault() &&
               Color == Sonicteam::SoX::RGBAF32() &&
               ColorMode == ColorMode::Multiply;
    }

    bool operator==(const CsdVertexModifier& in_rOther) const
    {
        return CsdOffsetTransform::operator==(in_rOther) &&
               Color == in_rOther.Color &&
               ColorMode == in_rOther.ColorMode;
    }
};

class CsdExtendTransform : public IJsonSerializable
{
public:
    CsdVector2 TopLeft{ 1.0f, 1.0f };
    CsdVector2 BottomRight{ 1.0f, 1.0f };

    virtual bool Read(const nlohmann::json& in_rReader) override;
    virtual bool Write(nlohmann::json& in_rWriter) override;

    bool IsDefault() const
    {
        return TopLeft == CsdVector2(1.0f, 1.0f) &&
               BottomRight == CsdVector2(1.0f, 1.0f);
    }

    bool operator==(const CsdExtendTransform& in_rOther) const
    {
        return TopLeft == in_rOther.TopLeft &&
               BottomRight == in_rOther.BottomRight;
    }
};

class CsdVertexModifierGroup : public IJsonSerializable
{
public:
    uint64_t Flags{};

    CsdVertexModifier TL{};
    CsdVertexModifier BL{};
    CsdVertexModifier TR{};
    CsdVertexModifier BR{};

    CsdOffsetTransform Offset{};
    CsdExtendTransform Extend{};

    std::vector<CsdVertexModifierGroup> Slices{};

    virtual bool Read(const nlohmann::json& in_rReader) override;
    virtual bool Write(nlohmann::json& in_rWriter) override;

    bool IsDefault() const
    {
        return Flags == 0 &&
               TL.IsDefault() &&
               BL.IsDefault() &&
               TR.IsDefault() &&
               BR.IsDefault() &&
               Offset.IsDefault() &&
               Extend.IsDefault() &&
               Slices.empty();
    }

    CsdVertexModifier& GetVertexModifier(const CsdVertexID in_id)
    {
        switch (in_id)
        {
            case CSD_TL: return TL;
            case CSD_BL: return BL;
            case CSD_TR: return TR;
            case CSD_BR: return BR;
        }

        return TL;
    }

    size_t GetTotalSliceCount() const
    {
        size_t result = Slices.size();

        for (const auto& rSlice : Slices)
            result += rSlice.GetTotalSliceCount();

        return result;
    }

    bool operator==(const CsdVertexModifierGroup& in_rOther) const
    {
        return Flags == in_rOther.Flags &&
               TL == in_rOther.TL &&
               BL == in_rOther.BL &&
               TR == in_rOther.TR &&
               BR == in_rOther.BR &&
               Offset == in_rOther.Offset &&
               Extend == in_rOther.Extend &&
               Slices == in_rOther.Slices;
    }
};

class CsdAlignmentModifier : public IJsonSerializable
{
public:
    uint64_t Flags{};

    CsdVertexModifierGroup Base{};
    CsdVertexModifierGroup Repeat{};

    virtual bool Read(const nlohmann::json& in_rReader) override;
    virtual bool Write(nlohmann::json& in_rWriter) override;

    bool IsDefault() const
    {
        return Flags == 0 &&
               Base.IsDefault() &&
               Repeat.IsDefault();
    }

    bool operator==(const CsdAlignmentModifier& in_rOther) const
    {
        return Flags == in_rOther.Flags &&
               Base == in_rOther.Base &&
               Repeat == in_rOther.Repeat;
    }
};

class CsdAlignmentModifierGroup : public IJsonSerializable
{
public:
    uint64_t Flags{};

    CsdAlignmentModifier Edge{};
    CsdAlignmentModifier Center{};

    float CornerMax{};
    int CornerIndex{};

    virtual bool Read(const nlohmann::json& in_rReader) override;
    virtual bool Write(nlohmann::json& in_rWriter) override;

    bool IsDefault() const
    {
        return Flags == 0 &&
               Edge.IsDefault() &&
               Center.IsDefault() &&
               CornerMax != 0 &&
               CornerIndex != 0;
    }

    bool operator==(const CsdAlignmentModifierGroup& in_rOther) const
    {
        return Flags == in_rOther.Flags &&
               Edge == in_rOther.Edge &&
               Center == in_rOther.Center &&
               CornerMax == in_rOther.CornerMax &&
               CornerIndex == in_rOther.CornerIndex;
    }
};

class CsdModifier : public IJsonSerializable
{
public:
    std::string Path{};
    std::string TemplatePath{};

    uint64_t Flags{};

    CsdAlignmentModifierGroup Ultrawide{};
    CsdAlignmentModifierGroup Narrow{};

    virtual bool Read(const nlohmann::json& in_rReader) override;
    virtual bool Write(nlohmann::json& in_rWriter) override;

    size_t GetSize() const
    {
        size_t result = sizeof(CsdModifier);

        const auto addAlignmentModifierGroupSize = [&](const CsdAlignmentModifierGroup& in_rModifier)
        {
            result += in_rModifier.Edge.Base.GetTotalSliceCount() * sizeof(CsdVertexModifierGroup);
            result += in_rModifier.Edge.Repeat.GetTotalSliceCount() * sizeof(CsdVertexModifierGroup);
            result += in_rModifier.Center.Base.GetTotalSliceCount() * sizeof(CsdVertexModifierGroup);
            result += in_rModifier.Center.Repeat.GetTotalSliceCount() * sizeof(CsdVertexModifierGroup);
        };

        addAlignmentModifierGroupSize(Ultrawide);
        addAlignmentModifierGroupSize(Narrow);

        return result;
    }

    uint64_t GetFlags() const;

    std::string ToString();

    bool operator==(const CsdModifier& in_rOther) const
    {
        return Path == in_rOther.Path &&
               TemplatePath == in_rOther.TemplatePath &&
               Flags == in_rOther.Flags &&
               Ultrawide == in_rOther.Ultrawide &&
               Narrow == in_rOther.Narrow;
    }
};
