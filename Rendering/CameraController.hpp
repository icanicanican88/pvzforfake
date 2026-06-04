#pragma once
#include <raylib.h>

class CameraController {
public:
    // Remove the custom constructor body to prevent early initialization
    CameraController() = default; 
    ~CameraController() = default;

    void Initialize();
    void Begin3D() const;
    void End3D() const;

    [[nodiscard]] const Camera3D& GetRawCamera() const { return m_camera; }
    [[nodiscard]] Ray GetMouseRay(Vector2 mousePosition) const;

private:
    Camera3D m_camera{};
};