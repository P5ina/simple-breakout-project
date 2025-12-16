//
// Created by Timur Turatbekov on 01.12.2025.
//

#ifndef STATE_H
#define STATE_H
#include "raylib.h"

enum class State {
    MAIN_MENU_STATE,
    LEVEL_STATE,
    VICTORY_STATE,
};

struct GameState {
    Vector2 ball_pos;
    Vector2 ball_vel;

    bool play_win_sound;
    bool play_lose_sound;

    State current_state;
    State previous_state;
};

#endif //STATE_H
