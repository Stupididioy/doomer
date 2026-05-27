#include "state.h"

#include <SDL2/SDL.h>
#include <SDL2/SDL_video.h>
#include <SDL2/SDL_surface.h>

#include "base/Dloop.h"
#include "render/playpalfuncs.h"

int Dgame_start(int argc, char** argv)
{
	Drenderstate_t renderstate = {0};
	renderstate.window = SDL_CreateWindow("Doomer!", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 640, 400, SDL_WINDOW_SHOWN);

	printf("chuckels\n");
	if (!renderstate.window)
	{
		printf("Window failed!\n");
		return 1;
	}

	renderstate.surface = SDL_GetWindowSurface(renderstate.window);
	if (!renderstate.surface)
	{
		printf("Surface failed!\n");
		return 1;
	}
	printf("Heeehee\n");
	renderstate.sp = (uint32_t*)calloc(320*200, sizeof(uint32_t));
	renderstate.bsp = (uint32_t*)renderstate.surface->pixels;
	renderstate.sw = renderstate.surface->w;
	renderstate.sh = renderstate.surface->h;

	Dgamestate_t gamestate = {0};
	gamestate.open = 1;

	printf("hah.\n");

	wadreader_t* wr = makeWadReader("DOOM2.WAD");

	Dstate_t state = {renderstate, gamestate, wr};

	printf("BIGI\n");

	initGamePalettes(&state); printf("HAH\n");
	initGameColormap(&state); printf("HAH\n");

	state.map = (Dmap_t*)calloc(1, sizeof(Dmap_t));
	char* mapname = "MAP01";
	if (argc > 1)
		mapname = argv[1];
	int status = readMap(wr, getEntryByName(wr, mapname), state.map);

	if (!status == -1)
	{
		printf("CYKA BLYAT\n");
		return 1;
	}

	state.gamestate.x = state.map->v[0].x/6-160;
	state.gamestate.y = state.map->v[0].y/6-100;

	return Dloop(&state);
}
