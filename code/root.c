#include <stdio.h>

#include <SDL2/SDL.h>
#include <SDL2/SDL_video.h>
#include <SDL2/SDL_surface.h>
#include <SDL2/SDL_events.h>

#include "base/Dstart.h"
#include "base/wadreader.h"
#include "base/lumpreader.h"

int main(int argc, char** argv)
{
	return Dgame_start(argc, argv);
}
