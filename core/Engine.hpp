#pragma once
#include "Game.hpp"

class Engine {
public:
    Engine() = default;
    ~Engine() = default;

    void Initialize();
    void Run();
    void Shutdown();

private:
    Game m_game;
};