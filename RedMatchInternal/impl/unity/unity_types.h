#pragma once

namespace UnityEngine
{
    struct Vector2
    {
        float x;
        float y;
    };

    struct Vector3
    {
        float x;
        float y;
        float z;
    };

    struct Rect
    {
        float x;
        float y;
        float width;
        float height;
    };

    struct Color
    {
        float r;
        float g;
        float b;
        float a;
    };

    enum class CursorLockMode : int
    {
        None = 0,
        Locked = 1,
        Confined = 2
    };
}
