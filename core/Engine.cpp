#include "Engine.hpp"
#include "Constants.hpp"
#include <raylib.h>

void Engine::Initialize() {
    InitWindow(
        GameConfig::Screen::WIDTH, 
        GameConfig::Screen::HEIGHT, 
        GameConfig::Screen::TITLE.data()
    );
    
    SetTargetFPS(120);
    
    m_game.Initialize();
}

void Engine::Run() {
    while (!WindowShouldClose()) {
        // 1. Calculate Delta Time
        float deltaTime = GetFrameTime();

        // 2. Update Game State
        m_game.Update(deltaTime);

        // 3. Render Graphics
        BeginDrawing();
        ClearBackground(DARKGRAY);
        
        m_game.Draw();
        
        EndDrawing();
    }
}

void Engine::Shutdown() {
    m_game.Shutdown();
    CloseWindow();
}