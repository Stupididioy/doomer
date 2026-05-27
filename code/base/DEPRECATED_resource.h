#ifndef RESOURCE_H_INCLUDED
#define RESOURCE_H_INCLUDED

#include "base/wadreader.h"
#include "render/patch.h"

#define RESTYPE_LUMP 1

typedef union
{
	int16_t type;
	struct { int16_t type; lump_t lump; }
		lump;
	struct { int16_t type; patch_t patch; }
		patch;
} SharedData_u;

typedef struct
{
	int rc;
	SharedData_u data;
} Resource_Firm;

typedef struct
{
	int rc;
	int timer;
	SharedData_u data;
} Resource_Soft;

typedef union
{
	Resource_Firm firm;
	Resource_Soft soft;
} Resource_Generic;

typedef struct
{
	int count;
	Resource_Generic* resources;
} ResourcePool_t;

void destroy_shareddata(SharedData_u* sdata);
void destroy_ResourcePool(ResourcePool_t* rpool);

#endif
