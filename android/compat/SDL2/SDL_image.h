/* Android build: SDL2_image is not used (only deck_shot.c saves screenshots with it). */
#ifndef ANDROID_SDL_IMAGE_SHIM_H
#define ANDROID_SDL_IMAGE_SHIM_H
#include <SDL2/SDL.h>
static inline int IMG_SavePNG(SDL_Surface *surface, const char *file) { return SDL_SaveBMP(surface, file); }
#endif
