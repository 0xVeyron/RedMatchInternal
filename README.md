# RedMatchInternal

Internal x64 C++ DLL for **Redmatch 2** (Unity IL2CPP), rendered natively through Unity Engine IMGUI (`UnityEngine.GUI`) without external DirectX overlays.

![RedMatchInternal Preview](Redmatch_2_sxRoSXGODM.jpg)

> **Support / Stars:** If you find this project useful, please consider giving the repository a **Star** — more projects, updates, and releases will follow!

## Known Issues

- **Visible Check** (`Physics.Linecast`) is currently buggy.
- **Team Check** (`Team Filter` / `IsTeammate`) is currently buggy.

## Features

### Aim
- Enable / Disable Aimbot
- FOV Circle overlay + adjustable FOV radius
- Aim Key selection (`RMB`, `LMB`, `Mouse X1`, `Always`)
- Target bone switch (`Head` / `Body`)
- Adjustable Smoothing and Max Distance

### ESP
- Player Boxes (`Corner` / `Full` style) & Filled Box
- Health Bar (`HealthSyncer`)
- Distance indicator, Head Dot & Snaplines
- Player Chams (`Hidden/Internal-Colored` material, Through Walls `_ZTest`, color presets)
- Team Filter & Visible Check toggles *(see Known Issues)*

### World
- Camera FOV Changer
- Disable Fog (`RenderSettings.set_fog`)
- Fullbright (`RenderSettings.set_ambientIntensity`)
- Time Scale Override (`Time.set_timeScale`)

### Exploits
- Weapon Mods: Rapidfire (configurable fire delay), Instant Reload, No Spread, No Recoil, Full Auto
- Player Mods: Hitbox Expander (adjustable scale), Bullet TP (`Hold LMB`)

### Misc
- Safe full DLL unload (`Unload DLL` button or `END` key) restoring hooks, materials, hitboxes, and world settings before `FreeLibraryAndExitThread`

## Controls

| Key | Action |
|---|---|
| `INSERT` | Toggle menu (confines cursor when open, re-locks cursor in-game on close) |
| `END` | Cleanly unload DLL |

## Project Structure

```text
RedMatchInternal/
├── RedMatchInternal.cpp          # DllMain, worker thread, cleanup & FreeLibraryAndExitThread
├── dependencies/
│   └── win/winapi.h              # Windows & STL base headers
├── impl/
│   ├── include.h                 # Central header include hub
│   ├── il2cpp/il2cpp_api.h       # Dynamic GameAssembly.dll IL2CPP API resolver
│   ├── hooks/
│   │   ├── method_hook.h         # MethodInfo::methodPointer hook helper
│   │   └── ongui_hook.h          # Redlabs.Console.UI.Console::OnGUI hook
│   ├── sdk/redmatch_sdk.h        # PlayerController, HealthSyncer & Item offsets/accessors
│   └── unity/
│       ├── unity_types.h         # Vector2, Vector3, Rect, Color, CursorLockMode
│       ├── unity_engine.h        # Camera, Transform, Physics, RenderSettings, Time, Material
│       └── unity_gui.h           # UnityEngine.GUI & Cursor wrappers
└── workspace/
    ├── config/config.h           # Tab & feature configuration state
    ├── menu/menu.h               # Tabbed Unity IMGUI menu
    └── features/
        ├── aim/aim.h             # Aimbot & FOV circle
        ├── esp/
        │   ├── esp.h             # 2D/3D ESP rendering
        │   └── chams.h           # Material-based player chams
        ├── world/world.h         # FOV, fog, ambient light, timescale
        └── exploits/exploits.h   # Weapon & player modifications
```

## Build

1. Open `RedMatchInternal.sln` in **Visual Studio 2022** (`v143` toolset, C++17).
2. Select **`Release | x64`** (or **`Debug | x64`**).
3. Build the solution to output `RedMatchInternal.dll`.
4. Inject `RedMatchInternal.dll` into the 64-bit game process.

