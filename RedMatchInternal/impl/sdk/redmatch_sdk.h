#pragma once

#include "impl/il2cpp/il2cpp_api.h"
#include "impl/unity/unity_engine.h"

namespace SDK::Redmatch
{
    namespace Offsets
    {
        constexpr std::uintptr_t PlayerController_CollisionMask = 0x18;
        constexpr std::uintptr_t PlayerController_CameraHolder = 0x38;
        constexpr std::uintptr_t PlayerController_Camera = 0x48;
        constexpr std::uintptr_t PlayerController_Items = 0x68;
        constexpr std::uintptr_t PlayerController_Renderer = 0x98;
        constexpr std::uintptr_t PlayerController_SelfieRenderer = 0xA0;
        constexpr std::uintptr_t PlayerController_BulletSpread = 0x160;
        constexpr std::uintptr_t PlayerController_NetPlayer = 0x1C8;

        constexpr std::uintptr_t NetPlayer_IsSameTeamRva = 0xB65D20;

        constexpr std::uintptr_t Item_Info = 0x18;
        constexpr std::uintptr_t Item_BulletSpread = 0x30;
        constexpr std::uintptr_t Item_NextTimeToUse = 0x44;

        constexpr std::uintptr_t ItemInfo_PullOutTime = 0x24;
        constexpr std::uintptr_t ItemInfo_UseDelay = 0x28;
        constexpr std::uintptr_t ItemInfo_PrimaryShotInfo = 0x30;
        constexpr std::uintptr_t ItemInfo_SecondaryShotInfo = 0x38;
        constexpr std::uintptr_t ItemInfo_ReloadTime = 0x40;

        constexpr std::uintptr_t ShotInfo_BulletSpread = 0x1C;
        constexpr std::uintptr_t ShotInfo_AdsBulletSpread = 0x20;
        constexpr std::uintptr_t ShotInfo_CameraShake = 0x30;
        constexpr std::uintptr_t ShotInfo_AdsCameraShake = 0x34;
        constexpr std::uintptr_t ShotInfo_AutoFire = 0x48;

        constexpr std::uintptr_t HealthSyncer_MaxHealth = 0x20;
        constexpr std::uintptr_t HealthSyncer_Health = 0x24;
    }

    namespace Detail
    {
        inline Il2Cpp::Il2CppClass* c_player_controller = nullptr;
        inline Il2Cpp::Il2CppClass* c_health_syncer = nullptr;
        inline bool g_initialized = false;
    }

    inline bool Initialize()
    {
        if (Detail::g_initialized)
            return true;

        Detail::c_player_controller = Il2Cpp::GetClass("Assembly-CSharp.dll", "", "PlayerController");
        Detail::c_health_syncer = Il2Cpp::GetClass("Assembly-CSharp.dll", "", "HealthSyncer");

        Detail::g_initialized = (Detail::c_player_controller != nullptr);
        return Detail::g_initialized;
    }

    inline void* GetLocalPlayer()
    {
        if (!Detail::c_player_controller)
            return nullptr;

        void* local = Il2Cpp::GetStaticField<void*>(Detail::c_player_controller, "LocalInstance");
        return UnityEngine::Core::IsAlive(local) ? local : nullptr;
    }

    inline void* GetAllPlayersArray()
    {
        if (!Detail::c_player_controller)
            return nullptr;

        return UnityEngine::Core::FindObjectsOfType(Detail::c_player_controller);
    }

    inline void* GetPlayerRenderer(void* player)
    {
        if (!UnityEngine::Core::IsAlive(player))
            return nullptr;

        void* r = *reinterpret_cast<void**>(reinterpret_cast<std::uintptr_t>(player) + Offsets::PlayerController_Renderer);
        return UnityEngine::Core::IsAlive(r) ? r : nullptr;
    }

    inline bool GetPlayerHealth(void* player, int& health_out, int& max_health_out)
    {
        if (!UnityEngine::Core::IsAlive(player) || !Detail::c_health_syncer)
            return false;

        void* syncer = UnityEngine::Core::GetComponent(player, Detail::c_health_syncer);
        if (!UnityEngine::Core::IsAlive(syncer))
            return false;

        const auto base = reinterpret_cast<std::uintptr_t>(syncer);
        max_health_out = *reinterpret_cast<int*>(base + Offsets::HealthSyncer_MaxHealth);
        health_out = *reinterpret_cast<int*>(base + Offsets::HealthSyncer_Health);
        return max_health_out > 0;
    }

    inline UnityEngine::Vector3 GetPlayerPosition(void* player)
    {
        if (!UnityEngine::Core::IsAlive(player))
            return {};
        void* transform = UnityEngine::Core::GetTransform(player);
        if (!UnityEngine::Core::IsAlive(transform))
            return {};
        return UnityEngine::Core::GetPosition(transform);
    }

    inline void* GetLocalCamera(void* local_player)
    {
        if (UnityEngine::Core::IsAlive(local_player))
        {
            void* cam = *reinterpret_cast<void**>(reinterpret_cast<std::uintptr_t>(local_player) + Offsets::PlayerController_Camera);
            if (UnityEngine::Core::IsAlive(cam))
                return cam;
        }
        void* main_cam = UnityEngine::Core::MainCamera();
        return UnityEngine::Core::IsAlive(main_cam) ? main_cam : nullptr;
    }

    inline bool GetPlayerHeadPosition(void* player, UnityEngine::Vector3& head_out)
    {
        if (!UnityEngine::Core::IsAlive(player))
            return false;

        void* cam_holder = *reinterpret_cast<void**>(reinterpret_cast<std::uintptr_t>(player) + Offsets::PlayerController_CameraHolder);
        if (UnityEngine::Core::IsAlive(cam_holder))
        {
            void* tr = UnityEngine::Core::GetGameObjectTransform(cam_holder);
            if (UnityEngine::Core::IsAlive(tr))
            {
                head_out = UnityEngine::Core::GetPosition(tr);
                return true;
            }
        }

        head_out = GetPlayerPosition(player);
        head_out.y += 0.70f;
        return false;
    }

    inline void* GetPlayerItemsArray(void* player)
    {
        if (!UnityEngine::Core::IsAlive(player))
            return nullptr;
        return *reinterpret_cast<void**>(reinterpret_cast<std::uintptr_t>(player) + Offsets::PlayerController_Items);
    }

    inline bool IsTeammate(void* local_player, void* other_player)
    {
        if (!UnityEngine::Core::IsAlive(local_player) || !UnityEngine::Core::IsAlive(other_player))
            return false;
        if (local_player == other_player)
            return true;

        void* local_net = *reinterpret_cast<void**>(reinterpret_cast<std::uintptr_t>(local_player) + Offsets::PlayerController_NetPlayer);
        void* other_net = *reinterpret_cast<void**>(reinterpret_cast<std::uintptr_t>(other_player) + Offsets::PlayerController_NetPlayer);
        if (!local_net || !other_net)
            return false;

        if (!Il2Cpp::Detail::g_game_assembly)
            return false;

        using FnIsSameTeam = bool (*)(void*, void*, const Il2Cpp::MethodInfo*);
        const auto fn = reinterpret_cast<FnIsSameTeam>(
            reinterpret_cast<std::uintptr_t>(Il2Cpp::Detail::g_game_assembly) + Offsets::NetPlayer_IsSameTeamRva
        );
        return fn(local_net, other_net, nullptr);
    }

    inline bool IsPlayerVisible(void* local_player, void* target_player)
    {
        if (!UnityEngine::Core::IsAlive(local_player) || !UnityEngine::Core::IsAlive(target_player))
            return false;

        UnityEngine::Vector3 local_eye{};
        UnityEngine::Vector3 target_head{};
        GetPlayerHeadPosition(local_player, local_eye);
        GetPlayerHeadPosition(target_player, target_head);

        int mask = *reinterpret_cast<int*>(reinterpret_cast<std::uintptr_t>(local_player) + Offsets::PlayerController_CollisionMask);
        if (mask == 0)
            mask = -1;

        return !UnityEngine::Core::Linecast(local_eye, target_head, mask);
    }
}
