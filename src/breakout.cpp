#include "ball.h"
#include "graphics.h"
#include "paddle.h"
#include "state.h"
#include "assets.h"
#include "game.h"
#include "level.h"

#include "raylib.h"

void update(GameState &state)
{
    // TODO
    state.previous_state = state.current_state;
    state.play_lose_sound = false;
    state.play_win_sound = false;

    if (IsKeyPressed(KEY_ESCAPE)) {
        game_state = paused_state;
    }
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) {
        move_paddle(-paddle_speed);
    }
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) {
        move_paddle(paddle_speed);
    }
    move_ball(state);
    if (!is_ball_inside_level(state)) {
        load_level(state);
        state.play_lose_sound = true;
    } else if (current_level_blocks == 0) {
        load_level(state, 1);
        state.play_win_sound = true;
    }
}

void draw(const GameState &state, Assets &assets)
{
    // TODO

    draw_level(assets);
    draw_paddle(assets);
    draw_ball(state, assets);
    draw_ui(assets);
}

void play_sound(const GameState &state, Assets &assets)
{
    if (state.previous_state != state.current_state) {
        switch (state.current_state) {
        case State::VICTORY_STATE:
            // Play victory music
        case State::LEVEL_STATE:
            // Play level music
        case State::MAIN_MENU_STATE:
            // Play Main Menu music
        default:
            break;
        }
    }

    if (state.play_lose_sound) {
        PlaySound(assets.lose_sound);
    }
    if (state.play_win_sound) {
        PlaySound(assets.win_sound);
    }
}

int main()
{
    SetConfigFlags(FLAG_VSYNC_HINT);
    InitWindow(1280, 720, "Breakout");
    SetTargetFPS(60);

    InitAudioDevice();

    GameState state = {};
    Assets assets = Assets();

    load_level(state);

    while (!WindowShouldClose()) {
        BeginDrawing();

        update(state);
        play_sound(state, assets);
        draw(state, assets);

        EndDrawing();
    }
    CloseWindow();

    unload_level();
    assets.unload_assets();

    CloseAudioDevice();
    return 0;
}
