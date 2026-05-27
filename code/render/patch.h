#ifndef PATCH_H_INCLUDED
#define PATCH_H_INCLUDED

#include <stdint.h>

#include "lumpreader.h"

typedef struct
{
	uint8_t topdelta, len;
	uint8_t* data;
} post_t;

typedef struct
{
	uint16_t w;
	uint16_t h;
	int16_t leftoffset;
	int16_t topoffset;
	post_t* posts;
	
	uint32_t pixeldatalen;
	uint32_t pixeldatacapacity;
	uint8_t* pixeldata;
} patch_t;

//u8 topdelta;
//u8 len
//padding u8
//data u8[len]
//padding u8 // serialized post_t

patch_t* readPatch(lumpreader_t* lr);
void destroyPatch(patch_t* patch);

#endif
