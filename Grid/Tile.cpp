#include "Tile.hpp"
#include "../Entities/Plants/Plant.hpp" // The compiler reads the full Plant size right here

// FIX: Both constructor and destructor safely anchored inside the .cpp file
Tile::Tile() = default; 
Tile::~Tile() = default; 

void Tile::Initialize(int row, int col, Vector3 worldPos, float size, float thickness) {
    m_row = row;
    m_col = col;
    m_worldPos = worldPos;

    float halfSize = size / 2.0f;
    m_bounds.min = Vector3{ worldPos.x - halfSize, worldPos.y - thickness, worldPos.z - halfSize };
    m_bounds.max = Vector3{ worldPos.x + halfSize, worldPos.y, worldPos.z + halfSize };
}

void Tile::PlacePlant(std::unique_ptr<Plant> plant) {
    m_plant = std::move(plant); 
    m_isOccupied = (m_plant != nullptr);
}

void Tile::RemovePlant() {
    m_plant.reset(); 
    m_isOccupied = false;
}