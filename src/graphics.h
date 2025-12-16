#ifndef GRAPHICS_H
#define GRAPHICS_H
#include "assets.h"
#include "state.h"

void derive_graphics_metrics();

void draw_menu(const Assets &assets);
void draw_ui(const Assets &assets);
void draw_level(const Assets &assets);
void draw_paddle(const Assets &assets);
void draw_ball(const GameState &state, Assets &assets);
void draw_pause_menu(const Assets &assets);
void init_victory_menu();
void draw_victory_menu();

#endif // GRAPHICS_H
