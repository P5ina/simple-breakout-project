#ifndef ASSETS_H
#define ASSETS_H

#include "raylib.h"

#include "sprite.h"

struct Assets {
    Font menu_font{};

    Texture2D wall_texture{};
    Texture2D void_texture{};
    Texture2D paddle_texture{};
    Texture2D block_texture{};

    Sprite ball_sprite;

    Sound win_sound{};
    Sound lose_sound{};
    Sound main_menu_music{};

    Assets();

    void unload_assets() const;
};

#endif // ASSETS_H
