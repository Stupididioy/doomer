#ifndef PLAYPAL_H_INCLUDED
#define PLAYPAL_H_INCLUDED

#include <stdint.h>

#include "base/wadreader.h"
#include "state.h"

typedef uint32_t gamepalette_t[256]; // 1 KiB mem per palette (pensive emoji)
typedef gamepalette_t gamepalettes_t[14]; // 14 KiB mem for palettes (pensive emoji)
	// 2 KiB unused (thanks Doom!)

typedef uint8_t colormap_t[256*34]; // row major: index with + 256*color + paletteIndex

#endif
