#pragma once

struct GameConfig {
    static constexpr float fixed_dt = 1.0f / 60.0f;
    static constexpr float max_frame_dt = 0.25f;
    static constexpr float gravity = 600.0f;
    static constexpr float jump_power = 1000.0f;
    static constexpr float move_speed = 300.0f;
    static constexpr int tile_size = 32;
    static constexpr int window_width = 800;
    static constexpr int window_height = 600;
};
