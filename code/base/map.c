#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#include "base/wadreader.h"
#include "base/lumpreader.h"

#include "base/map.h"

int MParse_Thing(lump_t* lump, Dthing_t** t)
{
	lumpreader_t* lr = wrapLump(lump);
	if (!lr)
	{
		printf("Map parser: failed to initialize reader for thing lump.\n");
		return -1;
	}

	int s = lr->len / sizeof(Dthing_t); // amount of things
	*t = (Dthing_t*)calloc(s, sizeof(Dlinedef_t));

	for (int i = 0; i < s; i++)
	{
		(*t + i)->x = lump_readi16(lr);
		(*t + i)->y = lump_readi16(lr);
		(*t + i)->angle = lump_readi16(lr);
		(*t + i)->type = lump_readi16(lr);
		(*t + i)->flags = lump_readi16(lr);
	}

	return s;
}

int MParse_Linedef(lump_t* lump, Dlinedefp_t** l)
{
	lumpreader_t* lr = wrapLump(lump);
	if (!lr)
	{
		printf("Map parser: failed to initialize reader for linedef lump.\n");
		return -1;
	}

	int s = lr->len / sizeof(Dlinedefp_t); // amount of linedefs
	*l = (Dlinedefp_t*)calloc(s, sizeof(Dlinedefp_t));

	for (int i = 0; i < s; i++)
	{
		(*l + i)->v1 = lump_readi16(lr);
		(*l + i)->v2 = lump_readi16(lr);
		(*l + i)->flags = lump_readi16(lr);
		(*l + i)->special = lump_readi16(lr);
		(*l + i)->tag = lump_readi16(lr);
		(*l + i)->sidenum[0] = lump_readi16(lr);
		(*l + i)->sidenum[1] = lump_readi16(lr);
	}

	return s;
}

int MFinalize_Linedef(Dmap_t* map, Dlinedefp_t* ldp, int ldc)
{
	map->lc = ldc;
	map->l = (Dlinedef_t*)calloc(ldc, sizeof(Dlinedef_t));

	for (int i = 0; i < ldc; i++)
	{
		Dlinedefp_t* lp = ldp + i;
		Dlinedef_t* l = map->l + i;

		if (lp->v1 >= map->vc || lp->v1 < 0 || lp->v2 >= map->vc || lp->v2 < 0)
		{
			printf("Map parser: invalid linedef vertex index detected.\n");
			return -1;
		}

		/*if ((lp->sidenum[0] >= map->sdc) || (lp->sidenum[0] < 0) || (lp->sidenum[1] >= map->sdc) || (lp->sidenum[1] < 0))
		{
			printf("Map parser: invalid linedef sidedef index detected.\n");
			return -1;
		}*/

		l->v1 = map->v + lp->v1;
		l->v2 = map->v + lp->v2;
		l->flags = lp->flags;
		l->special = lp->special;
		l->tag = lp->tag;
		l->sidedef[0] = map->sd + lp->sidenum[0];
		l->sidedef[1] = map->sd + lp->sidenum[1];
	}

	return 0;
}

int MParse_Sidedef(lump_t* lump, Dsidedefp_t** sd)
{
	lumpreader_t* lr = wrapLump(lump);
	if (!lr)
	{
		printf("Map parser: failed to initialize reader for sidedef lump.\n");
		return -1;
	}
	
	int s = lr->len / sizeof(Dsidedefp_t);
	*sd = (Dsidedefp_t*)calloc(s, sizeof(Dsidedefp_t));

	for (int i = 0; i < s; i++)
	{
		(*sd + i)->xoffset = lump_readi16(lr);
		(*sd + i)->yoffset = lump_readi16(lr);
		lump_readstr8(lr, (*sd + i)->upper);
		lump_readstr8(lr, (*sd + i)->lower);
		lump_readstr8(lr, (*sd + i)->middle);
		(*sd + i)->sector = lump_readi16(lr);
	}

	return s;
}

int MFinalize_Sidedef(Dmap_t* map, Dsidedefp_t* sdp, int sdc)
{	
	map->sd = (Dsidedef_t*)calloc(sdc, sizeof(Dsidedef_t));

	for (int i = 0; i < sdc; i++)
	{
		Dsidedefp_t* proto = sdp + i;
		Dsidedef_t* sd = map->sd + i;

		sd->xoffset = proto->xoffset;
		sd->yoffset = proto->yoffset;
	}

	return 0;
}

int MParse_Vertex(lump_t* lump, Dvertex_t** v)
{
	lumpreader_t* lr = wrapLump(lump);
	if (!lr)
	{
		printf("Map parser: failed to initialize reader for vertex lump.\n");
		return -1;
	}

	int s = lr->len / sizeof(Dvertex_t); // amount of vertices
	*v = (Dvertex_t*)calloc(s, sizeof(Dvertex_t));

	for (int i = 0; i < s; i++)
	{
		(*v + i)->x = lump_readi16(lr);
		(*v + i)->y = lump_readi16(lr);
	}

	return s;
}

int readMap(wadreader_t* wad, wadentry_t* we, Dmap_t* map)
{
	int maplocation = we->index;

	wadentry_t* thingwadentry = getEntryByIndex(wad, maplocation + 1);
	if (!thingwadentry)
	{
		printf("Failed to find map's thing lump.\n.");
		return -1;
	}
	lump_t* thinglump = getLumpFromEntry(wad, thingwadentry);
	if (!thinglump)
	{
		printf("Failed to read map's thing lump.\n");
		return -1;
	}
	map->tc = MParse_Thing(thinglump, &map->t);
	if (map->tc == -1)
	{
		printf("Somehow failed to parse map's thing lump.\n");
		return -1;
	}

	wadentry_t* linedefwadentry = getEntryByIndex(wad, maplocation + 2);
	if (!linedefwadentry)
	{
		printf("Failed to find map's linedef lump.\n");
		return -1;
	}
	lump_t* linedeflump = getLumpFromEntry(wad, linedefwadentry);
	if (!linedeflump)
	{
		printf("Failed to read map's linedef lump.\n");
		return -1;
	}
	Dlinedefp_t* linedef_proto;
	map->lc = MParse_Linedef(linedeflump, &linedef_proto);
	if (map->lc == -1)
	{
		printf("Somehow failed to parse map's linedef lump.\n");
		return -1;
	}

	wadentry_t* sidedefwadentry = getEntryByIndex(wad, maplocation + 3);
	if (!sidedefwadentry)
	{
		printf("Failed to find map's sidedef lump.\n");
		return -1;
	}
	lump_t* sidedeflump = getLumpFromEntry(wad, sidedefwadentry);
	if (!sidedeflump)
	{
		printf("Failed to read map's sidedef lump.\n");
		return -1;
	}
	Dsidedefp_t* sidedef_proto;
	map->sdc = MParse_Sidedef(sidedeflump, &sidedef_proto);
	if (map->sdc == -1)
	{
		printf("Somehow failed to parse map's sidedef lump.\n");
		return -1;
	}

	wadentry_t* vertexwadentry = getEntryByIndex(wad, maplocation + 4);
	if (!vertexwadentry)
	{
		printf("Failed to find map's vertex lump.\n");
		return -1;
	}
	lump_t* vertexlump = getLumpFromEntry(wad, vertexwadentry);
	if (!vertexlump)
	{
		printf("Failed to read map's vertex lump.\n");
		return -1;
	}
	map->vc = MParse_Vertex(vertexlump, &map->v);
	if (map->vc == -1)
	{
		printf("Somehow failed to parse map's vertex lump.\n");
		return -1;
	}

	/*wadentry_t* segwadentry = getEntryByIndex(wad, maplocation + 5);
	if (!segwadentry)
	{
		printf("Failed to find map's seg lump.\n");
		return -1;
	}
	lump_t* seglump = getLumpFromEntry(wad, segwadentry);
	if (!seglump)
	{
		printf("Failed to read map's seg lump.\n");
		return -1;
	}
	Dsegp_t* seg_proto;
	map->sc = MParse_Seg(segwadentry, &seg_proto);
	if (map->sc == -1)
	{
		printf("Somehow failed to parse map's seg lump.\n");
		return -1;
	}*/

	// FINALIZATION

	int sidedefstatus = MFinalize_Sidedef(map, sidedef_proto, map->sdc);
	if (sidedefstatus == -1)
	{
		printf("Failed to finalize sidedefs.\n");
		return -1;
	}
	free(sidedef_proto);

	int linedefstatus = MFinalize_Linedef(map, linedef_proto, map->lc);
	if (linedefstatus == -1)
	{
		printf("Failed to finalize linedefs.\n");
		return -1;
	}
	free(linedef_proto);

	return 0;
}
