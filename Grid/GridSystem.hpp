#pragma once
#include "Tile.hpp"
#include "../Rendering/CameraController.hpp"
#include <array>
#include "../Core/Constants.hpp"

class GridSystem {
public:
    GridSystem() = default;
    ~GridSystem() = default;

    void Initialize();

    // Returns a pointer to the hovered tile, or nullptr if the mouse is out of bounds
    [[nodiscard]] Tile* GetTileFromMouse(Vector2 mousePos, const CameraController& camera);

    // Iteration access for the renderer
    [[nodiscard]] const std::array<std::array<Tile, GameConfig::Grid::COLS>, GameConfig::Grid::ROWS>& GetTiles() const { return m_tiles; }

private:
    std::array<std::array<Tile, GameConfig::Grid::COLS>, GameConfig::Grid::ROWS> m_tiles;
};