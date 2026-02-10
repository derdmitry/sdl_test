#pragma once

#include <cstdint>
#include <vector>

#include "math_types.h"

class TileMap {
public:
    enum class Tile : uint8_t {
        Empty = 0,
        Solid = 1,
        OneWay = 2
    };

    TileMap(int width, int height, int tileSize);

    int Width() const noexcept { return width; }
    int Height() const noexcept { return height; }
    int TileSize() const noexcept { return tileSize; }

    Tile GetTile(int x, int y) const;
    void SetTile(int x, int y, Tile value);

    bool IsSolid(int x, int y) const;
    bool IsOneWay(int x, int y) const;
    RectF TileRect(int x, int y) const;
    bool LoadCsv(const char* path);

private:
    int width = 0;
    int height = 0;
    int tileSize = 0;
    std::vector<Tile> tiles;
};
