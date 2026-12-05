#pragma once

#include "dependencies/win/winapi.h"

namespace Il2Cpp
{
    struct Il2CppDomain;
    struct Il2CppAssembly;
    struct Il2CppImage;
    struct Il2CppClass;
    struct Il2CppType;
    struct Il2CppObject;
    struct Il2CppString;
    struct FieldInfo;

    using Il2CppMethodPointer = void(*)();

    struct MethodInfo
    {
        Il2CppMethodPointer methodPointer;
        void* invoker_method;
        const char* name;
        Il2CppClass* klass;
        const Il2CppType* return_type;
        const void* parameters;
        const void* rgctx_or_def;
        const void* generic_data;
        std::uint32_t token;
        std::uint16_t flags;
        std::uint16_t iflags;
        std::uint16_t slot;
        std::uint8_t parameters_count;
        std::uint8_t bitflags;
    };

    struct Il2CppArrayHeader
    {
        void* klass;
        void* monitor;
        void* bounds;
        std::size_t max_length;
    };

    namespace Detail
    {
        using FnDomainGet = Il2CppDomain* (*)();
        using FnDomainGetAssemblies = const Il2CppAssembly** (*)(const Il2CppDomain* domain, std::size_t* size);
        using FnAssemblyGetImage = const Il2CppImage* (*)(const Il2CppAssembly* assembly);
        using FnImageGetName = const char* (*)(const Il2CppImage* image);
        using FnClassFromName = Il2CppClass* (*)(const Il2CppImage* image, const char* namespaze, const char* name);
        using FnClassGetMethodFromName = const MethodInfo* (*)(Il2CppClass* klass, const char* name, int argsCount);
        using FnClassGetMethods = const MethodInfo* (*)(Il2CppClass* klass, void** iter);
        using FnClassGetType = const Il2CppType* (*)(Il2CppClass* klass);
        using FnClassGetFieldFromName = FieldInfo* (*)(Il2CppClass* klass, const char* name);
        using FnFieldStaticGetValue = void (*)(FieldInfo* field, void* value);
        using FnTypeGetObject = Il2CppObject* (*)(const Il2CppType* type);
        using FnMethodGetParam = const Il2CppType* (*)(const MethodInfo* method, std::uint32_t index);
        using FnTypeGetName = char* (*)(const Il2CppType* type);
        using FnObjectNew = Il2CppObject* (*)(Il2CppClass* klass);
        using FnStringNew = Il2CppString* (*)(const char* str);
        using FnFree = void (*)(void* ptr);

        inline HMODULE g_game_assembly = nullptr;
        inline FnDomainGet p_domain_get = nullptr;
        inline FnDomainGetAssemblies p_domain_get_assemblies = nullptr;
        inline FnAssemblyGetImage p_assembly_get_image = nullptr;
        inline FnImageGetName p_image_get_name = nullptr;
        inline FnClassFromName p_class_from_name = nullptr;
        inline FnClassGetMethodFromName p_class_get_method_from_name = nullptr;
        inline FnClassGetMethods p_class_get_methods = nullptr;
        inline FnClassGetType p_class_get_type = nullptr;
        inline FnClassGetFieldFromName p_class_get_field_from_name = nullptr;
        inline FnFieldStaticGetValue p_field_static_get_value = nullptr;
        inline FnTypeGetObject p_type_get_object = nullptr;
        inline FnMethodGetParam p_method_get_param = nullptr;
        inline FnTypeGetName p_type_get_name = nullptr;
        inline FnObjectNew p_object_new = nullptr;
        inline FnStringNew p_string_new = nullptr;
        inline FnFree p_free = nullptr;
    }

    inline bool Initialize()
    {
        Detail::g_game_assembly = GetModuleHandleW(L"GameAssembly.dll");
        if (!Detail::g_game_assembly)
            return false;

        auto resolve = [](const char* name) -> FARPROC {
            return GetProcAddress(Detail::g_game_assembly, name);
        };

        Detail::p_domain_get = reinterpret_cast<Detail::FnDomainGet>(resolve("il2cpp_domain_get"));
        Detail::p_domain_get_assemblies = reinterpret_cast<Detail::FnDomainGetAssemblies>(resolve("il2cpp_domain_get_assemblies"));
        Detail::p_assembly_get_image = reinterpret_cast<Detail::FnAssemblyGetImage>(resolve("il2cpp_assembly_get_image"));
        Detail::p_image_get_name = reinterpret_cast<Detail::FnImageGetName>(resolve("il2cpp_image_get_name"));
        Detail::p_class_from_name = reinterpret_cast<Detail::FnClassFromName>(resolve("il2cpp_class_from_name"));
        Detail::p_class_get_method_from_name = reinterpret_cast<Detail::FnClassGetMethodFromName>(resolve("il2cpp_class_get_method_from_name"));
        Detail::p_class_get_methods = reinterpret_cast<Detail::FnClassGetMethods>(resolve("il2cpp_class_get_methods"));
        Detail::p_class_get_type = reinterpret_cast<Detail::FnClassGetType>(resolve("il2cpp_class_get_type"));
        Detail::p_class_get_field_from_name = reinterpret_cast<Detail::FnClassGetFieldFromName>(resolve("il2cpp_class_get_field_from_name"));
        Detail::p_field_static_get_value = reinterpret_cast<Detail::FnFieldStaticGetValue>(resolve("il2cpp_field_static_get_value"));
        Detail::p_type_get_object = reinterpret_cast<Detail::FnTypeGetObject>(resolve("il2cpp_type_get_object"));
        Detail::p_method_get_param = reinterpret_cast<Detail::FnMethodGetParam>(resolve("il2cpp_method_get_param"));
        Detail::p_type_get_name = reinterpret_cast<Detail::FnTypeGetName>(resolve("il2cpp_type_get_name"));
        Detail::p_object_new = reinterpret_cast<Detail::FnObjectNew>(resolve("il2cpp_object_new"));
        Detail::p_string_new = reinterpret_cast<Detail::FnStringNew>(resolve("il2cpp_string_new"));
        Detail::p_free = reinterpret_cast<Detail::FnFree>(resolve("il2cpp_free"));

        return Detail::p_domain_get &&
               Detail::p_domain_get_assemblies &&
               Detail::p_assembly_get_image &&
               Detail::p_image_get_name &&
               Detail::p_class_from_name &&
               Detail::p_class_get_method_from_name &&
               Detail::p_string_new;
    }

    inline const Il2CppImage* GetImage(const char* image_name)
    {
        if (!Detail::p_domain_get)
            return nullptr;

        Il2CppDomain* domain = Detail::p_domain_get();
        if (!domain)
            return nullptr;

        std::size_t count = 0;
        const Il2CppAssembly** assemblies = Detail::p_domain_get_assemblies(domain, &count);
        if (!assemblies)
            return nullptr;

        for (std::size_t i = 0; i < count; ++i)
        {
            const Il2CppImage* img = Detail::p_assembly_get_image(assemblies[i]);
            if (!img)
                continue;

            const char* name = Detail::p_image_get_name(img);
            if (name && std::strcmp(name, image_name) == 0)
                return img;
        }

        return nullptr;
    }

    inline Il2CppClass* GetClass(const char* image_name, const char* namespaze, const char* class_name)
    {
        const Il2CppImage* img = GetImage(image_name);
        if (!img)
            return nullptr;

        return Detail::p_class_from_name(img, namespaze, class_name);
    }

    inline const MethodInfo* GetMethod(Il2CppClass* klass, const char* method_name, int arg_count)
    {
        if (!klass || !Detail::p_class_get_method_from_name)
            return nullptr;

        return Detail::p_class_get_method_from_name(klass, method_name, arg_count);
    }

    inline const MethodInfo* GetMethodWithParamType(Il2CppClass* klass, const char* method_name, int arg_count, int param_index, const char* param_type_substr)
    {
        if (!klass || !Detail::p_class_get_methods || !Detail::p_method_get_param || !Detail::p_type_get_name)
            return GetMethod(klass, method_name, arg_count);

        void* iter = nullptr;
        while (const MethodInfo* m = Detail::p_class_get_methods(klass, &iter))
        {
            if (!m->name || std::strcmp(m->name, method_name) != 0)
                continue;
            if (m->parameters_count != arg_count)
                continue;

            const Il2CppType* ptype = Detail::p_method_get_param(m, static_cast<std::uint32_t>(param_index));
            if (!ptype)
                continue;

            char* type_name = Detail::p_type_get_name(ptype);
            bool match = (type_name && std::strstr(type_name, param_type_substr) != nullptr);
            if (type_name && Detail::p_free)
                Detail::p_free(type_name);

            if (match)
                return m;
        }

        return nullptr;
    }

    inline Il2CppObject* GetTypeObject(Il2CppClass* klass)
    {
        if (!klass || !Detail::p_class_get_type || !Detail::p_type_get_object)
            return nullptr;

        const Il2CppType* type = Detail::p_class_get_type(klass);
        return type ? Detail::p_type_get_object(type) : nullptr;
    }

    template <typename T>
    inline T GetStaticField(Il2CppClass* klass, const char* field_name)
    {
        T out{};
        if (!klass || !Detail::p_class_get_field_from_name || !Detail::p_field_static_get_value)
            return out;

        FieldInfo* field = Detail::p_class_get_field_from_name(klass, field_name);
        if (field)
            Detail::p_field_static_get_value(field, &out);
        return out;
    }

    inline Il2CppObject* NewObject(Il2CppClass* klass)
    {
        if (!klass || !Detail::p_object_new)
            return nullptr;

        return Detail::p_object_new(klass);
    }

    inline Il2CppString* NewString(const char* text)
    {
        if (!Detail::p_string_new || !text)
            return nullptr;

        return Detail::p_string_new(text);
    }

    inline std::size_t ArrayLength(const void* arr)
    {
        if (!arr)
            return 0;
        return reinterpret_cast<const Il2CppArrayHeader*>(arr)->max_length;
    }

    template <typename T = void*>
    inline T ArrayItem(const void* arr, std::size_t index)
    {
        const auto* items = reinterpret_cast<const T*>(reinterpret_cast<const std::uint8_t*>(arr) + sizeof(Il2CppArrayHeader));
        return items[index];
    }
}
