#ifndef MAP_H_INCLUDED
#define MAP_H_INCLUDED

#include "base/wadreader.h"

typedef struct {
	int16_t x;
	int16_t y;
	int16_t angle;
	int16_t type;
	int16_t flags;
} Dthing_t;

typedef struct {
	int16_t v1;
	int16_t v2;
	int16_t flags;
	int16_t special;
	int16_t tag;
	int16_t sidenum[2]; // 0 is front sidedef, 1 is back sidedef
} Dlinedefp_t; // sizeof: 14 bytes

typedef struct {
	int16_t xoffset, yoffset;
	char upper[9];
	char lower[9];
	char middle[9];
	int16_t sector;
} Dsidedefp_t;

typedef struct {
	int16_t x, y;
} Dvertex_t;

typedef struct {
	int16_t v1, v2;
	int16_t angle;
	int16_t linedef;
	int16_t direction;
	int16_t offset;
} Dsegp_t;

// in game representations with dependencies in mind.

typedef struct {
	int16_t xoffset, yoffset;
	//Dsector_t* sector;
} Dsidedef_t;

typedef struct {
	Dvertex_t* v1;
	Dvertex_t* v2;
	int16_t flags;
	int16_t special;
	int16_t tag;
	Dsidedef_t* sidedef[2]; // 0 is front sidedef, 1 is back sidedef
} Dlinedef_t; 

typedef struct {
	Dvertex_t* v1, v2;
	Dlinedef_t* linedef;
	int16_t angle, direction, offset;
} Dseg_t;

typedef struct {
	int tc;
	Dthing_t* t; // things
	int lc;
	Dlinedef_t* l; // linedefs
	int sdc;
	Dsidedef_t* sd; // sidedefs
	int vc;
	Dvertex_t* v; // vertices
} Dmap_t;

int readMap(wadreader_t* wad, wadentry_t* we, Dmap_t* map);

#endif
