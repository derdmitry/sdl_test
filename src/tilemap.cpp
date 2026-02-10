#include "tilemap.h"

#include <cstdlib>
#include <fstream>
#include <string>

TileMap::TileMap(int width, int height, int tileSize)
    : width(width), height(height), tileSize(tileSize), tiles(width * height, Tile::Empty) {}

TileMap::Tile TileMap::GetTile(int x, int y) const {
    if (x < 0 || y < 0 || x >= width || y >= height) {
        return Tile::Empty;
    }
    return tiles[static_cast<size_t>(y * width + x)];
}

void TileMap::SetTile(int x, int y, Tile value) {
    if (x < 0 || y < 0 || x >= width || y >= height) {
        return;
    }
    tiles[static_cast<size_t>(y * width + x)] = value;
}

bool TileMap::IsSolid(int x, int y) const {
    return GetTile(x, y) == Tile::Solid;
}

bool TileMap::IsOneWay(int x, int y) const {
    return GetTile(x, y) == Tile::OneWay;
}

RectF TileMap::TileRect(int x, int y) const {
    return RectF{
        static_cast<float>(x * tileSize),
        static_cast<float>(y * tileSize),
        static_cast<float>(tileSize),
        static_cast<float>(tileSize),
        false
    };
}

bool TileMap::LoadCsv(const char* path) {
    std::ifstream in(path);
    if (!in.is_open()) {
        return false;
    }

    std::vector<Tile> loaded;
    loaded.reserve(static_cast<size_t>(width * height));

    std::string line;
    int row = 0;
    while (std::getline(in, line) && row < height) {
        int col = 0;
        size_t start = 0;
        while (start <= line.size() && col < width) {
            size_t end = line.find(',', start);
            if (end == std::string::npos) {
                end = line.size();
            }
            std::string token = line.substr(start, end - start);
            int value = static_cast<int>(std::strtol(token.c_str(), nullptr, 10));
            Tile tile = Tile::Empty;
            if (value == 1) {
                tile = Tile::Solid;
            } else if (value == 2) {
                tile = Tile::OneWay;
            }
            loaded.push_back(tile);
            col++;
            start = end + 1;
        }
        while (col < width) {
            loaded.push_back(Tile::Empty);
            col++;
        }
        row++;
    }
    while (row < height) {
        for (int col = 0; col < width; ++col) {
            loaded.push_back(Tile::Empty);
        }
        row++;
    }

    if (static_cast<int>(loaded.size()) != width * height) {
        return false;
    }
    tiles = std::move(loaded);
    return true;
}
