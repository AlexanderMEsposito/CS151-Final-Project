#pragma once

#include "assetManager.h"
#include "renderer.h"
#include <list>

class Enemy;

struct GameContext
{

    AssetManager& assets;
    Renderer& window;
    std::list<Enemy>& enemies;

    bool boss_spawned = false;
    
};





