//
// Created by zhenya on 10.02.2026.
//

#include "RigidBody.h"

#include "GameObject.h"
#include "config.h"
void RigidBody::update(float dt, const TileMap& map) {
    if (!obj) return;
    velY += gravity * dt;
    float oldX = static_cast<float>(obj->x);
    float oldY = static_cast<float>(obj->y);
    float newX = oldX + (velX * dt);
    float newY = oldY + (velY * dt);

    if (velX != 0.0f) {
        float resolvedX = newX;
        int tileSize = map.TileSize();
        int minY = static_cast<int>(oldY) / tileSize;
        int maxY = static_cast<int>(oldY + obj->height - 1) / tileSize;
        if (velX > 0.0f) {
            int maxX = static_cast<int>(resolvedX + obj->width - 1) / tileSize;
            int minX = static_cast<int>(oldX + obj->width - 1) / tileSize;
            for (int tx = minX; tx <= maxX; ++tx) {
                for (int ty = minY; ty <= maxY; ++ty) {
                    if (!map.IsSolid(tx, ty)) {
                        continue;
                    }
                    RectF tile = map.TileRect(tx, ty);
                    if ((oldX + obj->width) <= tile.x && (resolvedX + obj->width) >= tile.x) {
                        resolvedX = tile.x - obj->width;
                        velX = 0.0f;
                        break;
                    }
                }
                if (velX == 0.0f) {
                    break;
                }
            }
        } else if (velX < 0.0f) {
            int minX = static_cast<int>(resolvedX) / tileSize;
            int maxX = static_cast<int>(oldX) / tileSize;
            for (int tx = maxX; tx >= minX; --tx) {
                for (int ty = minY; ty <= maxY; ++ty) {
                    if (!map.IsSolid(tx, ty)) {
                        continue;
                    }
                    RectF tile = map.TileRect(tx, ty);
                    if (oldX >= (tile.x + tile.w) && resolvedX <= (tile.x + tile.w)) {
                        resolvedX = tile.x + tile.w;
                        velX = 0.0f;
                        break;
                    }
                }
                if (velX == 0.0f) {
                    break;
                }
            }
        }
        newX = resolvedX;
    }

    if (velY != 0.0f) {
        float resolvedY = newY;
        int tileSize = map.TileSize();
        int minX = static_cast<int>(newX) / tileSize;
        int maxX = static_cast<int>(newX + obj->width - 1) / tileSize;
        if (velY > 0.0f) {
            int maxY = static_cast<int>(resolvedY + obj->height - 1) / tileSize;
            int minY = static_cast<int>(oldY + obj->height - 1) / tileSize;
            for (int ty = minY; ty <= maxY; ++ty) {
                for (int tx = minX; tx <= maxX; ++tx) {
                    TileMap::Tile tileType = map.GetTile(tx, ty);
                    if (tileType == TileMap::Tile::Empty) {
                        continue;
                    }
                    RectF tile = map.TileRect(tx, ty);
                    bool wasAbove = (oldY + obj->height) <= tile.y;
                    bool nowBelowTop = (resolvedY + obj->height) >= tile.y;
                    if (wasAbove && nowBelowTop) {
                        if (tileType == TileMap::Tile::Solid || tileType == TileMap::Tile::OneWay) {
                            resolvedY = tile.y - obj->height;
                            velY = 0.0f;
                            break;
                        }
                    }
                }
                if (velY == 0.0f) {
                    break;
                }
            }
        } else if (velY < 0.0f) {
            int minY = static_cast<int>(resolvedY) / tileSize;
            int maxY = static_cast<int>(oldY) / tileSize;
            for (int ty = maxY; ty >= minY; --ty) {
                for (int tx = minX; tx <= maxX; ++tx) {
                    if (!map.IsSolid(tx, ty)) {
                        continue;
                    }
                    RectF tile = map.TileRect(tx, ty);
                    bool wasBelow = oldY >= (tile.y + tile.h);
                    bool nowAboveBottom = resolvedY <= (tile.y + tile.h);
                    if (wasBelow && nowAboveBottom) {
                        resolvedY = tile.y + tile.h;
                        velY = 0.0f;
                        break;
                    }
                }
                if (velY == 0.0f) {
                    break;
                }
            }
        }
        newY = resolvedY;
    }

    obj->x = static_cast<int>(newX);
    obj->y = static_cast<int>(newY);
}
