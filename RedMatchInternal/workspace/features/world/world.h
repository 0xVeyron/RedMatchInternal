#pragma once

#include "impl/sdk/redmatch_sdk.h"
#include "workspace/config/config.h"

namespace Workspace::Features::World
{
    namespace Detail
    {
        inline bool g_was_timescale_active = false;
        inline bool g_was_fullbright_active = false;
        inline bool g_was_nofog_active = false;
    }

    inline void Run()
    {
        if (!UnityEngine::Core::Initialize() || !SDK::Redmatch::Initialize())
            return;

        const auto& cfg = Config::Get().world;

        if (cfg.fov_changer)
        {
            void* local_player = SDK::Redmatch::GetLocalPlayer();
            void* camera = SDK::Redmatch::GetLocalCamera(local_player);
            if (camera)
                UnityEngine::Core::CameraSetFieldOfView(camera, cfg.fov_value);
        }

        if (cfg.no_fog)
        {
            UnityEngine::Core::RenderSettingsSetFog(false);
            Detail::g_was_nofog_active = true;
        }
        else if (Detail::g_was_nofog_active)
        {
            UnityEngine::Core::RenderSettingsSetFog(true);
            Detail::g_was_nofog_active = false;
        }

        if (cfg.fullbright)
        {
            UnityEngine::Core::RenderSettingsSetAmbientIntensity(cfg.ambient_intensity);
            Detail::g_was_fullbright_active = true;
        }
        else if (Detail::g_was_fullbright_active)
        {
            UnityEngine::Core::RenderSettingsSetAmbientIntensity(1.0f);
            Detail::g_was_fullbright_active = false;
        }

        if (cfg.time_scale_enabled)
        {
            UnityEngine::Core::SetTimeScale(cfg.time_scale);
            Detail::g_was_timescale_active = true;
        }
        else if (Detail::g_was_timescale_active)
        {
            UnityEngine::Core::SetTimeScale(1.0f);
            Detail::g_was_timescale_active = false;
        }
    }

    inline void Cleanup()
    {
        if (!UnityEngine::Core::Initialize())
            return;

        if (Detail::g_was_timescale_active)
        {
            UnityEngine::Core::SetTimeScale(1.0f);
            Detail::g_was_timescale_active = false;
        }
        if (Detail::g_was_fullbright_active)
        {
            UnityEngine::Core::RenderSettingsSetAmbientIntensity(1.0f);
            Detail::g_was_fullbright_active = false;
        }
        if (Detail::g_was_nofog_active)
        {
            UnityEngine::Core::RenderSettingsSetFog(true);
            Detail::g_was_nofog_active = false;
        }
    }
}
