#pragma once

#include "impl/sdk/redmatch_sdk.h"
#include "impl/unity/unity_gui.h"
#include "workspace/config/config.h"

#include <cmath>

namespace Workspace::Features::Aim
{
    namespace Detail
    {
        inline ULONGLONG g_last_aim_tick = 0;

        inline bool IsAimKeyDown(Config::AimKeyMode mode)
        {
            switch (mode)
            {
            case Config::AimKeyMode::RightMouse: return (GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0;
            case Config::AimKeyMode::LeftMouse:  return (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
            case Config::AimKeyMode::MouseX1:    return (GetAsyncKeyState(VK_XBUTTON1) & 0x8000) != 0;
            case Config::AimKeyMode::Always:     return true;
            default: return false;
            }
        }

        inline float Distance3D(UnityEngine::Vector3 a, UnityEngine::Vector3 b)
        {
            const float dx = a.x - b.x;
            const float dy = a.y - b.y;
            const float dz = a.z - b.z;
            return std::sqrt(dx * dx + dy * dy + dz * dz);
        }

        inline void DrawFovCircle(float cx, float cy, float radius, UnityEngine::Color col)
        {
            constexpr int segments = 48;
            constexpr float two_pi = 6.2831853f;

            for (int i = 0; i < segments; ++i)
            {
                const float angle = two_pi * static_cast<float>(i) / static_cast<float>(segments);
                const float px = cx + std::cos(angle) * radius;
                const float py = cy + std::sin(angle) * radius;
                UnityEngine::GUI::DrawRectFilled({ px - 1.0f, py - 1.0f, 2.0f, 2.0f }, col);
            }
        }

        inline void MoveMouseRelative(float dx, float dy)
        {
            INPUT input{};
            input.type = INPUT_MOUSE;
            input.mi.dx = static_cast<LONG>(dx);
            input.mi.dy = static_cast<LONG>(dy);
            input.mi.dwFlags = MOUSEEVENTF_MOVE;
            SendInput(1, &input, sizeof(INPUT));
        }
    }

    inline void Run(bool menu_open)
    {
        const auto& cfg = Config::Get().aim;
        if (!cfg.enabled)
            return;

        if (!UnityEngine::Core::Initialize() || !UnityEngine::GUI::Initialize() || !SDK::Redmatch::Initialize())
            return;

        const float ppp = UnityEngine::Core::PixelsPerPoint();
        const float cx = (static_cast<float>(UnityEngine::Core::ScreenWidth()) / ppp) * 0.5f;
        const float cy = (static_cast<float>(UnityEngine::Core::ScreenHeight()) / ppp) * 0.5f;

        if (cfg.draw_fov)
            Detail::DrawFovCircle(cx, cy, cfg.fov, { 0.95f, 0.30f, 0.30f, 0.85f });

        if (menu_open || !Detail::IsAimKeyDown(cfg.key_mode))
            return;

        const ULONGLONG now = GetTickCount64();
        if (now - Detail::g_last_aim_tick < 8)
            return;
        Detail::g_last_aim_tick = now;

        void* local_player = SDK::Redmatch::GetLocalPlayer();
        void* camera = SDK::Redmatch::GetLocalCamera(local_player);
        void* players_arr = SDK::Redmatch::GetAllPlayersArray();
        if (!camera || !players_arr)
            return;

        UnityEngine::Vector3 local_pos{};
        if (local_player)
            SDK::Redmatch::GetPlayerHeadPosition(local_player, local_pos);

        float best_dist = cfg.fov;
        UnityEngine::Vector2 best_screen{};
        bool found = false;

        const std::size_t count = Il2Cpp::ArrayLength(players_arr);
        for (std::size_t i = 0; i < count; ++i)
        {
            void* player = Il2Cpp::ArrayItem<void*>(players_arr, i);
            if (!player || player == local_player)
                continue;

            int hp = 100;
            int max_hp = 100;
            if (SDK::Redmatch::GetPlayerHealth(player, hp, max_hp) && hp <= 0)
                continue;

            if (Config::Get().esp.team_filter && local_player && SDK::Redmatch::IsTeammate(local_player, player))
                continue;

            UnityEngine::Vector3 aim_world{};
            SDK::Redmatch::GetPlayerHeadPosition(player, aim_world);
            if (!cfg.target_head)
                aim_world.y -= 0.45f;

            if (local_player && Detail::Distance3D(local_pos, aim_world) > cfg.max_distance)
                continue;

            UnityEngine::Vector2 screen_pos{};
            if (!UnityEngine::Core::WorldToScreen(camera, aim_world, screen_pos))
                continue;

            const float dx = screen_pos.x - cx;
            const float dy = screen_pos.y - cy;
            const float fov_dist = std::sqrt(dx * dx + dy * dy);
            if (fov_dist < best_dist)
            {
                best_dist = fov_dist;
                best_screen = screen_pos;
                found = true;
            }
        }

        if (found)
        {
            const float smooth = cfg.smoothing > 1.0f ? cfg.smoothing : 1.0f;
            const float move_x = ((best_screen.x - cx) * ppp) / smooth;
            const float move_y = ((best_screen.y - cy) * ppp) / smooth;
            Detail::MoveMouseRelative(move_x, move_y);
        }
    }
}
