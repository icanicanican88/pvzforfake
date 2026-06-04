#pragma once
#include "../Grid/GridSystem.hpp"
#include "../Core/Constants.hpp"

namespace ProceduralRenderer {
    // Lawn rendering functions
    void DrawLawn(const GridSystem& grid, const Tile* hoveredTile);

    // Concrete plant rendering functions (useful for real instances later)
    void DrawPeashooter(Vector3 pos, float animTime, bool isGhost);
    void DrawSunflower(Vector3 pos, float animTime, bool isGhost);

    // FIX: Expose the ghost preview function to the rest of the application
    void DrawPlantGhost(GameConfig::PlantType type, Vector3 pos);
}