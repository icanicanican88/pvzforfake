#pragma once
#include <raylib.h>

class UIElement {
public:
    virtual ~UIElement() = default;
    virtual void Update(float deltaTime) = 0;
    virtual void Draw() const = 0;
};