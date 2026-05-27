#ifndef STATE_H_INCLUDED
#define STATE_H_INCLUDED

#include "game/gamestate.h"
#include "render/renderstate.h"

#include "base/wadreader.h"
#include "base/map.h"

struct Dstate
{
	Drenderstate_t renderstate;
	Dgamestate_t gamestate;

	wadreader_t* wadreader;

	Dmap_t* map;
};

typedef struct Dstate Dstate_t;

#endif
