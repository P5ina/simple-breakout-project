#include "graphics.h"

#include "level.h"
#include "paddle.h"
#include "assets.h"

#include "raylib.h"
#include "state.h"

#include <cmath>
#include <iostream>
#include <string>

struct Text {
    std::string str;
    Vector2 position = { 0.50f, 0.50f };
    float size = 32.0f;
    Color color = WHITE;
    float spacing = 4.0f;
    Font font;
};

constexpr float cell_scale = 0.6f;
constexpr float screen_scale_divisor = 700.0f;

constexpr size_t victory_ball_launch_degree_offset = 3;
constexpr size_t victory_balls_count = 360 / victory_ball_launch_degree_offset;
constexpr float victory_balls_speed = 7.0f;
constexpr float victory_balls_size = 3.0f;

Vector2 screen_size;
float screen_scale;
float cell_size;
Vector2 shift_to_center;

Vector2 victory_balls_pos[victory_balls_count];
Vector2 victory_balls_vel[victory_balls_count];

void draw_image(const Texture2D& image, const float x, const float y, const float width, const float height)
{
    const Rectangle source = { 0.0f, 0.0f, static_cast<float>(image.width), static_cast<float>(image.height) };
    const Rectangle destination = { x, y, width, height };
    DrawTexturePro(image, source, destination, { 0.0f, 0.0f }, 0.0f, WHITE);
}

void draw_image(const Texture2D& image, const float x, const float y, const float size)
{
    draw_image(image, x, y, size, size);
}

void draw_text(const Text& text)
{
    const auto [x, y] = MeasureTextEx(text.font, text.str.c_str(), text.size * screen_scale, text.spacing);
    const Vector2 pos = {
        screen_size.x * text.position.x - 0.5f * x,
        screen_size.y * text.position.y - 0.5f * y
    };
    DrawTextEx(text.font, text.str.c_str(), pos, y, text.spacing, text.color);
}

void derive_graphics_metrics()
{
    screen_size.x = static_cast<float>(GetScreenWidth());
    screen_size.y = static_cast<float>(GetScreenHeight());

    cell_size = std::min(screen_size.x / static_cast<float>(current_level.columns), screen_size.y / static_cast<float>(current_level.rows));
    screen_scale = std::min(screen_size.x, screen_size.y) / screen_scale_divisor;

    const float level_width = static_cast<float>(current_level.columns) * cell_size;
    const float level_height = static_cast<float>(current_level.rows) * cell_size;
    shift_to_center = {
        (screen_size.x - level_width) * 0.5f,
        (screen_size.y - level_height)
    };
}

void draw_menu(const Assets &assets)
{
    ClearBackground(BLACK);

    const Text game_title = {
        "Breakout",
        { 0.50f, 0.50f },
        200.0f,
        RED,
        4.0f,
        assets.menu_font
    };
    draw_text(game_title);

    const Text game_subtitle = {
        "Press Enter to Start",
        { 0.50f, 0.65f },
        32.0f,
        WHITE,
        4.0f,
        assets.menu_font
    };
    draw_text(game_subtitle);
}

void draw_ui(const Assets &assets)
{
    const Text level_counter = {
        "LEVEL " + std::to_string(current_level_index + 1) + " OUT OF " + std::to_string(level_count),
        { 0.5f, 0.0375f },
        48.0f,
        WHITE,
        4.0f,
        assets.menu_font
    };
    draw_text(level_counter);

    const Text boxes_remaining = {
        "BLOCKS " + std::to_string(current_level_blocks),
        { 0.5f, 0.9625f },
        48.0f,
        WHITE,
        4.0f,
        assets.menu_font
    };
    draw_text(boxes_remaining);
}

void draw_level(const Assets &assets)
{
    ClearBackground(BLACK);

    for (size_t row = 0; row < current_level.rows; ++row) {
        for (size_t column = 0; column < current_level.columns; ++column) {
            const char data = current_level.data[row * current_level.columns + column];
            const float texture_x_pos = shift_to_center.x + static_cast<float>(column) * cell_size;
            const float texture_y_pos = shift_to_center.y + static_cast<float>(row) * cell_size;

            switch (data) {
            case WALL:
                draw_image(assets.wall_texture, texture_x_pos, texture_y_pos, cell_size);
                break;
            case BLOCKS:
                draw_image(assets.block_texture, texture_x_pos, texture_y_pos, cell_size);
                break;
            default:;
            }
        }
    }
}

void draw_paddle(const Assets &assets)
{
    const float texture_x_pos = shift_to_center.x + paddle_pos.x * cell_size;
    const float texture_y_pos = shift_to_center.y + paddle_pos.y * cell_size;
    draw_image(assets.paddle_texture, texture_x_pos, texture_y_pos, paddle_size.x * cell_size, paddle_size.y * cell_size);
}

void draw_ball(const GameState &state, Assets &assets)
{
    const float dest_x = shift_to_center.x + state.ball_pos.x * cell_size;
    const float dest_y = shift_to_center.y + state.ball_pos.y * cell_size;

    assets.ball_sprite.elapsed_time += GetFrameTime();
    Sprite sprite = assets.ball_sprite;

    int frame_map[10] = {0, 1, 2, 3, 4, 5, 4, 3, 2, 1};
    int frame_index = static_cast<int>(sprite.elapsed_time / 0.1) % 10;
    std::cout << frame_index << std::endl;
    frame_index = frame_map[frame_index];

    Rectangle source = {
        .x = static_cast<float>(frame_index * sprite.frames.width / 6),
        .y = 0,
        .width = static_cast<float>(sprite.frames.width) / 6,
        .height = static_cast<float>(sprite.frames.height),
    };
    const Rectangle destination = {
        .x = dest_x,
        .y = dest_y,
        .width = cell_size,
        .height = cell_size,
    };

    DrawTexturePro(sprite.frames, source, destination, { 0, 0 }, 0.0f, WHITE);
}

void draw_pause_menu(const Assets &assets)
{
    ClearBackground(BLACK);

    const Text paused_title = {
        "Press Escape to Resume",
        { 0.50f, 0.50f },
        32.0f,
        WHITE,
        4.0f,
        assets.menu_font
    };
    draw_text(paused_title);
}

void init_victory_menu()
{
    for (size_t i = 0; i < victory_balls_count; ++i) {
        victory_balls_pos[i] = { screen_size.x / 2, screen_size.y / 2 };
        victory_balls_vel[i] = {
            std::cos(static_cast<float>(i * victory_ball_launch_degree_offset)) * victory_balls_speed,
            std::sin(static_cast<float>(i * victory_ball_launch_degree_offset)) * victory_balls_speed
        };
    }
}

void animate_victory_menu()
{
    for (size_t i = 0; i < victory_balls_count; ++i) {
        if (victory_balls_pos[i].x + victory_balls_vel[i].x > screen_size.x || victory_balls_pos[i].x + victory_balls_vel[i].x < 0) {
            victory_balls_vel[i].x *= -1.0f;
        }
        if (victory_balls_pos[i].y + victory_balls_vel[i].y > screen_size.y || victory_balls_pos[i].y + victory_balls_vel[i].y < 0) {
            victory_balls_vel[i].y *= -1.0f;
        }
        victory_balls_pos[i] = {
            victory_balls_pos[i].x + victory_balls_vel[i].x,
            victory_balls_pos[i].y + victory_balls_vel[i].y
        };
    }
}

void draw_victory_menu(const Assets &assets)
{
    animate_victory_menu();

    DrawRectangleV({ 0.0f, 0.0f }, { screen_size.x, screen_size.y }, { 0, 0, 0, 50 });

    for (const auto& [x, y] : victory_balls_pos) {
        DrawCircleV({ x, y }, victory_balls_size, WHITE);
    }

    const Text victory_title = {
        "Victory!",
        { 0.50f, 0.50f },
        100.0f,
        RED,
        4.0f,
        assets.menu_font
    };
    draw_text(victory_title);

    const Text victory_subtitle = {
        "Press Enter to Restart",
        { 0.50f, 0.65f },
        32.0f,
        WHITE,
        4.0f,
        assets.menu_font
    };
    draw_text(victory_subtitle);
}
