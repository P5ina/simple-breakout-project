#include "assets.h"

#include "raylib.h"

 Assets::Assets()
{
     menu_font = LoadFontEx(ASSETS_PATH"fonts/ARCADECLASSIC.TTF", 256, nullptr, 0);

     wall_texture = LoadTexture(ASSETS_PATH"images/wall.png");
     void_texture = LoadTexture(ASSETS_PATH"images/void.png");
     block_texture = LoadTexture(ASSETS_PATH"images/block.png");
     paddle_texture = LoadTexture(ASSETS_PATH"images/paddle.png");
     ball_sprite = { .elapsed_time = 0.0, .frames = LoadTexture(ASSETS_PATH"images/ball/new_ball.png") };

     win_sound = LoadSound(ASSETS_PATH"sounds/win.wav");
     lose_sound = LoadSound(ASSETS_PATH"sounds/lose.wav");
     // main_menu_music = LoadSound(ASSETS_PATH"sound/main_menu_music");
}

void Assets::unload_assets() const
{
     UnloadFont(menu_font);

     UnloadTexture(wall_texture);
     UnloadTexture(void_texture);
     UnloadTexture(block_texture);
     UnloadTexture(paddle_texture);
     UnloadTexture(ball_sprite.frames);

     UnloadSound(win_sound);
     UnloadSound(lose_sound);
     // UnloadSound(main_menu_music);
}
