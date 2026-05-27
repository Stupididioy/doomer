#include "base/wadreader.h"
#include "base/lumpreader.h"
#include "state.h"

#include "render/playpalfuncs.h"
#include "render/playpal.h"

int initGamePalettes(Dstate_t* state)
{
	printf("got to start of initgamepalettes\n");
	wadentry_t* entry = getEntryByName(state->wadreader, "PLAYPAL");
	lump_t* lump = getLumpFromEntry(state->wadreader, entry);
	lumpreader_t* r = wrapLump(lump);

	printf("COOL!\n");

	for (int ip = 0; ip < 14; ip++)
	{
		uint32_t* pal = state->renderstate.gamepalettes[ip];

		for (int ic = 0; ic < 256; ic++)
		{
			uint32_t red = lump_readbyte(r);
			uint32_t g = lump_readbyte(r);
			uint32_t b = lump_readbyte(r);

			pal[ic] = 0x10000 * red + 0x100 * g + 0x1 * b;
		}
	}

	destroyLumpreader(r);

	return 0;
}
void destroyGamePalettes(Dstate_t* state) { return; }

int initGameColormap(Dstate_t* state)
{
	wadentry_t* entry = getEntryByName(state->wadreader, "COLORMAP");
	lump_t* lump = getLumpFromEntry(state->wadreader, entry);
	lumpreader_t* r = wrapLump(lump);

	uint8_t* colormap = state->renderstate.colormap;

	for (int i = 0; i < 34*256; i++)
		colormap[i] = lump_readbyte(r);
	
	destroyLumpreader(r);

	return 0;
}

void destroyGameColormap(Dstate_t* state) { return; }
