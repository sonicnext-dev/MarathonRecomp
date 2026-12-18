#pragma once

#include <api/Marathon.h>

enum class IntegrityCheckType
{
    UserRequest,
    GameDataError,
    DLCDataError
};

class AppMarathonRecomp : public Sonicteam::AppMarathon
{
public:
    static inline double ms_DeltaTime{};
    static inline double ms_Time{};

    static inline bool ms_BootDirectlyToTitle{};
    static inline bool ms_IsLoading{};
    static inline bool ms_IsSaving{};
    static inline bool ms_RenderUI{ true };

    static AppMarathonRecomp* GetInstance();

    static void CheckIntegrity(IntegrityCheckType in_type);
    static void Restart(std::vector<std::string> in_args = {});
    static void Exit();

    void Update();
};
