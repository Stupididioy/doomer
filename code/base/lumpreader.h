#ifndef LUMPREADER_H_INCLUDED
#define LUMPREADER_H_INCLUDED

#include <stdio.h>
#include <stddef.h>
#include <stdint.h>

struct lumpreader {
	char* name;
	size_t len;
	char* data;

	size_t location;
};

typedef struct lumpreader lumpreader_t;

lumpreader_t* wrapLump(lump_t* lump);

uint8_t lump_readbyte(lumpreader_t* reader);
uint16_t lump_readu16(lumpreader_t* reader);
int16_t lump_readi16(lumpreader_t* reader);
uint32_t lump_readu32(lumpreader_t* reader);

void lump_readstr4(lumpreader_t* reader, char* str);
void lump_readstr8(lumpreader_t* reader, char* str);

void destroyLumpreader(lumpreader_t* reader);

#endif
