#include "csd_modifier_manager.h"
#include <os/logger.h>
#include <patches/aspect_ratio_patches.h>
#include <res/csd_modifiers.json.h>
#include <ui/black_bar.h>
#include <ui/imgui_utils.h>
#include <user/config.h>
#include <utils/string_utils.h>
#include <app.h>
#include <decompressor.h>
#include <nfd.h>
#include <xxHashMap.h>

static Mutex g_Mutex{};
static xxHashMap<CsdModifier> g_Templates{};
static xxHashMap<CsdModifier> g_Modifiers{};
static std::map<Chao::CSD::Project*, ptrdiff_t> g_Projects{};
static std::map<const void*, XXH64_hash_t> g_Paths{};

static void EmplacePath(Chao::CSD::Project* in_pProject, const void* in_pKey, const std::string_view in_value)
{
    std::lock_guard lock(g_Mutex);

    const auto hash = HashStr(in_value);
    g_Paths[in_pKey] = hash;

    auto length = reinterpret_cast<ptrdiff_t>(in_pKey) - reinterpret_cast<ptrdiff_t>(in_pProject);

    if (const auto it = g_Projects.find(in_pProject); it != g_Projects.end())
        length = std::max(it->second, length);

    g_Projects[in_pProject] = length;

#ifdef _DEBUG
    printf("[*] CSD hierarchy: %s (0x%llx) (0x%llx)\n", in_value.data(), hash, reinterpret_cast<uintptr_t>(in_pKey));
#endif
}

static void TraverseCast(Chao::CSD::Project* in_pProject, Chao::CSD::Scene* in_pScene, const uint32_t in_castNodeIndex, Chao::CSD::CastNode* in_pCastNode, const uint32_t in_castIndex, const std::string& in_rParentPath)
{
    if (in_castIndex == ~0)
        return;

    TraverseCast(in_pProject, in_pScene, in_castNodeIndex, in_pCastNode, in_pCastNode->pCastLinks[in_castIndex].SiblingCastIndex, in_rParentPath);

    std::string path = in_rParentPath;

    for (size_t i = 0; i < in_pScene->CastCount; i++)
    {
        auto& rCastIndex = in_pScene->pCastIndexes[i];

        if (rCastIndex.CastNodeIndex == in_castNodeIndex && rCastIndex.CastIndex == in_castIndex)
        {
            path += rCastIndex.pCastName;
            break;
        }
    }

    EmplacePath(in_pProject, in_pCastNode->pCasts[in_castIndex].get(), path);

    if (in_pCastNode->RootCastIndex == in_castIndex)
        EmplacePath(in_pProject, in_pCastNode, path);

    path += '/';

    TraverseCast(in_pProject, in_pScene, in_castNodeIndex, in_pCastNode, in_pCastNode->pCastLinks[in_castIndex].ChildCastIndex, path);
}

static void TraverseScene(Chao::CSD::Project* in_pProject, Chao::CSD::Scene* in_pScene, std::string in_path)
{
    EmplacePath(in_pProject, in_pScene, in_path);

    in_path += '/';

    for (size_t i = 0; i < in_pScene->CastNodeCount; i++)
    {
        auto& rCastNode = in_pScene->pCastNodes[i];
        TraverseCast(in_pProject, in_pScene, i, &rCastNode, rCastNode.RootCastIndex, in_path);
    }
}

static void TraverseSceneNode(Chao::CSD::Project* in_pProject, Chao::CSD::SceneNode* in_pSceneNode, std::string in_path)
{
    EmplacePath(in_pProject, in_pSceneNode, in_path);

    in_path += '/';

    for (size_t i = 0; i < in_pSceneNode->SceneCount; i++)
    {
        auto& rSceneIndex = in_pSceneNode->pSceneIndexes[i];
        TraverseScene(in_pProject, in_pSceneNode->pScenes[rSceneIndex.SceneIndex], in_path + rSceneIndex.pSceneName.get());
    }

    for (size_t i = 0; i < in_pSceneNode->SceneNodeCount; i++)
    {
        auto& rSceneNodeIndex = in_pSceneNode->pSceneNodeIndexes[i];
        TraverseSceneNode(in_pProject, &in_pSceneNode->pSceneNodes[rSceneNodeIndex.SceneNodeIndex], in_path + rSceneNodeIndex.pSceneNodeName.get());
    }
}

// Sonicteam::CsdResource::Create
PPC_FUNC_IMPL(__imp__sub_82617570);
PPC_FUNC(sub_82617570)
{
    const auto pFilePath = reinterpret_cast<stdx::string*>(base + ctx.r4.u32);

    __imp__sub_82617570(ctx, base);

    if (!ctx.r3.u32)
        return;

    const auto ppCsdObject = PPC_LOAD_U32(ctx.r3.u32);

    if (!ppCsdObject)
        return;

    const auto pCsdObject = reinterpret_cast<Sonicteam::CsdObject*>(base + ppCsdObject);

    if (!pCsdObject)
        return;

    const auto pCsdProject = pCsdObject->m_pCsdProject.get();

    if (!pCsdProject)
        return;

    std::string_view filePath = pFilePath->c_str();

    LOGFN_UTILITY("CSD loaded: {} (0x{:08X})", filePath, reinterpret_cast<uintptr_t>(pCsdProject));

    // Maps to ELanguages enum.
    static constexpr std::array<std::string_view, 7> suffixes =
    {
        "",
        "_English",
        "_Japanese",
        "_German",
        "_French",
        "_Spanish",
        "_Italian"
    };

    const auto suffixIndex = int(Config::Language.Value);

    if (suffixIndex > 0)
    {
        const auto& rSuffix = suffixes[suffixIndex];

        const auto filePathLength = filePath.size();
        const auto suffixLength = rSuffix.size();

        if (suffixLength < filePathLength)
        {
            const auto suffixStart = filePathLength - suffixLength;
            const auto filePathSuffix = filePath.substr(suffixStart);

            // Truncate language names to redirect CSD modifiers.
            if (StringUtils::Compare(filePathSuffix, rSuffix, false))
            {
                filePath = filePath.substr(0, suffixStart);

                LOGFN_UTILITY("CSD modifier(s) redirected: {}", filePath);
            }
        }
    }

    TraverseSceneNode(pCsdProject->m_pResource, pCsdProject->m_pResource->pRootNode, std::string(filePath));
}

// Chao::CSD::CProject::~CProject
PPC_FUNC_IMPL(__imp__sub_825CE5F0);
PPC_FUNC(sub_825CE5F0)
{
    const auto pProject = reinterpret_cast<Chao::CSD::CProject*>(base + ctx.r3.u32);

    std::lock_guard lock(g_Mutex);

    const auto key = pProject->m_pResource.get();

    if (const auto it = g_Projects.find(key); it != g_Projects.end())
    {
        const auto length = g_Projects[key];
        const auto end = reinterpret_cast<uint8_t*>(key) + length;

        const auto lower = g_Paths.lower_bound(key);
        const auto upper = g_Paths.upper_bound(end);

        g_Paths.erase(lower, upper);
        g_Projects.erase(key);

        LOGFN_UTILITY("CSD freed: 0x{:08X} - 0x{:08X}", uintptr_t(key), uintptr_t(end));
    }
    else
    {
        LOGFN_ERROR("CSD leaked: 0x{:08X}", uintptr_t(key));
    }

    __imp__sub_825CE5F0(ctx, base);
}

CsdModifierManager::Status CsdModifierManager::Read(const nlohmann::json& in_rReader)
{
    if (!in_rReader.contains("Version"))
        return Status::MissingVersion;

    const size_t version = in_rReader["Version"];

    if (version != Version)
        return Status::UnsupportedVersion;

    const auto readModifiers = [&](const std::string_view in_name, xxHashMap<CsdModifier>& in_rModifiers)
    {
        for (const auto& [rPath, rModifier] : in_rReader[in_name].items())
        {
            CsdModifier modifier{};

            if (rModifier.contains("Template"))
            {
                const auto& rTemplatePath = rModifier["Template"].get_ref<const std::string&>();

                if (const auto pTemplate = FindTemplate(rTemplatePath))
                    modifier = *pTemplate;

                modifier.TemplatePath = rTemplatePath;
            }

            if (!modifier.Read(rModifier))
                continue;

            modifier.Path = rPath;

            in_rModifiers[HashStr(rPath)] = modifier;
        }
    };

    if (in_rReader.contains("Templates"))
        readModifiers("Templates", g_Templates);

    if (in_rReader.contains("Modifiers"))
    {
        readModifiers("Modifiers", g_Modifiers);
    }
    else
    {
        return Status::MissingModifiers;
    }

    return Status::Success;
}

CsdModifierManager::Status CsdModifierManager::Read(const std::filesystem::path& in_rPath)
{
    auto file = std::ifstream(in_rPath);

    if (!file)
        return Status::IOError;

    nlohmann::json json{};

    try
    {
        json = nlohmann::json::parse(file);
    }
    catch (const nlohmann::json::parse_error& ex)
    {
        LOGFN_ERROR("{}", ex.what());
        return Status::ParseError;
    }

    return Read(json);
}

CsdModifierManager::Status CsdModifierManager::Read()
{
    Status result{};
    nlohmann::json json{};

    try
    {
        const auto data = decompressZstd(g_csd_modifiers, g_csd_modifiers_uncompressed_size);
        json = nlohmann::json::parse(data.get(), data.get() + g_csd_modifiers_uncompressed_size);
    }
    catch (const nlohmann::json::parse_error& ex)
    {
        LOGFN_ERROR("{}", ex.what());
        result = Status::ParseError;
    }

    if (result == Status::Success)
        result = Read(json);

    if (result != Status::Success)
        LOGF_IMPL(os::logger::ELogType::Error, "CSD Modifier Manager", "{}", GetStatusMessage(result));

    return result;
}

CsdModifierManager::Status CsdModifierManager::Write(const std::filesystem::path& in_rPath)
{
    auto file = std::ofstream(in_rPath);

    if (!file)
        return Status::IOError;

    nlohmann::json json{};

    json["Version"] = Version;

    // Templates aren't exported here, as the modifiers that use them
    // may override their values, so they're not entirely accurate.
    for (auto& rModifier : g_Modifiers)
        rModifier.second.Write(json["Modifiers"][rModifier.second.Path]);

    file << json.dump(4) << std::endl;

    return Status::Success;
}

const char* CsdModifierManager::GetStatusMessage(const Status in_status)
{
    return ms_StatusMessages[int(in_status)];
}

void CsdModifierManager::Add(const CsdModifier& in_rModifier)
{
    std::lock_guard lock(g_Mutex);
    g_Modifiers[HashStr(in_rModifier.Path)] = in_rModifier;
}

bool CsdModifierManager::Remove(const std::string_view in_key)
{
    std::lock_guard lock(g_Mutex);
    return g_Modifiers.erase(HashStr(in_key));
}

CsdModifier* CsdModifierManager::FindTemplate(const std::string_view in_path)
{
    const auto it = g_Templates.find(HashStr(in_path));

    if (it == g_Templates.end())
        return nullptr;

    return &it->second;
}

CsdModifier* CsdModifierManager::FindModifier(const std::string_view in_path)
{
    const auto it = g_Modifiers.find(HashStr(in_path));

    if (it == g_Modifiers.end())
        return nullptr;

    return &it->second;
}

CsdModifier* CsdModifierManager::FindModifier(const uint32_t in_data)
{
    std::lock_guard lock(g_Mutex);

    const auto path = g_Paths.find(g_memory.Translate(in_data));

    if (path != g_Paths.end())
    {
        const auto hash = path->second;
        const auto it = g_Modifiers.find(hash);

        if (it != g_Modifiers.end())
            return &it->second;
    }

    return nullptr;
}

static bool CreateFlagsTable(const std::string_view in_id, const std::map<uint64_t, const char*>& in_rNameMap, const ImVec2& in_rSize = { 0, 0 })
{
    const auto tableFlags = ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollX | ImGuiTableFlags_ScrollY;
    const auto result = ImGui::BeginTable(in_id.data(), static_cast<int>(in_rNameMap.size() + 1), tableFlags, in_rSize);

    if (!result)
        return result;

    ImGui::TableSetupScrollFreeze(1, 0);
    ImGui::TableSetupColumn("");

    for (const auto& [rFlag, rName] : in_rNameMap)
        ImGui::TableSetupColumn(rName, ImGuiTableColumnFlags_AngledHeader);

    ImGui::TableAngledHeadersRow();

    return result;
}

static void CreateFlagsRow(const char* in_pLabel, uint64_t* in_pFlags, const std::map<uint64_t, const char*>& in_rNameMap)
{
    ImGui::TableNextRow();
    ImGui::TableNextColumn();
    ImGui::AlignTextToFramePadding();
    ImGui::Text("%s", in_pLabel);

    for (const auto& [rFlag, rName] : in_rNameMap)
    {
        // ImU64 isn't compatible with uint64_t on Linux.
        auto flags = static_cast<ImU64>(*in_pFlags);

        ImGui::TableNextColumn();
        ImGui::PushID(std::format("{}##{}", in_pLabel, rName).c_str());
        ImGui::CheckboxFlags("", &flags, static_cast<ImU64>(rFlag));
        ImGui::PopID();

        *in_pFlags = flags;
    }
}

static void DragRGBAF32(const char* in_pLabel, Sonicteam::SoX::RGBAF32* in_pColor, const float in_speed = 0.01f)
{
    ImGui::PushID(in_pLabel);
    ImGui::PushStyleVar(ImGuiStyleVar_CellPadding, ImVec2(2.0f, 0.0f));

    if (ImGui::BeginTable("##RGBA", 5))
    {
        constexpr float min = 0.0f;
        constexpr float max = 1.0f;

        float r = in_pColor->Data[0].get();
        float g = in_pColor->Data[1].get();
        float b = in_pColor->Data[2].get();
        float a = in_pColor->Data[3].get();

        ImGui::TableNextColumn();
        ImGui::SetNextItemWidth(-FLT_MIN);
        ImGui::DragScalar("##R", ImGuiDataType_Float, &r, in_speed, &min, &max);
        ImGui::TableNextColumn();
        ImGui::SetNextItemWidth(-FLT_MIN);
        ImGui::DragScalar("##G", ImGuiDataType_Float, &g, in_speed, &min, &max);
        ImGui::TableNextColumn();
        ImGui::SetNextItemWidth(-FLT_MIN);
        ImGui::DragScalar("##B", ImGuiDataType_Float, &b, in_speed, &min, &max);
        ImGui::TableNextColumn();
        ImGui::SetNextItemWidth(-FLT_MIN);
        ImGui::DragScalar("##A", ImGuiDataType_Float, &a, in_speed, &min, &max);
        ImGui::TableNextColumn();
        ImGui::AlignTextToFramePadding();
        ImGui::Text("%s", in_pLabel);
        ImGui::TableNextColumn();

        in_pColor->Data[0] = r;
        in_pColor->Data[1] = g;
        in_pColor->Data[2] = b;
        in_pColor->Data[3] = a;

        ImGui::EndTable();
    }

    ImGui::PopStyleVar();
    ImGui::PopID();
}

static void DrawFlagsNode(const char* in_pLabel, uint64_t* in_pFlags, const std::map<uint64_t, const char*>& in_rNameMap, const ImVec2& in_rSize = { 0, 0 })
{
    if (ImGui::TreeNode(in_pLabel))
    {
        if (CreateFlagsTable(in_pLabel, in_rNameMap, in_rSize))
        {
            CreateFlagsRow(in_pLabel, in_pFlags, in_rNameMap);
            ImGui::EndTable();
        }

        ImGui::TreePop();
    }
}

static void DrawPositionModifierNode(const char* in_pLabel, CsdVertexModifierGroup* in_pModifier, const float in_speed = 1.0f)
{
    if (ImGui::TreeNode(in_pLabel))
    {
        ImGui::DragFloat2("Top Left", &in_pModifier->TL.X, in_speed);
        ImGui::DragFloat2("Bottom Left", &in_pModifier->BL.X, in_speed);
        ImGui::DragFloat2("Top Right", &in_pModifier->TR.X, in_speed);
        ImGui::DragFloat2("Bottom Right", &in_pModifier->BR.X, in_speed);
        ImGui::DragFloat2("All", &in_pModifier->Offset.X, in_speed);

        if (ImGui::TreeNode("Extend Bias"))
        {
            ImGui::DragFloat2("Top Left", &in_pModifier->Extend.TopLeft.X, 0.01f);
            ImGui::DragFloat2("Bottom Right", &in_pModifier->Extend.BottomRight.X, 0.01f);
            ImGui::TreePop();
        }

        ImGui::TreePop();
    }
}

static void DrawUVModifierNode(const char* in_pLabel, CsdVertexModifierGroup* in_pModifier, const float in_speed = 0.01f)
{
    if (ImGui::TreeNode(in_pLabel))
    {
        ImGui::DragFloat2("Top Left", &in_pModifier->TL.U, in_speed);
        ImGui::DragFloat2("Bottom Left", &in_pModifier->BL.U, in_speed);
        ImGui::DragFloat2("Top Right", &in_pModifier->TR.U, in_speed);
        ImGui::DragFloat2("Bottom Right", &in_pModifier->BR.U, in_speed);
        ImGui::DragFloat2("All", &in_pModifier->Offset.U, in_speed);
        ImGui::TreePop();
    }
}

static void DrawColorModifierNode(const char* in_pLabel, CsdVertexModifierGroup* in_pModifier, const float in_speed = 0.01f)
{
    if (ImGui::TreeNode(in_pLabel))
    {
        static std::array<const char*, 2> colorModes = { "Multiply", "Set" };

        const auto createColorControls = [&](const std::string_view in_name, CsdVertexModifier* in_pInnerModifier)
        {
            ImGui::PushID(in_pInnerModifier);

            ImGui::SetNextItemWidth(80.0f);
            ImGui::Combo("##Mode", reinterpret_cast<int*>(&in_pInnerModifier->ColorMode), colorModes.data(), colorModes.size());

            ImGui::SameLine();

            DragRGBAF32(in_name.data(), &in_pInnerModifier->Color, in_speed);

            ImGui::PopID();
        };

        createColorControls("Top Left", &in_pModifier->TL);
        createColorControls("Bottom Left", &in_pModifier->BL);
        createColorControls("Top Right", &in_pModifier->TR);
        createColorControls("Bottom Right", &in_pModifier->BR);

        ImGui::TreePop();
    }
}

static void DrawModifiers(CsdVertexModifierGroup* in_pModifier)
{
    DrawFlagsNode("Flags", &in_pModifier->Flags, g_CsdFlagsNames, { 0, 150.0f });
    DrawPositionModifierNode("Position", in_pModifier);
    DrawUVModifierNode("UV", in_pModifier);
    DrawColorModifierNode("Color", in_pModifier);
}

static bool DrawVertexModifierGroupNode(const std::string_view in_name, CsdVertexModifierGroup* in_pModifier, const bool in_isSlice = false)
{
    bool isDeleting{};

    if (ImGui::TreeNode(in_name.data()))
    {
        DrawModifiers(in_pModifier);

        if (!in_isSlice)
        {
            if (ImGui::TreeNode("Slices"))
            {
                if (ImGui::Button("Add"))
                    in_pModifier->Slices.emplace_back(CsdVertexModifierGroup());

                if (!in_pModifier->Slices.empty())
                {
                    ImGui::Separator();

                    std::optional<ptrdiff_t> deleteIndex{};

                    for (size_t i = 0; i < in_pModifier->Slices.size(); i++)
                    {
                        ImGui::PushID(i);

                        if (DrawVertexModifierGroupNode(std::format("{}", i), &in_pModifier->Slices[i], true))
                            deleteIndex = i;

                        ImGui::PopID();
                    }

                    if (deleteIndex)
                        in_pModifier->Slices.erase(in_pModifier->Slices.begin() + deleteIndex.value());
                }

                ImGui::TreePop();
            }
        }

        ImGui::Separator();

        if (in_isSlice)
        {
            if (ImGui::Button("Delete"))
                isDeleting = true;
        }

        ImGui::TreePop();
    }

    return isDeleting;
}

void CsdModifierManager::DrawDebug()
{
    if (!App::s_pApp)
        return;

    static bool isVisible{};
    static bool wasVisible{};

    if (ImGui::IsKeyPressed(ImGuiKey_F4))
        isVisible = !isVisible;

    if (isVisible)
    {
        App::s_pApp->m_pDoc->SetPause(true);
        wasVisible = true;
    }
    else
    {
        if (wasVisible)
        {
            App::s_pApp->m_pDoc->SetPause(false);
            wasVisible = false;
        }

        return;
    }

    const auto pFont = g_pFntRodin;
    const auto defaultFontScale = pFont->Scale;
    pFont->Scale = ImGui::GetDefaultFont()->FontSize / pFont->FontSize;
    ImGui::PushFont(pFont);

    std::lock_guard lock(g_Mutex);

    std::vector<const void*> deletions{};

    static bool hasSetWindowSize{};

    if (!hasSetWindowSize)
    {
        ImGui::SetNextWindowSize({ 733.0f, 905.0f });
        hasSetWindowSize = true;
    }

    if (ImGui::Begin("CSD Modifier Manager", &isVisible))
    {
        if (ImGui::CollapsingHeader("Configuration", ImGuiTreeNodeFlags_DefaultOpen))
        {
            static std::array<const char*, 2> cutsceneAspectRatios = { "Original", "Unlocked" };
            ImGui::Combo("Cutscene Aspect Ratio", reinterpret_cast<int*>(&Config::CutsceneAspectRatio.Value), cutsceneAspectRatios.data(), cutsceneAspectRatios.size());

            static std::array<const char*, 2> uiAlignmentModes = { "Edge", "Center" };
            ImGui::Combo("UI Alignment Mode", reinterpret_cast<int*>(&Config::UIAlignmentMode.Value), uiAlignmentModes.data(), uiAlignmentModes.size());

            ImGui::Checkbox("Disable Lives", &Config::DisableLives.Value);
        }

        static int stepCount{};
        static float stepDelay{};
        static float stepTime{};

        if (ImGui::CollapsingHeader("Playback", ImGuiTreeNodeFlags_DefaultOpen))
        {
            static int stepCountQueue{};
            stepCountQueue = std::clamp(stepCountQueue, 1, INT_MAX);

            ImGui::DragInt("Step Count", &stepCountQueue, 1.0f, 1, INT_MAX);
            ImGui::DragFloat("Step Delay", &stepDelay, 0.01f, 0.0f, FLT_MAX);

            const char* stepButtonLabel = "Step";

            if (stepCount)
                stepButtonLabel = "Stop";
            else if (stepCountQueue > 1)
                stepButtonLabel = "Play";

            if (ImGui::Button(stepButtonLabel, { ImGui::GetContentRegionAvail().x, 0.0f }))
            {
                stepCount = stepCount ? 0 : stepCountQueue;
                stepTime = 0;
            }
        }

        if (stepCount)
        {
            if (stepTime >= stepDelay)
            {
                App::s_pApp->m_pDoc->SetPause(false);
                stepCount--;
                stepTime = 0;
            }
            else
            {
                stepTime += ImGui::GetIO().DeltaTime;
            }
        }

        static bool blackBarsEnabled{};
        static bool blackBarsEdgeFade{};
        static float blackBarsMargin{};

        if (ImGui::CollapsingHeader("Black Bars", ImGuiTreeNodeFlags_DefaultOpen))
        {
            ImGui::Checkbox("Enabled", &blackBarsEnabled);
            ImGui::Checkbox("Edge Fade", &blackBarsEdgeFade);
            ImGui::DragFloat("Margin", &blackBarsMargin);
        }

        if (blackBarsEnabled)
        {
            BlackBar::Show(blackBarsEdgeFade);
            BlackBar::SetBorderMargin(Scale(blackBarsMargin, true));
        }

        if (ImGui::CollapsingHeader("Modifiers", ImGuiTreeNodeFlags_DefaultOpen))
        {
            static size_t totalModifierSize{};
            static size_t activeModifierSize{};
            static size_t activeModifierCount{};
            size_t totalTemplateSize{};

            std::vector<const char*> templateNames{};
            std::vector<CsdModifier*> templatePtrs{};

            if (!g_Templates.empty())
            {
                templateNames.reserve(g_Templates.size() + 1);
                templatePtrs.reserve(g_Templates.size() + 1);

                templateNames.push_back("None");
                templatePtrs.push_back(nullptr);

                for (auto& [rHash, rTemplate] : g_Templates)
                {
                    templateNames.push_back(rTemplate.Path.c_str());
                    templatePtrs.push_back(&rTemplate);

                    totalTemplateSize += rTemplate.GetSize();
                }
            }

            if (ImGui::TreeNodeEx("Diagnostics", ImGuiTreeNodeFlags_DefaultOpen))
            {
                if (ImGui::BeginTable("##Diagnostics", 2))
                {
                    size_t projectsLength{};

                    for (const auto& [rProject, rSize] : g_Projects)
                        projectsLength += rSize + sizeof(Chao::CSD::Project);

                    IMGUI_GENERIC_ROW("Total Modifiers", "%zu (%.2f KiB)", g_Modifiers.size(), static_cast<double>(totalModifierSize / 1024.0));
                    IMGUI_GENERIC_ROW("Active Modifiers", "%zu (%.2f KiB)", activeModifierCount, static_cast<double>(activeModifierSize / 1024.0));
                    IMGUI_GENERIC_ROW("Templates", "%zu (%.2f KiB)", g_Templates.size(), static_cast<double>(totalTemplateSize / 1024.0));
                    IMGUI_GENERIC_ROW("Projects", "%zu (%.2f KiB)", g_Projects.size(), static_cast<double>(projectsLength / 1024.0));
                    IMGUI_GENERIC_ROW("Nodes", "%zu", g_Paths.size());

                    ImGui::EndTable();
                }

                ImGui::TreePop();
            }

            activeModifierCount = 0;

            enum
            {
                Filter_All,
                Filter_Active,
                Filter_Inactive,
            };

            static int filter = Filter_Active;

            ImGui::Separator();

            static char searchBuffer[256]{};
            const auto hasSearchQuery = searchBuffer[0] != '\0';
            ImGui::InputText("Search", reinterpret_cast<char*>(&searchBuffer), sizeof(searchBuffer));

            static std::array<const char*, 3> filters = { "All", "Active", "Inactive" };
            ImGui::Combo("Filter", &filter, filters.data(), filters.size());

            const auto expandAll = ImGui::Button("Expand All", { ImGui::GetContentRegionAvail().x * 0.5f, 0.0f });
            ImGui::SameLine();
            const auto collapseAll = ImGui::Button("Collapse All", { ImGui::GetContentRegionAvail().x, 0.0f });
            ImGui::Separator();

            const auto footerHeight = ImGui::GetFrameHeight() + ImGui::GetStyle().ItemSpacing.y + 4.0f;

            if (ImGui::BeginChild("##Modifiers", { 0, -footerHeight }))
            {
                totalModifierSize = 0;
                activeModifierSize = 0;

                for (auto& [rModifierHash, rModifier] : g_Modifiers)
                {
                    uintptr_t addr{};

                    totalModifierSize += rModifier.GetSize();

                    // Find first reference to this modifier.
                    for (const auto& [rPath, rPathHash] : g_Paths)
                    {
                        if (rModifierHash == rPathHash)
                        {
                            addr = uintptr_t(rPath);
                            activeModifierSize += rModifier.GetSize();
                            activeModifierCount++;
                            break;
                        }
                    }

                    if (filter != Filter_All && filter != (addr ? Filter_Active : Filter_Inactive))
                        continue;

                    if (hasSearchQuery && rModifier.Path.find(reinterpret_cast<const char*>(&searchBuffer)) == std::string::npos)
                        continue;

                    ImGui::PushID(&rModifier);

                    if (expandAll)
                        ImGui::SetNextItemOpen(true);
                    else if (collapseAll)
                        ImGui::SetNextItemOpen(false);

                    if (!addr)
                    {
                        ImGui::PushStyleColor(ImGuiCol_Header, ImVec4(0.25f, 0.25f, 0.25f, 1.0f));
                        ImGui::PushStyleColor(ImGuiCol_HeaderHovered, ImVec4(0.5f, 0.5f, 0.5f, 1.0f));
                        ImGui::PushStyleColor(ImGuiCol_HeaderActive, ImVec4(0.62f, 0.62f, 0.62f, 1.0f));
                    }

                    const auto isHeaderOpen = ImGui::CollapsingHeader(rModifier.Path.c_str());

                    if (!addr)
                        ImGui::PopStyleColor(3);

                    if (isHeaderOpen)
                    {
                        if (!g_Templates.empty())
                        {
                            int currentIndex{ 1 }, originalIndex{}, selectedIndex{};

                            for (auto& [rHash, rTemplate] : g_Templates)
                            {
                                if (rTemplate.Path == rModifier.TemplatePath)
                                {
                                    originalIndex = currentIndex;
                                    selectedIndex = currentIndex;
                                }

                                currentIndex++;
                            }

                            ImGui::Combo("Template", &selectedIndex, templateNames.data(), templateNames.size());

                            if (originalIndex != selectedIndex && selectedIndex >= 0 && selectedIndex < templatePtrs.size())
                            {
                                if (const auto pTemplate = templatePtrs[selectedIndex])
                                {
                                    const auto modifierPath = rModifier.Path;

                                    rModifier = *pTemplate;
                                    rModifier.Path = modifierPath;
                                    rModifier.TemplatePath = pTemplate->Path;
                                }
                                else
                                {
                                    rModifier.TemplatePath.clear();
                                }
                            }
                        }

                        DrawFlagsNode("Flags", &rModifier.Flags, g_CsdFlagsNames, { 0, 150.0f });

                        if (ImGui::TreeNode("Vertices"))
                        {
                            const auto drawAlignmentModifierNode = [&](std::string_view in_name, CsdAlignmentModifier* in_pModifier)
                            {
                                if (ImGui::TreeNode(in_name.data()))
                                {
                                    DrawFlagsNode("Flags", &in_pModifier->Flags, g_CsdFlagsNames, { 0, 150.0f });
                                    DrawVertexModifierGroupNode("Base", &in_pModifier->Base);
                                    DrawVertexModifierGroupNode("Repeat", &in_pModifier->Repeat);
                                    ImGui::TreePop();
                                }
                            };

                            const auto drawAlignmentModifierGroupNode = [&](std::string_view in_name, CsdAlignmentModifierGroup* in_pModifier)
                            {
                                if (ImGui::TreeNode(in_name.data()))
                                {
                                    DrawFlagsNode("Flags", &in_pModifier->Flags, g_CsdFlagsNames, { 0, 150.0f });

                                    drawAlignmentModifierNode("Edge", &in_pModifier->Edge);
                                    drawAlignmentModifierNode("Center", &in_pModifier->Center);

                                    if (ImGui::TreeNode("Corners"))
                                    {
                                        if (ImGui::BeginTable("##Corners", 4, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg))
                                        {
                                            for (int i = 0; i < g_csdCorners.size(); i++)
                                            {
                                                ImGui::TableNextColumn();
                                                ImGui::AlignTextToFramePadding();
                                                ImGui::Text("%f", g_csdCorners[i]);
                                            }

                                            ImGui::EndTable();
                                        }

                                        ImGui::DragFloat("Corner Max", &in_pModifier->CornerMax, 0.01f);
                                        ImGui::SliderInt("Corner Index", &in_pModifier->CornerIndex, 0, static_cast<int>(g_csdCorners.size()) - 1);

                                        ImGui::TreePop();
                                    }

                                    ImGui::TreePop();
                                }
                            };

                            drawAlignmentModifierGroupNode("Ultrawide", &rModifier.Ultrawide);
                            drawAlignmentModifierGroupNode("Narrow", &rModifier.Narrow);

                            ImGui::TreePop();
                        }

                        if (ImGui::TreeNode("References"))
                        {
                            if (ImGui::BeginTable("##References", 2))
                            {
                                ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed);

                                for (const auto& [rPath, rPathHash] : g_Paths)
                                {
                                    if (rModifierHash != rPathHash)
                                        continue;

                                    ImGui::PushID(rPath);

                                    ImGui::TableNextColumn();
                                    ImGui::AlignTextToFramePadding();

                                    const auto text = std::format("0x{:X}", uintptr_t(rPath));

                                    ImGui::Text("- %s", text.c_str());
                                    ImGui::TableNextColumn();

                                    if (ImGui::Button("Copy"))
                                        ImGui::SetClipboardText(text.c_str());

                                    ImGui::PopID();
                                }

                                ImGui::EndTable();
                            }

                            ImGui::TreePop();
                        }

                        ImGui::Separator();

                        if (ImGui::Button("Copy Definition"))
                            ImGui::SetClipboardText(rModifier.ToString().c_str());

                        ImGui::SameLine();

                        if (ImGui::Button("Delete"))
                        {
                            ImGui::OpenPopup("Delete Modifier?");
                            ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
                        }

                        if (ImGui::BeginPopupModal("Delete Modifier?", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
                        {
                            ImGui::Text("Are you sure you want to delete this modifier?\nThis action is irreversible until next reload.");
                            ImGui::Separator();

                            if (ImGui::Button("Yes"))
                            {
                                // Delete modifier from all references.
                                for (const auto& [rPath, rPathHash] : g_Paths)
                                {
                                    if (rModifierHash != rPathHash)
                                        continue;

                                    deletions.push_back(rPath);
                                }

                                ImGui::CloseCurrentPopup();
                            }

                            ImGui::SameLine();

                            if (ImGui::Button("No"))
                                ImGui::CloseCurrentPopup();

                            ImGui::EndPopup();
                        }
                    }

                    ImGui::PopID();
                }
            }

            ImGui::EndChild();
            ImGui::Separator();

            if (ImGui::Button("Export", { ImGui::GetContentRegionAvail().x, 0.0f }))
            {
                NFD_Init();

                static const nfdu8filteritem_t saveDialogFilter[1] =
                {
                    { "JSON", "json" }
                };

                static const nfdsavedialogu8args_t saveDialogArgs
                {
                    .filterList = saveDialogFilter,
                    .filterCount = 1,
                    .defaultName = "csd_modifiers.json"
                };

                nfdu8char_t* saveDialogPath{};

                if (NFD_SaveDialogU8_With(&saveDialogPath, &saveDialogArgs) == NFD_OKAY)
                {
                    Write(saveDialogPath);
                    NFD_FreePathU8(saveDialogPath);
                }

                NFD_Quit();
            }
        }
    }

    ImGui::End();
    ImGui::PopFont();

    pFont->Scale = defaultFontScale;

    for (const auto& rDeleted : deletions)
        g_Paths.erase(rDeleted);

    deletions.clear();
}
