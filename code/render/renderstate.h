#ifndef RENDERSTATE_H_INCLUDED
#define RENDERSTATE_H_INCLUDED

#include <SDL2/SDL.h>
#include <SDL2/SDL_video.h>
#include <SDL2/SDL_surface.h>

#include "render/playpal.h"

struct Drenderstate
{
	SDL_Window* window;
	SDL_Surface* surface;

	uint32_t* sp; // game surface, 1x1 pixels
	uint32_t* bsp; // surface pixels, 2x2 pixels. actual window.
	size_t sh; // surface height
	size_t sw; // surface width

	gamepalettes_t gamepalettes;
	colormap_t colormap;

	int c;
};

typedef struct Drenderstate Drenderstate_t;

#endif
