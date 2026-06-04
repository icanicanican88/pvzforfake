#pragma once
#include "UIElement.hpp"
#include <functional>
#include <string>

class Button : public UIElement {
public:
    Button(Rectangle bounds, std::string text, std::function<void()> onClick);

    void Update(float deltaTime) override;
    void Draw() const override;

private:
    Rectangle m_bounds;
    std::string m_text;
    std::function<void()> m_onClick;
    bool m_isHovered{false};
    float m_hoverTime{0.0f}; // For math-based breathing animation
};