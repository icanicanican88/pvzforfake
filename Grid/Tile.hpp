#pragma once
#include <raylib.h>
#include <memory>

class Plant;

class Tile {
public:
    // FIX: Remove "= default;" from here. Just declare it.
    Tile(); 
    ~Tile(); 

    void Initialize(int row, int col, Vector3 worldPos, float size, float thickness);

    [[nodiscard]] int GetRow() const { return m_row; }
    [[nodiscard]] int GetCol() const { return m_col; }
    [[nodiscard]] Vector3 GetWorldPosition() const { return m_worldPos; }
    [[nodiscard]] BoundingBox GetBoundingBox() const { return m_bounds; }
    
    [[nodiscard]] bool IsOccupied() const { return m_isOccupied; }

    void PlacePlant(std::unique_ptr<Plant> plant);
    [[nodiscard]] Plant* GetPlant() const { return m_plant.get(); }
    void RemovePlant();

private:
    int m_row{0};
    int m_col{0};
    Vector3 m_worldPos{};
    BoundingBox m_bounds{};

    bool m_isOccupied{false};
    std::unique_ptr<Plant> m_plant{nullptr}; 
};