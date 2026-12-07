#ifndef GEOMANCY_H
#define GEOMANCY_H
#include <SDL3/SDL.h>
#include <SDL3/SDL_ttf.h>
#include <SDL3/SDL_image.h>
#include <stdio.h>
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#include <geo/emscripten.h>
#endif
#include <geo.h>
#include <geo/sqlite3.h>
#include <geo/fs.h>
#include <geo/sdl.h>

float *fastcoord_get(int64_t id);
#endif
