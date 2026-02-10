//
// Created by zhenya on 06.02.2026.
//

#ifndef SDL_TEST_GAMEOBJECT_H
#define SDL_TEST_GAMEOBJECT_H
#include <cstdint>
#include <memory>
#include <vector>

#include "config.h"
#include "RigidBody.h"
#include "math_types.h"
#include "tilemap.h"
#include "SDL3/SDL_render.h"


class GameObject {
private:
    int D;
    bool moving = false;

public:
    int x;
    int y;
    int height;
    int width;
    std::unique_ptr<RigidBody> rb;

    GameObject(int x, int y) : x(x), y(y), width(GameConfig::tile_size), height(GameConfig::tile_size), D(10) {
        rb = std::make_unique<RigidBody>(this, GameConfig::gravity);
    };

    void update(float dt, const TileMap& map);

    void draw(SDL_Renderer *renderer);

    void jump(float power= 400.f);
};


#endif //SDL_TEST_GAMEOBJECT_H
