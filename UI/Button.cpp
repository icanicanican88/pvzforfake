#include "Button.hpp"
#include "../Rendering/AnimationMath.hpp"

Button::Button(Rectangle bounds, std::string text, std::function<void()> onClick)
    : m_bounds(bounds), m_text(std::move(text)), m_onClick(std::move(onClick)) {}

void Button::Update(float deltaTime) {
    Vector2 mousePos = GetMousePosition();
    m_isHovered = CheckCollisionPointRec(mousePos, m_bounds);

    if (m_isHovered) {
        m_hoverTime += deltaTime;
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && m_onClick) {
            m_onClick();
        }
    } else {
        m_hoverTime = 0.0f;
    }
}

void Button::Draw() const {
    float offset = m_isHovered ? AnimationMath::SineWave(m_hoverTime, 10.0f, 3.0f) : 0.0f;
    Rectangle drawBounds = { m_bounds.x - offset, m_bounds.y - offset, m_bounds.width + (offset*2), m_bounds.height + (offset*2) };

    Color bgColor = m_isHovered ? Color{50, 150, 50, 255} : Color{30, 100, 30, 255};
    Color borderColor = m_isHovered ? GREEN : DARKGREEN;

    DrawRectangleRounded(drawBounds, 0.2f, 10, bgColor);
    
    // FIX: Removed the 3.0f float argument here
    DrawRectangleRoundedLines(drawBounds, 0.2f, 10, borderColor);

    int fontSize = 20;
    int textWidth = MeasureText(m_text.c_str(), fontSize);
    DrawText(m_text.c_str(), 
             drawBounds.x + (drawBounds.width / 2) - (textWidth / 2), 
             drawBounds.y + (drawBounds.height / 2) - (fontSize / 2), 
             fontSize, RAYWHITE);
}