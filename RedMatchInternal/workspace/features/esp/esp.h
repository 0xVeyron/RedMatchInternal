#pragma once

#include "impl/sdk/redmatch_sdk.h"
#include "impl/unity/unity_gui.h"
#include "workspace/config/config.h"
#include "workspace/features/esp/chams.h"

#include <cmath>
#include <cstdio>

namespace Workspace::Features::Esp
{
    namespace Detail
    {
        inline float Distance3D(UnityEngine::Vector3 a, UnityEngine::Vector3 b)
        {
            const float dx = a.x - b.x;
            const float dy = a.y - b.y;
            const float dz = a.z - b.z;
            return std::sqrt(dx * dx + dy * dy + dz * dz);
        }

        inline UnityEngine::Color HealthColor(float ratio)
        {
            if (ratio < 0.0f) ratio = 0.0f;
            if (ratio > 1.0f) ratio = 1.0f;
            return { 1.0f - ratio, ratio, 0.15f, 1.0f };
        }
    }

    inline void Render()
    {
        const auto& cfg = Config::Get().esp;
        if (!cfg.enabled)
        {
            Chams::RestoreAll();
            return;
        }

        if (!UnityEngine::Core::Initialize() || !UnityEngine::GUI::Initialize() || !SDK::Redmatch::Initialize())
            return;

        void* local_player = SDK::Redmatch::GetLocalPlayer();
        void* camera = SDK::Redmatch::GetLocalCamera(local_player);
        void* players_arr = SDK::Redmatch::GetAllPlayersArray();
        if (!camera || !players_arr)
            return;

        if (cfg.chams)
            Chams::UpdateMaterials();
        else
            Chams::RestoreAll();

        UnityEngine::Vector3 local_pos{};
        if (local_player)
            SDK::Redmatch::GetPlayerHeadPosition(local_player, local_pos);

        const float ppp = UnityEngine::Core::PixelsPerPoint();
        const float screen_w = static_cast<float>(UnityEngine::Core::ScreenWidth()) / ppp;
        const float screen_h = static_cast<float>(UnityEngine::Core::ScreenHeight()) / ppp;
        const std::size_t count = Il2Cpp::ArrayLength(players_arr);

        for (std::size_t i = 0; i < count; ++i)
        {
            void* player = Il2Cpp::ArrayItem<void*>(players_arr, i);
            if (!player || player == local_player)
                continue;

            int hp = 100;
            int max_hp = 100;
            const bool has_hp = SDK::Redmatch::GetPlayerHealth(player, hp, max_hp);
            if (has_hp && hp <= 0)
                continue;

            UnityEngine::Vector3 head_world{};
            SDK::Redmatch::GetPlayerHeadPosition(player, head_world);
            const float dist = local_player ? Detail::Distance3D(local_pos, head_world) : 0.0f;
            if (local_player && dist > cfg.max_distance)
                continue;

            const bool is_teammate = (cfg.team_filter && local_player)
                ? SDK::Redmatch::IsTeammate(local_player, player)
                : false;

            const bool is_visible = (cfg.chams && cfg.chams_vis_check && local_player)
                ? SDK::Redmatch::IsPlayerVisible(local_player, player)
                : true;

            if (cfg.chams)
                Chams::ApplyToPlayer(player, is_teammate, is_visible);

            if (is_teammate && cfg.team_filter)
                continue;

            const UnityEngine::Vector3 top_world{ head_world.x, head_world.y + 0.22f, head_world.z };
            const UnityEngine::Vector3 feet_world{ head_world.x, head_world.y - 1.60f, head_world.z };

            UnityEngine::Vector2 head_screen{};
            UnityEngine::Vector2 top_screen{};
            UnityEngine::Vector2 feet_screen{};
            if (!UnityEngine::Core::WorldToScreen(camera, feet_world, feet_screen))
                continue;
            if (!UnityEngine::Core::WorldToScreen(camera, top_world, top_screen))
                continue;
            if (!UnityEngine::Core::WorldToScreen(camera, head_world, head_screen))
                head_screen = top_screen;

            const float box_h = feet_screen.y - top_screen.y;
            if (box_h <= 4.0f)
                continue;

            const float box_w = box_h * 0.52f;
            const UnityEngine::Rect box{
                top_screen.x - box_w * 0.5f,
                top_screen.y,
                box_w,
                box_h
            };

            if (cfg.filled_box)
                UnityEngine::GUI::DrawRectFilled(box, cfg.fill_color);

            if (cfg.boxes)
            {
                if (cfg.box_style == Config::BoxStyle::Full)
                    UnityEngine::GUI::DrawRectOutline(box, 1.5f, cfg.box_color);
                else
                    UnityEngine::GUI::DrawCornerBox(box, 1.5f, cfg.box_color);
            }

            if (cfg.health_bar && has_hp)
            {
                const float ratio = static_cast<float>(hp) / static_cast<float>(max_hp);
                const float clamped = ratio < 0.0f ? 0.0f : (ratio > 1.0f ? 1.0f : ratio);
                const float bar_h = box.height * clamped;
                const UnityEngine::Rect bg{ box.x - 6.0f, box.y, 3.0f, box.height };
                const UnityEngine::Rect fg{ box.x - 6.0f, box.y + (box.height - bar_h), 3.0f, bar_h };

                UnityEngine::GUI::DrawRectFilled(bg, { 0.05f, 0.05f, 0.05f, 0.75f });
                UnityEngine::GUI::DrawRectFilled(fg, Detail::HealthColor(clamped));
            }

            if (cfg.head_dot)
            {
                UnityEngine::GUI::DrawRectFilled(
                    { head_screen.x - 2.0f, head_screen.y - 2.0f, 4.0f, 4.0f },
                    { 1.0f, 1.0f, 0.25f, 1.0f }
                );
            }

            if (cfg.snaplines)
            {
                const float sx = screen_w * 0.5f;
                const float sy = screen_h;
                const int steps = 24;
                for (int s = 0; s < steps; ++s)
                {
                    const float t = static_cast<float>(s) / static_cast<float>(steps);
                    const float px = sx + (feet_screen.x - sx) * t;
                    const float py = sy + (feet_screen.y - sy) * t;
                    UnityEngine::GUI::DrawRectFilled({ px, py, 2.0f, 2.0f }, cfg.snapline_color);
                }
            }

            if (cfg.distance)
            {
                char buf[32]{};
                std::snprintf(buf, sizeof(buf), "[%.0fm]", dist);
                UnityEngine::GUI::SetColor({ 1.0f, 1.0f, 1.0f, 1.0f });
                UnityEngine::GUI::Label({ box.x, feet_screen.y + 2.0f, 90.0f, 20.0f }, buf);
            }
        }

        UnityEngine::GUI::SetColor({ 1.0f, 1.0f, 1.0f, 1.0f });
    }
}
