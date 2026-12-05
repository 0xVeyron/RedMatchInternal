#pragma once

#include "impl/il2cpp/il2cpp_api.h"
#include "impl/unity/unity_types.h"

namespace UnityEngine::Core
{
    namespace Detail
    {
        using FnScreenDim = int (*) (const Il2Cpp::MethodInfo*);
        using FnCameraMain = void* (*)(const Il2Cpp::MethodInfo*);
        using FnCameraSetFov = void (*)(void*, float, const Il2Cpp::MethodInfo*);
        using FnWorldToScreenInjected = void (*)(void*, Vector3*, int, Vector3*, const Il2Cpp::MethodInfo*);
        using FnGetTransform = void* (*)(void*, const Il2Cpp::MethodInfo*);
        using FnGetComponent = void* (*)(void*, void*, const Il2Cpp::MethodInfo*);
        using FnGetPositionInjected = void (*)(void*, Vector3*, const Il2Cpp::MethodInfo*);
        using FnSetVector3Injected = void (*)(void*, Vector3*, const Il2Cpp::MethodInfo*);
        using FnPixelsPerPoint = float (*)(const Il2Cpp::MethodInfo*);
        using FnTimeSetScale = void (*)(float, const Il2Cpp::MethodInfo*);
        using FnRenderSetFog = void (*)(bool, const Il2Cpp::MethodInfo*);
        using FnRenderSetAmbient = void (*)(float, const Il2Cpp::MethodInfo*);
        using FnIsNativeAlive = bool (*)(void*, const Il2Cpp::MethodInfo*);
        using FnSetHideFlags = void (*)(void*, int, const Il2Cpp::MethodInfo*);
        using FnEventCurrent = void* (*)(const Il2Cpp::MethodInfo*);
        using FnEventType = int (*)(void*, const Il2Cpp::MethodInfo*);
        using FnLinecast = bool (*)(Vector3, Vector3, int, const Il2Cpp::MethodInfo*);
        using FnFindObjectsOfType = void* (*)(void*, const Il2Cpp::MethodInfo*);
        using FnWhiteTexture = void* (*)(const Il2Cpp::MethodInfo*);
        using FnShaderFind = void* (*)(Il2Cpp::Il2CppString*, const Il2Cpp::MethodInfo*);
        using FnMaterialCtorShader = void (*)(void*, void*, const Il2Cpp::MethodInfo*);
        using FnMaterialSetColor = void (*)(void*, Il2Cpp::Il2CppString*, Color, const Il2Cpp::MethodInfo*);
        using FnMaterialSetInt = void (*)(void*, Il2Cpp::Il2CppString*, int, const Il2Cpp::MethodInfo*);
        using FnRendererGetMaterial = void* (*)(void*, const Il2Cpp::MethodInfo*);
        using FnRendererSetMaterial = void (*)(void*, void*, const Il2Cpp::MethodInfo*);

        inline Il2Cpp::Il2CppClass* c_material = nullptr;

        inline const Il2Cpp::MethodInfo* m_screen_width = nullptr;
        inline const Il2Cpp::MethodInfo* m_screen_height = nullptr;
        inline const Il2Cpp::MethodInfo* m_camera_main = nullptr;
        inline const Il2Cpp::MethodInfo* m_camera_set_fov = nullptr;
        inline const Il2Cpp::MethodInfo* m_w2s_injected = nullptr;
        inline const Il2Cpp::MethodInfo* m_get_transform = nullptr;
        inline const Il2Cpp::MethodInfo* m_go_get_transform = nullptr;
        inline const Il2Cpp::MethodInfo* m_get_component = nullptr;
        inline const Il2Cpp::MethodInfo* m_get_pos_injected = nullptr;
        inline const Il2Cpp::MethodInfo* m_set_pos_injected = nullptr;
        inline const Il2Cpp::MethodInfo* m_set_scale_injected = nullptr;
        inline const Il2Cpp::MethodInfo* m_pixels_per_point = nullptr;
        inline const Il2Cpp::MethodInfo* m_time_set_scale = nullptr;
        inline const Il2Cpp::MethodInfo* m_render_set_fog = nullptr;
        inline const Il2Cpp::MethodInfo* m_render_set_ambient = nullptr;
        inline const Il2Cpp::MethodInfo* m_is_native_alive = nullptr;
        inline const Il2Cpp::MethodInfo* m_set_hide_flags = nullptr;
        inline const Il2Cpp::MethodInfo* m_event_current = nullptr;
        inline const Il2Cpp::MethodInfo* m_event_type = nullptr;
        inline const Il2Cpp::MethodInfo* m_linecast = nullptr;
        inline const Il2Cpp::MethodInfo* m_find_objects = nullptr;
        inline const Il2Cpp::MethodInfo* m_white_texture = nullptr;
        inline const Il2Cpp::MethodInfo* m_shader_find = nullptr;
        inline const Il2Cpp::MethodInfo* m_mat_ctor_shader = nullptr;
        inline const Il2Cpp::MethodInfo* m_mat_set_color = nullptr;
        inline const Il2Cpp::MethodInfo* m_mat_set_int = nullptr;
        inline const Il2Cpp::MethodInfo* m_renderer_get_mat = nullptr;
        inline const Il2Cpp::MethodInfo* m_renderer_set_mat = nullptr;

        inline bool g_initialized = false;
    }

    inline bool Initialize()
    {
        if (Detail::g_initialized)
            return true;

        auto* screen_cls = Il2Cpp::GetClass("UnityEngine.CoreModule.dll", "UnityEngine", "Screen");
        auto* camera_cls = Il2Cpp::GetClass("UnityEngine.CoreModule.dll", "UnityEngine", "Camera");
        auto* comp_cls = Il2Cpp::GetClass("UnityEngine.CoreModule.dll", "UnityEngine", "Component");
        auto* go_cls = Il2Cpp::GetClass("UnityEngine.CoreModule.dll", "UnityEngine", "GameObject");
        auto* gui_util_cls = Il2Cpp::GetClass("UnityEngine.IMGUIModule.dll", "UnityEngine", "GUIUtility");
        auto* trans_cls = Il2Cpp::GetClass("UnityEngine.CoreModule.dll", "UnityEngine", "Transform");
        auto* obj_cls = Il2Cpp::GetClass("UnityEngine.CoreModule.dll", "UnityEngine", "Object");
        auto* tex_cls = Il2Cpp::GetClass("UnityEngine.CoreModule.dll", "UnityEngine", "Texture2D");
        auto* shader_cls = Il2Cpp::GetClass("UnityEngine.CoreModule.dll", "UnityEngine", "Shader");
        auto* mat_cls = Il2Cpp::GetClass("UnityEngine.CoreModule.dll", "UnityEngine", "Material");
        auto* rend_cls = Il2Cpp::GetClass("UnityEngine.CoreModule.dll", "UnityEngine", "Renderer");
        auto* time_cls = Il2Cpp::GetClass("UnityEngine.CoreModule.dll", "UnityEngine", "Time");
        auto* render_settings_cls = Il2Cpp::GetClass("UnityEngine.CoreModule.dll", "UnityEngine", "RenderSettings");
        auto* event_cls = Il2Cpp::GetClass("UnityEngine.IMGUIModule.dll", "UnityEngine", "Event");
        auto* physics_cls = Il2Cpp::GetClass("UnityEngine.PhysicsModule.dll", "UnityEngine", "Physics");

        if (!screen_cls || !camera_cls || !comp_cls || !trans_cls || !obj_cls || !tex_cls || !shader_cls || !mat_cls || !rend_cls)
            return false;

        Detail::c_material = mat_cls;

        Detail::m_screen_width = Il2Cpp::GetMethod(screen_cls, "get_width", 0);
        Detail::m_screen_height = Il2Cpp::GetMethod(screen_cls, "get_height", 0);
        Detail::m_camera_main = Il2Cpp::GetMethod(camera_cls, "get_main", 0);
        Detail::m_camera_set_fov = Il2Cpp::GetMethod(camera_cls, "set_fieldOfView", 1);
        Detail::m_w2s_injected = Il2Cpp::GetMethod(camera_cls, "WorldToScreenPoint_Injected", 3);
        Detail::m_get_transform = Il2Cpp::GetMethod(comp_cls, "get_transform", 0);
        Detail::m_go_get_transform = go_cls ? Il2Cpp::GetMethod(go_cls, "get_transform", 0) : nullptr;
        Detail::m_get_component = Il2Cpp::GetMethodWithParamType(comp_cls, "GetComponent", 1, 0, "Type");
        Detail::m_get_pos_injected = Il2Cpp::GetMethod(trans_cls, "get_position_Injected", 1);
        Detail::m_set_pos_injected = Il2Cpp::GetMethod(trans_cls, "set_position_Injected", 1);
        Detail::m_set_scale_injected = Il2Cpp::GetMethod(trans_cls, "set_localScale_Injected", 1);
        Detail::m_pixels_per_point = gui_util_cls ? Il2Cpp::GetMethod(gui_util_cls, "get_pixelsPerPoint", 0) : nullptr;
        Detail::m_time_set_scale = time_cls ? Il2Cpp::GetMethod(time_cls, "set_timeScale", 1) : nullptr;
        Detail::m_render_set_fog = render_settings_cls ? Il2Cpp::GetMethod(render_settings_cls, "set_fog", 1) : nullptr;
        Detail::m_render_set_ambient = render_settings_cls ? Il2Cpp::GetMethod(render_settings_cls, "set_ambientIntensity", 1) : nullptr;
        Detail::m_is_native_alive = Il2Cpp::GetMethod(obj_cls, "IsNativeObjectAlive", 1);
        Detail::m_set_hide_flags = Il2Cpp::GetMethod(obj_cls, "set_hideFlags", 1);
        Detail::m_event_current = event_cls ? Il2Cpp::GetMethod(event_cls, "get_current", 0) : nullptr;
        Detail::m_event_type = event_cls ? Il2Cpp::GetMethod(event_cls, "get_type", 0) : nullptr;
        Detail::m_linecast = physics_cls ? Il2Cpp::GetMethodWithParamType(physics_cls, "Linecast", 3, 2, "Int32") : nullptr;
        Detail::m_find_objects = Il2Cpp::GetMethodWithParamType(obj_cls, "FindObjectsOfType", 1, 0, "Type");
        Detail::m_white_texture = Il2Cpp::GetMethod(tex_cls, "get_whiteTexture", 0);
        Detail::m_shader_find = Il2Cpp::GetMethod(shader_cls, "Find", 1);
        Detail::m_mat_ctor_shader = Il2Cpp::GetMethodWithParamType(mat_cls, ".ctor", 1, 0, "Shader");
        Detail::m_mat_set_color = Il2Cpp::GetMethodWithParamType(mat_cls, "SetColor", 2, 0, "String");
        Detail::m_mat_set_int = Il2Cpp::GetMethodWithParamType(mat_cls, "SetInt", 2, 0, "String");
        Detail::m_renderer_get_mat = Il2Cpp::GetMethod(rend_cls, "get_material", 0);
        Detail::m_renderer_set_mat = Il2Cpp::GetMethod(rend_cls, "set_material", 1);

        Detail::g_initialized =
            Detail::m_screen_width &&
            Detail::m_screen_height &&
            Detail::m_camera_main &&
            Detail::m_w2s_injected &&
            Detail::m_get_transform &&
            Detail::m_get_pos_injected &&
            Detail::m_find_objects &&
            Detail::m_white_texture;

        return Detail::g_initialized;
    }

    inline int ScreenWidth()
    {
        if (!Detail::m_screen_width || !Detail::m_screen_width->methodPointer)
            return 0;
        return reinterpret_cast<Detail::FnScreenDim>(Detail::m_screen_width->methodPointer)(Detail::m_screen_width);
    }

    inline int ScreenHeight()
    {
        if (!Detail::m_screen_height || !Detail::m_screen_height->methodPointer)
            return 0;
        return reinterpret_cast<Detail::FnScreenDim>(Detail::m_screen_height->methodPointer)(Detail::m_screen_height);
    }

    inline void* MainCamera()
    {
        if (!Detail::m_camera_main || !Detail::m_camera_main->methodPointer)
            return nullptr;
        return reinterpret_cast<Detail::FnCameraMain>(Detail::m_camera_main->methodPointer)(Detail::m_camera_main);
    }

    inline float PixelsPerPoint()
    {
        if (!Detail::m_pixels_per_point || !Detail::m_pixels_per_point->methodPointer)
            return 1.0f;
        const float ppp = reinterpret_cast<Detail::FnPixelsPerPoint>(Detail::m_pixels_per_point->methodPointer)(Detail::m_pixels_per_point);
        return ppp > 0.1f ? ppp : 1.0f;
    }

    inline bool WorldToScreen(void* camera, Vector3 world_pos, Vector2& screen_out)
    {
        if (!camera || !Detail::m_w2s_injected || !Detail::m_w2s_injected->methodPointer)
            return false;

        Vector3 ret{};
        reinterpret_cast<Detail::FnWorldToScreenInjected>(Detail::m_w2s_injected->methodPointer)(
            camera, &world_pos, 2 /*MonoOrStereoscopicEye.Mono*/, &ret, Detail::m_w2s_injected
        );

        if (ret.z <= 0.01f)
            return false;

        const float ppp = PixelsPerPoint();
        const float h = static_cast<float>(ScreenHeight());
        screen_out.x = ret.x / ppp;
        screen_out.y = (h - ret.y) / ppp;
        return true;
    }

    inline void* GetTransform(void* component)
    {
        if (!component || !Detail::m_get_transform || !Detail::m_get_transform->methodPointer)
            return nullptr;
        return reinterpret_cast<Detail::FnGetTransform>(Detail::m_get_transform->methodPointer)(component, Detail::m_get_transform);
    }

    inline void* GetGameObjectTransform(void* game_object)
    {
        if (!game_object || !Detail::m_go_get_transform || !Detail::m_go_get_transform->methodPointer)
            return nullptr;
        return reinterpret_cast<Detail::FnGetTransform>(Detail::m_go_get_transform->methodPointer)(game_object, Detail::m_go_get_transform);
    }

    inline void* GetComponent(void* component, Il2Cpp::Il2CppClass* target_klass)
    {
        if (!component || !target_klass || !Detail::m_get_component || !Detail::m_get_component->methodPointer)
            return nullptr;
        auto* type_obj = Il2Cpp::GetTypeObject(target_klass);
        if (!type_obj)
            return nullptr;
        return reinterpret_cast<Detail::FnGetComponent>(Detail::m_get_component->methodPointer)(component, type_obj, Detail::m_get_component);
    }

    inline Vector3 GetPosition(void* transform)
    {
        Vector3 pos{};
        if (!transform || !Detail::m_get_pos_injected || !Detail::m_get_pos_injected->methodPointer)
            return pos;
        reinterpret_cast<Detail::FnGetPositionInjected>(Detail::m_get_pos_injected->methodPointer)(transform, &pos, Detail::m_get_pos_injected);
        return pos;
    }

    inline void* FindObjectsOfType(Il2Cpp::Il2CppClass* klass)
    {
        if (!klass || !Detail::m_find_objects || !Detail::m_find_objects->methodPointer)
            return nullptr;
        auto* type_obj = Il2Cpp::GetTypeObject(klass);
        if (!type_obj)
            return nullptr;
        return reinterpret_cast<Detail::FnFindObjectsOfType>(Detail::m_find_objects->methodPointer)(type_obj, Detail::m_find_objects);
    }

    inline void* WhiteTexture()
    {
        if (!Detail::m_white_texture || !Detail::m_white_texture->methodPointer)
            return nullptr;
        return reinterpret_cast<Detail::FnWhiteTexture>(Detail::m_white_texture->methodPointer)(Detail::m_white_texture);
    }

    inline void* FindShader(const char* name)
    {
        if (!Detail::m_shader_find || !Detail::m_shader_find->methodPointer)
            return nullptr;
        auto* str = Il2Cpp::NewString(name);
        if (!str)
            return nullptr;
        return reinterpret_cast<Detail::FnShaderFind>(Detail::m_shader_find->methodPointer)(str, Detail::m_shader_find);
    }

    inline void* CreateMaterial(void* shader)
    {
        if (!shader || !Detail::c_material || !Detail::m_mat_ctor_shader || !Detail::m_mat_ctor_shader->methodPointer)
            return nullptr;
        void* mat = Il2Cpp::NewObject(Detail::c_material);
        if (!mat)
            return nullptr;
        reinterpret_cast<Detail::FnMaterialCtorShader>(Detail::m_mat_ctor_shader->methodPointer)(mat, shader, Detail::m_mat_ctor_shader);
        return mat;
    }

    inline void MaterialSetColor(void* material, const char* prop, Color col)
    {
        if (!material || !Detail::m_mat_set_color || !Detail::m_mat_set_color->methodPointer)
            return;
        auto* str = Il2Cpp::NewString(prop);
        if (!str)
            return;
        reinterpret_cast<Detail::FnMaterialSetColor>(Detail::m_mat_set_color->methodPointer)(material, str, col, Detail::m_mat_set_color);
    }

    inline void MaterialSetInt(void* material, const char* prop, int val)
    {
        if (!material || !Detail::m_mat_set_int || !Detail::m_mat_set_int->methodPointer)
            return;
        auto* str = Il2Cpp::NewString(prop);
        if (!str)
            return;
        reinterpret_cast<Detail::FnMaterialSetInt>(Detail::m_mat_set_int->methodPointer)(material, str, val, Detail::m_mat_set_int);
    }

    inline void* RendererGetMaterial(void* renderer)
    {
        if (!renderer || !Detail::m_renderer_get_mat || !Detail::m_renderer_get_mat->methodPointer)
            return nullptr;
        return reinterpret_cast<Detail::FnRendererGetMaterial>(Detail::m_renderer_get_mat->methodPointer)(renderer, Detail::m_renderer_get_mat);
    }

    inline void RendererSetMaterial(void* renderer, void* material)
    {
        if (!renderer || !material || !Detail::m_renderer_set_mat || !Detail::m_renderer_set_mat->methodPointer)
            return;
        reinterpret_cast<Detail::FnRendererSetMaterial>(Detail::m_renderer_set_mat->methodPointer)(renderer, material, Detail::m_renderer_set_mat);
    }

    inline void CameraSetFieldOfView(void* camera, float fov)
    {
        if (!camera || !Detail::m_camera_set_fov || !Detail::m_camera_set_fov->methodPointer)
            return;
        reinterpret_cast<Detail::FnCameraSetFov>(Detail::m_camera_set_fov->methodPointer)(camera, fov, Detail::m_camera_set_fov);
    }

    inline void SetTimeScale(float scale)
    {
        if (!Detail::m_time_set_scale || !Detail::m_time_set_scale->methodPointer)
            return;
        reinterpret_cast<Detail::FnTimeSetScale>(Detail::m_time_set_scale->methodPointer)(scale, Detail::m_time_set_scale);
    }

    inline void RenderSettingsSetFog(bool enabled)
    {
        if (!Detail::m_render_set_fog || !Detail::m_render_set_fog->methodPointer)
            return;
        reinterpret_cast<Detail::FnRenderSetFog>(Detail::m_render_set_fog->methodPointer)(enabled, Detail::m_render_set_fog);
    }

    inline void RenderSettingsSetAmbientIntensity(float intensity)
    {
        if (!Detail::m_render_set_ambient || !Detail::m_render_set_ambient->methodPointer)
            return;
        reinterpret_cast<Detail::FnRenderSetAmbient>(Detail::m_render_set_ambient->methodPointer)(intensity, Detail::m_render_set_ambient);
    }

    inline void SetPosition(void* transform, Vector3 pos)
    {
        if (!transform || !Detail::m_set_pos_injected || !Detail::m_set_pos_injected->methodPointer)
            return;
        reinterpret_cast<Detail::FnSetVector3Injected>(Detail::m_set_pos_injected->methodPointer)(transform, &pos, Detail::m_set_pos_injected);
    }

    inline void SetLocalScale(void* transform, Vector3 scale)
    {
        if (!transform || !Detail::m_set_scale_injected || !Detail::m_set_scale_injected->methodPointer)
            return;
        reinterpret_cast<Detail::FnSetVector3Injected>(Detail::m_set_scale_injected->methodPointer)(transform, &scale, Detail::m_set_scale_injected);
    }

    inline bool IsAlive(void* unity_obj)
    {
        if (!unity_obj)
            return false;
        if (!Detail::m_is_native_alive || !Detail::m_is_native_alive->methodPointer)
            return *reinterpret_cast<void**>(reinterpret_cast<std::uintptr_t>(unity_obj) + 0x10) != nullptr;
        return reinterpret_cast<Detail::FnIsNativeAlive>(Detail::m_is_native_alive->methodPointer)(unity_obj, Detail::m_is_native_alive);
    }

    inline void SetHideFlags(void* unity_obj, int flags)
    {
        if (!unity_obj || !Detail::m_set_hide_flags || !Detail::m_set_hide_flags->methodPointer)
            return;
        reinterpret_cast<Detail::FnSetHideFlags>(Detail::m_set_hide_flags->methodPointer)(unity_obj, flags, Detail::m_set_hide_flags);
    }

    inline int GetEventType()
    {
        if (!Detail::m_event_current || !Detail::m_event_current->methodPointer || !Detail::m_event_type || !Detail::m_event_type->methodPointer)
            return 7;
        void* evt = reinterpret_cast<Detail::FnEventCurrent>(Detail::m_event_current->methodPointer)(Detail::m_event_current);
        if (!evt)
            return -1;
        return reinterpret_cast<Detail::FnEventType>(Detail::m_event_type->methodPointer)(evt, Detail::m_event_type);
    }

    inline bool Linecast(Vector3 start, Vector3 end, int layer_mask)
    {
        if (!Detail::m_linecast || !Detail::m_linecast->methodPointer)
            return false;
        return reinterpret_cast<Detail::FnLinecast>(Detail::m_linecast->methodPointer)(start, end, layer_mask, Detail::m_linecast);
    }
}
