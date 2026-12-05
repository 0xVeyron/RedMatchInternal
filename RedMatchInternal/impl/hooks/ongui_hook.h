#pragma once

#include "impl/hooks/method_hook.h"
#include "workspace/features/aim/aim.h"
#include "workspace/features/esp/esp.h"
#include "workspace/features/exploits/exploits.h"
#include "workspace/features/world/world.h"
#include "workspace/menu/menu.h"

namespace Hooks::OnGUIHook
{
    namespace Detail
    {
        using FnOnGUI = void (*)(void* instance, const Il2Cpp::MethodInfo* method);

        inline MethodHook g_hook;
        inline FnOnGUI g_original = nullptr;

        inline void Detour(void* instance, const Il2Cpp::MethodInfo* method)
        {
            const int event_type = UnityEngine::Core::Initialize()
                ? UnityEngine::Core::GetEventType()
                : 7;

            if (event_type == 7)
            {
                Workspace::Features::World::Run();
                Workspace::Features::Exploits::Run(Workspace::Menu::g_open);
                Workspace::Features::Esp::Render();
                Workspace::Features::Aim::Run(Workspace::Menu::g_open);
            }

            Workspace::Menu::Render(event_type);

            if (UnityEngine::GUI::Initialize())
            {
                UnityEngine::GUI::SetColor({ 1.0f, 1.0f, 1.0f, 1.0f });
                UnityEngine::GUI::SetEnabled(true);
            }

            if (g_original)
                g_original(instance, method);
        }
    }

    inline bool Install()
    {
        if (Detail::g_hook.IsAttached())
            return true;

        auto* console_class = Il2Cpp::GetClass("Assembly-CSharp.dll", "Redlabs.Console.UI", "Console");
        if (!console_class)
            return false;

        const Il2Cpp::MethodInfo* on_gui = Il2Cpp::GetMethod(console_class, "OnGUI", 0);
        if (!on_gui)
            return false;

        return Detail::g_hook.Attach(
            on_gui,
            reinterpret_cast<void*>(&Detail::Detour),
            reinterpret_cast<void**>(&Detail::g_original)
        );
    }

    inline void Uninstall()
    {
        Detail::g_hook.Detach();
        Detail::g_original = nullptr;
    }
}
