#pragma once

#include "impl/sdk/redmatch_sdk.h"
#include "workspace/config/config.h"

#include <unordered_map>

namespace Workspace::Features::Chams
{
    namespace Detail
    {
        inline void* g_mat_enemy_vis = nullptr;
        inline void* g_mat_enemy_occ = nullptr;
        inline void* g_mat_team = nullptr;
        inline std::unordered_map<void*, void*> g_original_materials;

        inline UnityEngine::Color GetPresetColor(int index)
        {
            switch (index)
            {
            case 0: return { 1.0f, 0.20f, 0.20f, 1.0f };
            case 1: return { 0.20f, 0.90f, 1.0f, 1.0f };
            case 2: return { 0.25f, 1.0f, 0.35f, 1.0f };
            case 3: return { 0.95f, 0.45f, 1.0f, 1.0f };
            default: return { 1.0f, 0.85f, 0.20f, 1.0f };
            }
        }

        inline bool EnsureMaterial(void*& mat)
        {
            if (mat && UnityEngine::Core::IsAlive(mat))
                return true;

            mat = nullptr;
            void* shader = UnityEngine::Core::FindShader("Hidden/Internal-Colored");
            if (!shader || !UnityEngine::Core::IsAlive(shader))
                return false;

            mat = UnityEngine::Core::CreateMaterial(shader);
            if (!UnityEngine::Core::IsAlive(mat))
            {
                mat = nullptr;
                return false;
            }

            UnityEngine::Core::SetHideFlags(mat, 61);
            return true;
        }

        inline void ConfigureMaterial(void* mat, UnityEngine::Color col, bool through_walls)
        {
            if (!UnityEngine::Core::IsAlive(mat))
                return;

            UnityEngine::Core::MaterialSetInt(mat, "_ZTest", through_walls ? 8 : 4);
            UnityEngine::Core::MaterialSetInt(mat, "_ZWrite", 0);
            UnityEngine::Core::MaterialSetInt(mat, "_Cull", 0);
            UnityEngine::Core::MaterialSetColor(mat, "_Color", col);
        }
    }

    inline void UpdateMaterials()
    {
        const auto& cfg = Config::Get().esp;

        if (Detail::EnsureMaterial(Detail::g_mat_enemy_vis))
            Detail::ConfigureMaterial(Detail::g_mat_enemy_vis, Detail::GetPresetColor(cfg.chams_vis_color_index), false);

        if (Detail::EnsureMaterial(Detail::g_mat_enemy_occ))
            Detail::ConfigureMaterial(Detail::g_mat_enemy_occ, Detail::GetPresetColor(cfg.chams_occ_color_index), cfg.chams_through_walls);

        if (Detail::EnsureMaterial(Detail::g_mat_team))
            Detail::ConfigureMaterial(Detail::g_mat_team, { 0.20f, 0.60f, 1.0f, 1.0f }, false);
    }

    inline void RestorePlayer(void* player)
    {
        if (!UnityEngine::Core::IsAlive(player) || Detail::g_original_materials.empty())
            return;

        void* renderer = SDK::Redmatch::GetPlayerRenderer(player);
        if (!UnityEngine::Core::IsAlive(renderer))
            return;

        auto it = Detail::g_original_materials.find(renderer);
        if (it != Detail::g_original_materials.end())
        {
            if (UnityEngine::Core::IsAlive(it->second))
                UnityEngine::Core::RendererSetMaterial(renderer, it->second);
            Detail::g_original_materials.erase(it);
        }
    }

    inline void ApplyToPlayer(void* player, bool is_teammate, bool is_visible)
    {
        if (!UnityEngine::Core::IsAlive(player))
            return;

        const auto& cfg = Config::Get().esp;
        void* target_mat = nullptr;

        if (is_teammate && cfg.team_filter)
        {
            if (!cfg.chams_show_teammates)
            {
                RestorePlayer(player);
                return;
            }
            target_mat = Detail::g_mat_team;
        }
        else if (cfg.chams_vis_check)
        {
            if (is_visible)
                target_mat = Detail::g_mat_enemy_vis;
            else if (cfg.chams_through_walls)
                target_mat = Detail::g_mat_enemy_occ;
            else
            {
                RestorePlayer(player);
                return;
            }
        }
        else
        {
            target_mat = Detail::g_mat_enemy_occ;
        }

        if (!UnityEngine::Core::IsAlive(target_mat))
            return;

        void* renderer = SDK::Redmatch::GetPlayerRenderer(player);
        if (!UnityEngine::Core::IsAlive(renderer))
            return;

        void* current_mat = UnityEngine::Core::RendererGetMaterial(renderer);
        if (current_mat == target_mat)
            return;

        const bool is_custom =
            current_mat == Detail::g_mat_enemy_vis ||
            current_mat == Detail::g_mat_enemy_occ ||
            current_mat == Detail::g_mat_team;

        if (!is_custom && Detail::g_original_materials.find(renderer) == Detail::g_original_materials.end() && UnityEngine::Core::IsAlive(current_mat))
            Detail::g_original_materials[renderer] = current_mat;

        UnityEngine::Core::RendererSetMaterial(renderer, target_mat);
    }

    inline void RestoreAll()
    {
        if (Detail::g_original_materials.empty())
            return;

        void* players_arr = SDK::Redmatch::GetAllPlayersArray();
        if (players_arr)
        {
            const std::size_t count = Il2Cpp::ArrayLength(players_arr);
            for (std::size_t i = 0; i < count; ++i)
                RestorePlayer(Il2Cpp::ArrayItem<void*>(players_arr, i));
        }
        Detail::g_original_materials.clear();
    }

    inline void Cleanup()
    {
        RestoreAll();
        Detail::g_mat_enemy_vis = nullptr;
        Detail::g_mat_enemy_occ = nullptr;
        Detail::g_mat_team = nullptr;
    }
}
