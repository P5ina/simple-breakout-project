#ifndef SPRITE_H
#define SPRITE_H

#include "raylib.h"

#include <string>

struct Sprite {
    double elapsed_time = 0;
    Texture2D frames;
};

#endif // SPRITE_H
