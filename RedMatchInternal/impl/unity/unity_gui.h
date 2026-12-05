#pragma once

#include "impl/il2cpp/il2cpp_api.h"
#include "impl/unity/unity_types.h"
#include "impl/unity/unity_engine.h"

namespace UnityEngine::GUI
{
    namespace Detail
    {
        using FnSetColor = void (*)(Color, const Il2Cpp::MethodInfo*);
        using FnSetEnabled = void (*)(bool, const Il2Cpp::MethodInfo*);
        using FnGetSkin = void* (*)(const Il2Cpp::MethodInfo*);
        using FnSkinGetStyle = void* (*)(void*, const Il2Cpp::MethodInfo*);
        using FnContentTemp = void* (*)(Il2Cpp::Il2CppString*, const Il2Cpp::MethodInfo*);
        using FnBox = void (*)(Rect, void*, void*, const Il2Cpp::MethodInfo*);
        using FnLabel = void (*)(Rect, void*, void*, const Il2Cpp::MethodInfo*);
        using FnButton = bool (*)(Rect, void*, void*, const Il2Cpp::MethodInfo*);
        using FnToggle = bool (*)(Rect, bool, void*, void*, const Il2Cpp::MethodInfo*);
        using FnDrawTexture = void (*)(Rect, void*, const Il2Cpp::MethodInfo*);
        using FnCursorSetVisible = void (*)(bool, const Il2Cpp::MethodInfo*);
        using FnCursorSetLockState = void (*)(int, const Il2Cpp::MethodInfo*);

        inline const Il2Cpp::MethodInfo* m_set_color = nullptr;
        inline const Il2Cpp::MethodInfo* m_set_enabled = nullptr;
        inline const Il2Cpp::MethodInfo* m_get_skin = nullptr;
        inline const Il2Cpp::MethodInfo* m_skin_box = nullptr;
        inline const Il2Cpp::MethodInfo* m_skin_label = nullptr;
        inline const Il2Cpp::MethodInfo* m_skin_button = nullptr;
        inline const Il2Cpp::MethodInfo* m_skin_toggle = nullptr;
        inline const Il2Cpp::MethodInfo* m_content_temp = nullptr;
        inline const Il2Cpp::MethodInfo* m_box = nullptr;
        inline const Il2Cpp::MethodInfo* m_label = nullptr;
        inline const Il2Cpp::MethodInfo* m_button = nullptr;
        inline const Il2Cpp::MethodInfo* m_toggle = nullptr;
        inline const Il2Cpp::MethodInfo* m_draw_texture = nullptr;
        inline const Il2Cpp::MethodInfo* m_cursor_visible = nullptr;
        inline const Il2Cpp::MethodInfo* m_cursor_lock = nullptr;

        inline bool g_initialized = false;
    }

    inline bool Initialize()
    {
        if (Detail::g_initialized)
            return true;

        auto* gui_class = Il2Cpp::GetClass("UnityEngine.IMGUIModule.dll", "UnityEngine", "GUI");
        auto* skin_class = Il2Cpp::GetClass("UnityEngine.IMGUIModule.dll", "UnityEngine", "GUISkin");
        auto* content_class = Il2Cpp::GetClass("UnityEngine.IMGUIModule.dll", "UnityEngine", "GUIContent");
        auto* cursor_class = Il2Cpp::GetClass("UnityEngine.CoreModule.dll", "UnityEngine", "Cursor");

        if (!gui_class || !skin_class || !content_class)
            return false;

        Detail::m_set_color = Il2Cpp::GetMethod(gui_class, "set_color", 1);
        Detail::m_set_enabled = Il2Cpp::GetMethod(gui_class, "set_enabled", 1);
        Detail::m_get_skin = Il2Cpp::GetMethod(gui_class, "get_skin", 0);
        Detail::m_box = Il2Cpp::GetMethodWithParamType(gui_class, "Box", 3, 1, "GUIContent");
        Detail::m_label = Il2Cpp::GetMethodWithParamType(gui_class, "Label", 3, 1, "GUIContent");
        Detail::m_button = Il2Cpp::GetMethodWithParamType(gui_class, "Button", 3, 1, "GUIContent");
        Detail::m_toggle = Il2Cpp::GetMethodWithParamType(gui_class, "Toggle", 4, 2, "GUIContent");
        Detail::m_draw_texture = Il2Cpp::GetMethod(gui_class, "DrawTexture", 2);

        Detail::m_skin_box = Il2Cpp::GetMethod(skin_class, "get_box", 0);
        Detail::m_skin_label = Il2Cpp::GetMethod(skin_class, "get_label", 0);
        Detail::m_skin_button = Il2Cpp::GetMethod(skin_class, "get_button", 0);
        Detail::m_skin_toggle = Il2Cpp::GetMethod(skin_class, "get_toggle", 0);

        Detail::m_content_temp = Il2Cpp::GetMethodWithParamType(content_class, "Temp", 1, 0, "String");

        if (cursor_class)
        {
            Detail::m_cursor_visible = Il2Cpp::GetMethod(cursor_class, "set_visible", 1);
            Detail::m_cursor_lock = Il2Cpp::GetMethod(cursor_class, "set_lockState", 1);
        }

        Detail::g_initialized =
            Detail::m_set_color &&
            Detail::m_get_skin &&
            Detail::m_skin_box &&
            Detail::m_skin_label &&
            Detail::m_skin_button &&
            Detail::m_skin_toggle &&
            Detail::m_content_temp &&
            Detail::m_box &&
            Detail::m_label &&
            Detail::m_button &&
            Detail::m_toggle &&
            Detail::m_draw_texture;

        return Detail::g_initialized;
    }

    inline void SetColor(Color c)
    {
        if (!Detail::m_set_color || !Detail::m_set_color->methodPointer)
            return;
        reinterpret_cast<Detail::FnSetColor>(Detail::m_set_color->methodPointer)(c, Detail::m_set_color);
    }

    inline void SetEnabled(bool enabled)
    {
        if (!Detail::m_set_enabled || !Detail::m_set_enabled->methodPointer)
            return;
        reinterpret_cast<Detail::FnSetEnabled>(Detail::m_set_enabled->methodPointer)(enabled, Detail::m_set_enabled);
    }

    inline void* GetSkin()
    {
        if (!Detail::m_get_skin || !Detail::m_get_skin->methodPointer)
            return nullptr;
        return reinterpret_cast<Detail::FnGetSkin>(Detail::m_get_skin->methodPointer)(Detail::m_get_skin);
    }

    inline void* TempContent(const char* text)
    {
        if (!Detail::m_content_temp || !Detail::m_content_temp->methodPointer)
            return nullptr;
        auto* str = Il2Cpp::NewString(text);
        if (!str)
            return nullptr;
        return reinterpret_cast<Detail::FnContentTemp>(Detail::m_content_temp->methodPointer)(str, Detail::m_content_temp);
    }

    inline void Box(Rect rect, const char* text)
    {
        void* skin = GetSkin();
        void* content = TempContent(text);
        if (!skin || !content || !Detail::m_skin_box || !Detail::m_box)
            return;
        void* style = reinterpret_cast<Detail::FnSkinGetStyle>(Detail::m_skin_box->methodPointer)(skin, Detail::m_skin_box);
        if (!style)
            return;
        reinterpret_cast<Detail::FnBox>(Detail::m_box->methodPointer)(rect, content, style, Detail::m_box);
    }

    inline void Label(Rect rect, const char* text)
    {
        void* skin = GetSkin();
        void* content = TempContent(text);
        if (!skin || !content || !Detail::m_skin_label || !Detail::m_label)
            return;
        void* style = reinterpret_cast<Detail::FnSkinGetStyle>(Detail::m_skin_label->methodPointer)(skin, Detail::m_skin_label);
        if (!style)
            return;
        reinterpret_cast<Detail::FnLabel>(Detail::m_label->methodPointer)(rect, content, style, Detail::m_label);
    }

    inline bool Button(Rect rect, const char* text)
    {
        void* skin = GetSkin();
        void* content = TempContent(text);
        if (!skin || !content || !Detail::m_skin_button || !Detail::m_button)
            return false;
        void* style = reinterpret_cast<Detail::FnSkinGetStyle>(Detail::m_skin_button->methodPointer)(skin, Detail::m_skin_button);
        if (!style)
            return false;
        return reinterpret_cast<Detail::FnButton>(Detail::m_button->methodPointer)(rect, content, style, Detail::m_button);
    }

    inline bool Toggle(Rect rect, bool value, const char* text)
    {
        void* skin = GetSkin();
        void* content = TempContent(text);
        if (!skin || !content || !Detail::m_skin_toggle || !Detail::m_toggle)
            return value;
        void* style = reinterpret_cast<Detail::FnSkinGetStyle>(Detail::m_skin_toggle->methodPointer)(skin, Detail::m_skin_toggle);
        if (!style)
            return value;
        return reinterpret_cast<Detail::FnToggle>(Detail::m_toggle->methodPointer)(rect, value, content, style, Detail::m_toggle);
    }

    inline void DrawRectFilled(Rect rect, Color col)
    {
        void* tex = Core::WhiteTexture();
        if (!tex || !Detail::m_draw_texture || !Detail::m_draw_texture->methodPointer)
            return;
        SetColor(col);
        reinterpret_cast<Detail::FnDrawTexture>(Detail::m_draw_texture->methodPointer)(rect, tex, Detail::m_draw_texture);
    }

    inline void DrawRectOutline(Rect rect, float thickness, Color col)
    {
        DrawRectFilled({ rect.x, rect.y, rect.width, thickness }, col);
        DrawRectFilled({ rect.x, rect.y + rect.height - thickness, rect.width, thickness }, col);
        DrawRectFilled({ rect.x, rect.y, thickness, rect.height }, col);
        DrawRectFilled({ rect.x + rect.width - thickness, rect.y, thickness, rect.height }, col);
    }

    inline void DrawCornerBox(Rect rect, float thickness, Color col)
    {
        const float w = rect.width * 0.25f;
        const float h = rect.height * 0.20f;

        DrawRectFilled({ rect.x, rect.y, w, thickness }, col);
        DrawRectFilled({ rect.x, rect.y, thickness, h }, col);
        DrawRectFilled({ rect.x + rect.width - w, rect.y, w, thickness }, col);
        DrawRectFilled({ rect.x + rect.width - thickness, rect.y, thickness, h }, col);
        DrawRectFilled({ rect.x, rect.y + rect.height - thickness, w, thickness }, col);
        DrawRectFilled({ rect.x, rect.y + rect.height - h, thickness, h }, col);
        DrawRectFilled({ rect.x + rect.width - w, rect.y + rect.height - thickness, w, thickness }, col);
        DrawRectFilled({ rect.x + rect.width - thickness, rect.y + rect.height - h, thickness, h }, col);
    }

    inline void UnlockCursor(bool visible, CursorLockMode lock_mode)
    {
        if (Detail::m_cursor_visible && Detail::m_cursor_visible->methodPointer)
            reinterpret_cast<Detail::FnCursorSetVisible>(Detail::m_cursor_visible->methodPointer)(visible, Detail::m_cursor_visible);
        if (Detail::m_cursor_lock && Detail::m_cursor_lock->methodPointer)
            reinterpret_cast<Detail::FnCursorSetLockState>(Detail::m_cursor_lock->methodPointer)(static_cast<int>(lock_mode), Detail::m_cursor_lock);
    }
}
