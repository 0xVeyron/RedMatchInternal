#include "impl/include.h"

namespace
{
    HMODULE g_module = nullptr;
    std::atomic<bool> g_running{false};
    std::atomic<bool> g_cleaned_up{false};
    FILE* g_console_out = nullptr;
    FILE* g_console_err = nullptr;
    bool g_owns_console = false;

    void InitConsole()
    {
        if (AllocConsole())
        {
            g_owns_console = true;
            freopen_s(&g_console_out, "CONOUT$", "w", stdout);
            freopen_s(&g_console_err, "CONOUT$", "w", stderr);
        }
    }

    void Cleanup()
    {
        if (g_cleaned_up.exchange(true, std::memory_order_acq_rel))
            return;

        Hooks::OnGUIHook::Uninstall();
        Sleep(50);
        Workspace::Features::Chams::Cleanup();
        Workspace::Features::Exploits::Cleanup();
        Workspace::Features::World::Cleanup();

        if (g_owns_console)
        {
            if (g_console_out)
            {
                fclose(g_console_out);
                g_console_out = nullptr;
            }
            if (g_console_err)
            {
                fclose(g_console_err);
                g_console_err = nullptr;
            }
            FreeConsole();
            g_owns_console = false;
        }
    }

    DWORD WINAPI MainThread(LPVOID param)
    {
        auto* const self = static_cast<HMODULE>(param);

        {
#ifdef _DEBUG
            InitConsole();
            std::printf("[RedMatchInternal] attached (INSERT = menu, END = unload)\n");
#endif

            Workspace::Menu::SetUnloadFlag(&g_running);

            while (g_running.load(std::memory_order_acquire) && !Il2Cpp::Initialize())
            {
                if (GetAsyncKeyState(VK_END) & 1)
                    g_running.store(false, std::memory_order_release);
                Sleep(100);
            }

            if (g_running.load(std::memory_order_acquire))
            {
                const bool hooked = Hooks::OnGUIHook::Install();
#ifdef _DEBUG
                std::printf("[RedMatchInternal] OnGUIHook: %s\n", hooked ? "ok" : "failed");
#else
                (void)hooked;
#endif
            }

            while (g_running.load(std::memory_order_acquire))
            {

                Sleep(10);
            }

            Cleanup();
        }

        FreeLibraryAndExitThread(self, 0);
    }
}

extern "C" __declspec(dllexport) void Unload()
{
    g_running.store(false, std::memory_order_release);
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved)
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
        DisableThreadLibraryCalls(hModule);
        g_module = hModule;
        g_cleaned_up.store(false, std::memory_order_release);
        g_running.store(true, std::memory_order_release);

        if (HANDLE thread = CreateThread(nullptr, 0, MainThread, hModule, 0, nullptr))
        {
            CloseHandle(thread);
        }
        else
        {
            g_running.store(false, std::memory_order_release);
            return FALSE;
        }
        break;

    case DLL_PROCESS_DETACH:
        g_running.store(false, std::memory_order_release);
        if (lpReserved == nullptr)
        {
            Cleanup();
        }
        break;
    }

    return TRUE;
}
