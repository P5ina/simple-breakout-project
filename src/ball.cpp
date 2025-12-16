#include "ball.h"
#include "assets.h"
#include "paddle.h"
#include "level.h"
#include "state.h"

#include "raylib.h"

#include <cmath>
#include <numbers>

void spawn_ball(GameState &game_state_state)
{
    for (int column = 0; column < current_level.columns; column++) {
        for (int row = 0; row < current_level.rows; row++) {
            if (get_level_cell(row, column) == BALL) {
                set_level_cell(row, column, VOID);
                game_state_state.ball_pos = { static_cast<float>(column), static_cast<float>(row) };
                constexpr float ball_launch_angle_radians = ball_launch_angle_degrees * (std::numbers::pi_v<float> / 180.0f);
                game_state_state.ball_vel.y = -ball_launch_vel_mag * std::sin(ball_launch_angle_radians);
                game_state_state.ball_vel.x = (rand() % 2 == 0) ? ball_launch_vel_mag * std::cos(ball_launch_angle_radians) : -ball_launch_vel_mag * std::cos(ball_launch_angle_radians);
                goto outer_loop_end;
            }
        }
    }
outer_loop_end:;
}

void move_ball(GameState &game_state_state)
{
    Vector2 next_ball_pos = {
        game_state_state.ball_pos.x + game_state_state.ball_vel.x,
        game_state_state.ball_pos.y + game_state_state.ball_vel.y
    };

    if (is_colliding_with_level_cell(next_ball_pos, ball_size, WALL)) {
        if (is_colliding_with_level_cell({ next_ball_pos.x, game_state_state.ball_pos.y }, ball_size, WALL)) {
            game_state_state.ball_vel.x = -game_state_state.ball_vel.x;
            next_ball_pos.x = std::round(next_ball_pos.x);
        }
        if (is_colliding_with_level_cell({ game_state_state.ball_pos.x, next_ball_pos.y }, ball_size, WALL)) {
            game_state_state.ball_vel.y = -game_state_state.ball_vel.y;
            next_ball_pos.y = std::round(next_ball_pos.y);
        }
    } else if (is_colliding_with_level_cell(next_ball_pos, ball_size, BLOCKS)) {
        char& temp = get_colliding_level_cell(next_ball_pos, ball_size, BLOCKS);

        if (is_colliding_with_level_cell({ next_ball_pos.x, game_state_state.ball_pos.y }, ball_size, BLOCKS)) {
            game_state_state.ball_vel.x = -game_state_state.ball_vel.x;
            next_ball_pos.x = std::round(next_ball_pos.x);
        }
        if (is_colliding_with_level_cell({ game_state_state.ball_pos.x, next_ball_pos.y }, ball_size, BLOCKS)) {
            game_state_state.ball_vel.y = -game_state_state.ball_vel.y;
            next_ball_pos.y = std::round(next_ball_pos.y);
        }

        temp = VOID;
        --current_level_blocks;
    } else if (is_colliding_with_paddle(next_ball_pos, ball_size)) {
        game_state_state.ball_vel.y = -std::abs(game_state_state.ball_vel.y);
    }

    game_state_state.ball_pos = next_ball_pos;
}

bool is_ball_inside_level(GameState &game_state_state)
{
    return is_inside_level(static_cast<int>(game_state_state.ball_pos.y), static_cast<int>(game_state_state.ball_pos.x));
}
