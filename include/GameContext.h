#pragma once

#include "assetManager.h"
#include "renderer.h"
#include <list>

class Enemy;
class World;

struct GameContext
{

    AssetManager& assets;
    Renderer& window;
    std::list<Enemy>& enemies;
    World& world;

    bool boss_spawned = false;
    
};





