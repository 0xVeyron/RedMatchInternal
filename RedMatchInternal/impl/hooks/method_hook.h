#pragma once

#include "impl/il2cpp/il2cpp_api.h"

namespace Hooks
{
    class MethodHook
    {
    public:
        bool Attach(const Il2Cpp::MethodInfo* target, void* detour, void** original_out)
        {
            if (!target || !detour || !target->methodPointer)
                return false;

            m_target = const_cast<Il2Cpp::MethodInfo*>(target);
            m_original = reinterpret_cast<void*>(m_target->methodPointer);

            if (original_out)
                *original_out = m_original;

            return WriteMethodPointer(reinterpret_cast<Il2Cpp::Il2CppMethodPointer>(detour));
        }

        void Detach()
        {
            if (!m_target || !m_original)
                return;

            WriteMethodPointer(reinterpret_cast<Il2Cpp::Il2CppMethodPointer>(m_original));
            m_target = nullptr;
            m_original = nullptr;
        }

        bool IsAttached() const
        {
            return m_target != nullptr;
        }

    private:
        bool WriteMethodPointer(Il2Cpp::Il2CppMethodPointer ptr)
        {
            DWORD old_protect = 0;
            if (!VirtualProtect(&m_target->methodPointer, sizeof(m_target->methodPointer), PAGE_READWRITE, &old_protect))
                return false;

            m_target->methodPointer = ptr;
            VirtualProtect(&m_target->methodPointer, sizeof(m_target->methodPointer), old_protect, &old_protect);
            return true;
        }

        Il2Cpp::MethodInfo* m_target = nullptr;
        void* m_original = nullptr;
    };
}
