#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

#include "base/wadreader.h"

#include "base/lumpreader.h"

lumpreader_t* wrapLump(lump_t* lump)
{
	lumpreader_t* r = (lumpreader_t*)calloc(1, sizeof(lumpreader_t));

	r->name = lump->name;
	r->len = lump->len;
	r->data = lump->data;

	r->location = 0;

	free(lump); // not needed any more :)
	return r;
}

void destroyLumpreader(lumpreader_t* r)
{
	free(r->data);
	free(r);
}

uint8_t lump_readbyte(lumpreader_t* r)
{
	uint8_t v = r->data[r->location];
	r->location++;
	return v;
}

uint16_t lump_readu16(lumpreader_t* r)
{
	uint8_t v0 = r->data[r->location];
	uint8_t v1 = r->data[r->location + 1];
	r->location += 2;

	uint16_t v2 = v0;
	uint16_t v3 = v1;

	return v0 + v1 * 0x100;
}

int16_t lump_readi16(lumpreader_t* r)
{
	uint16_t v0 = lump_readu16(r);
	return *(int16_t*)&v0;
}

uint32_t lump_readu32(lumpreader_t* r)
{
	uint32_t v0 = r->data[r->location];
	uint32_t v1 = r->data[r->location + 1];
	uint32_t v2 = r->data[r->location + 2];
	uint32_t v3 = r->data[r->location + 3];
	r->location += 4;

	return v0 + v1*0x100 + v2*0x10000 + v3*0x1000000;
}

void lump_readstr4(lumpreader_t* r, char* str)
{
	for (int i = 0; i < 4; i++)
	{
		str[i] = r->data[r->location + i];
	} r->location += 4;
}

void lump_readstr8(lumpreader_t* r, char* str)
{
	for (int i = 0; i < 8; i++)
	{
		str[i] = r->data[r->location + i];
	} r->location += 8;
}
