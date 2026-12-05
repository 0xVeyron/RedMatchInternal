#pragma once

#include "dependencies/win/winapi.h"
#include "impl/sdk/redmatch_sdk.h"
#include "impl/unity/unity_gui.h"
#include "workspace/config/config.h"

namespace Workspace::Menu
{
    inline bool g_open = true;
    inline bool g_insert_down = false;
    inline std::atomic<bool>* g_unload_flag = nullptr;

    inline void SetUnloadFlag(std::atomic<bool>* running_flag)
    {
        g_unload_flag = running_flag;
    }

    inline void HandleInput()
    {
        const bool down = (GetAsyncKeyState(VK_INSERT) & 0x8000) != 0;
        if (down && !g_insert_down)
        {
            g_open = !g_open;
            if (!g_open && UnityEngine::GUI::Initialize() && SDK::Redmatch::GetLocalPlayer() != nullptr)
                UnityEngine::GUI::UnlockCursor(false, UnityEngine::CursorLockMode::Locked);
        }
        g_insert_down = down;
    }

    namespace Detail
    {
        inline const char* ChamsColorLabel(const char* prefix, int index)
        {
            static char buf[48]{};
            const char* color_name = "Gold";
            switch (index)
            {
            case 0: color_name = "Red"; break;
            case 1: color_name = "Cyan"; break;
            case 2: color_name = "Green"; break;
            case 3: color_name = "Magenta"; break;
            default: color_name = "Gold"; break;
            }
            std::snprintf(buf, sizeof(buf), "%s: %s", prefix, color_name);
            return buf;
        }

        inline const char* AimKeyLabel(Config::AimKeyMode mode)
        {
            switch (mode)
            {
            case Config::AimKeyMode::RightMouse: return "Aim Key: RMB";
            case Config::AimKeyMode::LeftMouse:  return "Aim Key: LMB";
            case Config::AimKeyMode::MouseX1:    return "Aim Key: Mouse X1";
            default:                             return "Aim Key: Always";
            }
        }

        inline void DrawStepper(float x, float y, float w, const char* label, float& val, float step, float min_v, float max_v, const char* fmt = "%.0f")
        {
            char buf[64]{};
            char val_buf[32]{};
            std::snprintf(val_buf, sizeof(val_buf), fmt, val);
            std::snprintf(buf, sizeof(buf), "%s: %s", label, val_buf);

            UnityEngine::GUI::SetColor({ 0.90f, 0.90f, 0.94f, 1.0f });
            UnityEngine::GUI::Label({ x, y, w - 72.0f, 22.0f }, buf);

            if (UnityEngine::GUI::Button({ x + w - 68.0f, y, 32.0f, 22.0f }, "-"))
            {
                val -= step;
                if (val < min_v) val = min_v;
            }
            if (UnityEngine::GUI::Button({ x + w - 32.0f, y, 32.0f, 22.0f }, "+"))
            {
                val += step;
                if (val > max_v) val = max_v;
            }
        }

        inline void DrawAimTab(float x, float y, float w)
        {
            auto& aim = Config::Get().aim;
            float cy = y;

            aim.enabled = UnityEngine::GUI::Toggle({ x, cy, w, 22.0f }, aim.enabled, "Enable Aimbot");
            cy += 24.0f;
            aim.draw_fov = UnityEngine::GUI::Toggle({ x, cy, w, 22.0f }, aim.draw_fov, "Draw FOV Circle");
            cy += 24.0f;
            aim.target_head = UnityEngine::GUI::Toggle({ x, cy, w, 22.0f }, aim.target_head, "Target Head (off = Body)");
            cy += 26.0f;

            if (UnityEngine::GUI::Button({ x, cy, w, 22.0f }, AimKeyLabel(aim.key_mode)))
            {
                int next = (static_cast<int>(aim.key_mode) + 1) % 4;
                aim.key_mode = static_cast<Config::AimKeyMode>(next);
            }
            cy += 28.0f;

            DrawStepper(x, cy, w, "FOV", aim.fov, 15.0f, 20.0f, 400.0f);
            cy += 26.0f;
            DrawStepper(x, cy, w, "Smooth", aim.smoothing, 1.0f, 1.0f, 20.0f);
            cy += 26.0f;
            DrawStepper(x, cy, w, "Max Dist", aim.max_distance, 25.0f, 25.0f, 500.0f);
        }

        inline void DrawEspTab(float x, float y, float w)
        {
            auto& esp = Config::Get().esp;
            float cy = y;

            esp.enabled = UnityEngine::GUI::Toggle({ x, cy, w, 22.0f }, esp.enabled, "Enable ESP");
            cy += 24.0f;
            esp.team_filter = UnityEngine::GUI::Toggle({ x, cy, w, 22.0f }, esp.team_filter, "Team Filter (Skip Allies)");
            cy += 24.0f;
            esp.boxes = UnityEngine::GUI::Toggle({ x, cy, w, 22.0f }, esp.boxes, "Boxes");
            cy += 24.0f;

            const char* style_txt = (esp.box_style == Config::BoxStyle::Corner)
                ? "Box Style: Corner"
                : "Box Style: Full";
            if (UnityEngine::GUI::Button({ x, cy, w, 22.0f }, style_txt))
            {
                esp.box_style = (esp.box_style == Config::BoxStyle::Corner)
                    ? Config::BoxStyle::Full
                    : Config::BoxStyle::Corner;
            }
            cy += 26.0f;

            esp.filled_box = UnityEngine::GUI::Toggle({ x, cy, w, 22.0f }, esp.filled_box, "Filled Box");
            cy += 24.0f;
            esp.health_bar = UnityEngine::GUI::Toggle({ x, cy, w, 22.0f }, esp.health_bar, "Health Bar");
            cy += 24.0f;
            esp.distance = UnityEngine::GUI::Toggle({ x, cy, w, 22.0f }, esp.distance, "Distance");
            cy += 24.0f;
            esp.head_dot = UnityEngine::GUI::Toggle({ x, cy, w, 22.0f }, esp.head_dot, "Head Dot");
            cy += 24.0f;
            esp.snaplines = UnityEngine::GUI::Toggle({ x, cy, w, 22.0f }, esp.snaplines, "Snaplines");
            cy += 26.0f;

            esp.chams = UnityEngine::GUI::Toggle({ x, cy, w, 22.0f }, esp.chams, "Player Chams");
            cy += 24.0f;
            esp.chams_through_walls = UnityEngine::GUI::Toggle({ x, cy, w, 22.0f }, esp.chams_through_walls, "Chams Through Walls");
            cy += 24.0f;
            esp.chams_vis_check = UnityEngine::GUI::Toggle({ x, cy, w, 22.0f }, esp.chams_vis_check, "Chams Visible Check");
            cy += 24.0f;
            esp.chams_show_teammates = UnityEngine::GUI::Toggle({ x, cy, w, 22.0f }, esp.chams_show_teammates, "Chams Show Teammates");
            cy += 24.0f;

            if (UnityEngine::GUI::Button({ x, cy, w, 22.0f }, ChamsColorLabel("Visible Color", esp.chams_vis_color_index)))
                esp.chams_vis_color_index = (esp.chams_vis_color_index + 1) % 5;
            cy += 24.0f;

            if (UnityEngine::GUI::Button({ x, cy, w, 22.0f }, ChamsColorLabel("Occluded Color", esp.chams_occ_color_index)))
                esp.chams_occ_color_index = (esp.chams_occ_color_index + 1) % 5;
        }

        inline void DrawWorldTab(float x, float y, float w)
        {
            auto& world = Config::Get().world;
            float cy = y;

            world.fov_changer = UnityEngine::GUI::Toggle({ x, cy, w, 22.0f }, world.fov_changer, "Camera FOV Changer");
            cy += 26.0f;
            DrawStepper(x, cy, w, "Camera FOV", world.fov_value, 5.0f, 60.0f, 150.0f);
            cy += 28.0f;

            world.no_fog = UnityEngine::GUI::Toggle({ x, cy, w, 22.0f }, world.no_fog, "Disable Fog");
            cy += 24.0f;
            world.fullbright = UnityEngine::GUI::Toggle({ x, cy, w, 22.0f }, world.fullbright, "Fullbright");
            cy += 26.0f;
            DrawStepper(x, cy, w, "Ambient", world.ambient_intensity, 0.5f, 1.0f, 6.0f, "%.1f");
            cy += 28.0f;

            world.time_scale_enabled = UnityEngine::GUI::Toggle({ x, cy, w, 22.0f }, world.time_scale_enabled, "Time Scale Override");
            cy += 26.0f;
            DrawStepper(x, cy, w, "TimeScale", world.time_scale, 0.25f, 0.25f, 4.0f, "%.2f");
        }

        inline void DrawExploitsTab(float x, float y, float w)
        {
            auto& ex = Config::Get().exploits;
            float cy = y;

            ex.rapidfire = UnityEngine::GUI::Toggle({ x, cy, w, 22.0f }, ex.rapidfire, "Rapidfire");
            cy += 24.0f;
            DrawStepper(x, cy, w, "Fire Delay", ex.fire_delay, 0.01f, 0.01f, 0.25f, "%.2f");
            cy += 26.0f;

            ex.instant_reload = UnityEngine::GUI::Toggle({ x, cy, w, 22.0f }, ex.instant_reload, "Instant Reload");
            cy += 24.0f;
            ex.no_spread = UnityEngine::GUI::Toggle({ x, cy, w, 22.0f }, ex.no_spread, "No Spread");
            cy += 24.0f;
            ex.no_recoil = UnityEngine::GUI::Toggle({ x, cy, w, 22.0f }, ex.no_recoil, "No Recoil");
            cy += 24.0f;
            ex.full_auto = UnityEngine::GUI::Toggle({ x, cy, w, 22.0f }, ex.full_auto, "Full Auto");
            cy += 26.0f;

            ex.hitbox_expander = UnityEngine::GUI::Toggle({ x, cy, w, 22.0f }, ex.hitbox_expander, "Hitbox Expander");
            cy += 24.0f;
            DrawStepper(x, cy, w, "Hitbox Scale", ex.hitbox_scale, 0.3f, 1.0f, 5.0f, "%.1f");
            cy += 26.0f;

            ex.bullet_tp = UnityEngine::GUI::Toggle({ x, cy, w, 22.0f }, ex.bullet_tp, "Bullet TP (Hold LMB)");
        }

        inline void DrawMiscTab(float x, float y, float w)
        {
            UnityEngine::GUI::SetColor({ 0.85f, 0.85f, 0.90f, 1.0f });
            UnityEngine::GUI::Label({ x, y, w, 20.0f }, "Misc & Session");

            UnityEngine::GUI::SetColor({ 1.0f, 1.0f, 1.0f, 1.0f });
            if (UnityEngine::GUI::Button({ x, y + 28.0f, w, 26.0f }, "Unload DLL [END]"))
            {
                if (g_unload_flag)
                    g_unload_flag->store(false, std::memory_order_release);
            }
        }
    }

    inline void Render(int event_type)
    {
        if (event_type == 7)
            HandleInput();

        if (!g_open || event_type == 8)
            return;

        if (!UnityEngine::GUI::Initialize())
            return;

        UnityEngine::GUI::SetEnabled(true);
        UnityEngine::GUI::SetColor({ 1.0f, 1.0f, 1.0f, 1.0f });
        UnityEngine::GUI::UnlockCursor(true, UnityEngine::CursorLockMode::Confined);

        auto& cfg = Config::Get();

        const float menu_x = 24.0f;
        const float menu_y = 24.0f;
        const float menu_w = 340.0f;
        const float menu_h = 490.0f;

        UnityEngine::GUI::DrawRectFilled({ menu_x, menu_y, menu_w, menu_h }, { 0.08f, 0.08f, 0.10f, 0.92f });
        UnityEngine::GUI::DrawRectOutline({ menu_x, menu_y, menu_w, menu_h }, 1.0f, { 0.85f, 0.22f, 0.22f, 0.90f });

        UnityEngine::GUI::SetColor({ 1.0f, 1.0f, 1.0f, 1.0f });
        UnityEngine::GUI::Label({ menu_x + 12.0f, menu_y + 8.0f, menu_w - 24.0f, 22.0f }, "RedMatchInternal  [INSERT]");

        const float tab_y = menu_y + 34.0f;
        const float tab_w = (menu_w - 40.0f) / 5.0f;

        auto draw_tab_btn = [&](const char* title, Config::MenuTab tab, int idx) {
            const bool active = (cfg.active_tab == tab);
            UnityEngine::GUI::SetColor(active
                ? UnityEngine::Color{ 0.90f, 0.30f, 0.30f, 1.0f }
                : UnityEngine::Color{ 0.70f, 0.70f, 0.75f, 1.0f });
            if (UnityEngine::GUI::Button({ menu_x + 12.0f + idx * (tab_w + 4.0f), tab_y, tab_w, 24.0f }, title))
                cfg.active_tab = tab;
        };

        draw_tab_btn("Aim", Config::MenuTab::Aim, 0);
        draw_tab_btn("ESP", Config::MenuTab::Esp, 1);
        draw_tab_btn("World", Config::MenuTab::World, 2);
        draw_tab_btn("Exploits", Config::MenuTab::Exploits, 3);
        draw_tab_btn("Misc", Config::MenuTab::Misc, 4);

        UnityEngine::GUI::SetColor({ 1.0f, 1.0f, 1.0f, 1.0f });
        const float content_x = menu_x + 14.0f;
        const float content_y = tab_y + 34.0f;
        const float content_w = menu_w - 28.0f;

        switch (cfg.active_tab)
        {
        case Config::MenuTab::Aim:
            Detail::DrawAimTab(content_x, content_y, content_w);
            break;
        case Config::MenuTab::Esp:
            Detail::DrawEspTab(content_x, content_y, content_w);
            break;
        case Config::MenuTab::World:
            Detail::DrawWorldTab(content_x, content_y, content_w);
            break;
        case Config::MenuTab::Exploits:
            Detail::DrawExploitsTab(content_x, content_y, content_w);
            break;
        case Config::MenuTab::Misc:
            Detail::DrawMiscTab(content_x, content_y, content_w);
            break;
        }
    }
}
