#ifndef RECT_H
#define RECT_H

#include "Vec2.h"

class Rect
{
public:
    Rect(float x = 0.0f, float y = 0.0f, float w = 0.0f, float h = 0.0f)
        : x(x), y(y), w(w), h(h) {}

    Vec2 Center() const {
        return Vec2(x + w / 2.0f, y + h / 2.0f);
    }

    void SetCenter(const Vec2& center) {
        x = center.x - w / 2.0f;
        y = center.y - h / 2.0f;
    }

    float x = 0, y = 0, w = 0, h = 0;
};

#endif
