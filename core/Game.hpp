#pragma once
#include "../Rendering/CameraController.hpp"
#include "../Grid/GridSystem.hpp"

class Game {
public:
    Game() = default;
    ~Game() = default;

    void Initialize();
    void Update(float deltaTime);
    void Draw();
    void Shutdown();

private:
    CameraController m_camera;
    GridSystem m_grid;
    Tile* m_hoveredTile{nullptr};
};