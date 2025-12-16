#ifndef BALL_H
#define BALL_H

#include "raylib.h"
#include "state.h"

inline constexpr float ball_launch_vel_mag = 0.15f;
inline constexpr float ball_launch_angle_degrees = 49.6f;
inline constexpr Vector2 ball_size = { 1.0f, 1.0f };

void spawn_ball(GameState &game_state_state);
void move_ball(GameState &game_state_state);
bool is_ball_inside_level(GameState &game_state_state);

#endif // BALL_H
