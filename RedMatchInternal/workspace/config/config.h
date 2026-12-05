#pragma once

#include "impl/unity/unity_types.h"

namespace Workspace::Config
{
    enum class MenuTab : int
    {
        Aim = 0,
        Esp = 1,
        World = 2,
        Exploits = 3,
        Misc = 4
    };

    enum class BoxStyle : int
    {
        Full = 0,
        Corner = 1
    };

    enum class AimKeyMode : int
    {
        RightMouse = 0,
        LeftMouse = 1,
        MouseX1 = 2,
        Always = 3
    };

    struct AimSettings
    {
        bool enabled = false;
        bool draw_fov = true;
        float fov = 120.0f;
        float smoothing = 4.0f;
        bool target_head = true;
        float max_distance = 250.0f;
        AimKeyMode key_mode = AimKeyMode::RightMouse;
    };

    struct EspSettings
    {
        bool enabled = true;
        bool team_filter = true;
        bool boxes = true;
        BoxStyle box_style = BoxStyle::Corner;
        bool filled_box = false;
        bool health_bar = true;
        bool distance = true;
        bool snaplines = false;
        bool head_dot = true;
        float max_distance = 250.0f;

        bool chams = true;
        bool chams_through_walls = true;
        bool chams_vis_check = true;
        bool chams_show_teammates = false;
        int chams_vis_color_index = 2;
        int chams_occ_color_index = 0;

        UnityEngine::Color box_color{ 0.95f, 0.25f, 0.25f, 1.0f };
        UnityEngine::Color fill_color{ 0.10f, 0.10f, 0.12f, 0.30f };
        UnityEngine::Color snapline_color{ 1.0f, 1.0f, 1.0f, 0.65f };
    };

    struct WorldSettings
    {
        bool fov_changer = false;
        float fov_value = 105.0f;
        bool fullbright = false;
        float ambient_intensity = 2.5f;
        bool no_fog = false;
        bool time_scale_enabled = false;
        float time_scale = 1.0f;
    };

    struct ExploitsSettings
    {
        bool rapidfire = false;
        float fire_delay = 0.02f;
        bool instant_reload = false;
        bool no_spread = false;
        bool no_recoil = false;
        bool full_auto = false;
        bool hitbox_expander = false;
        float hitbox_scale = 2.2f;
        bool bullet_tp = false;
    };

    struct AppConfig
    {
        MenuTab active_tab = MenuTab::Esp;
        AimSettings aim{};
        EspSettings esp{};
        WorldSettings world{};
        ExploitsSettings exploits{};
    };

    inline AppConfig& Get()
    {
        static AppConfig instance{};
        return instance;
    }
}
