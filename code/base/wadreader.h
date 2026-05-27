#ifndef WADREADER_H_INCLUDED
#define WADREADER_H_INCLUDED

#include <stdio.h>
#include <stddef.h>
#include <stdint.h>

struct lump {
	char* name;
	size_t len;
	char* data;
};

typedef struct lump lump_t;

struct wadentry {
	char name[9];
	uint16_t namecode;
	int index;

	size_t location;
	size_t size;
};

typedef struct wadentry wadentry_t;

struct wadreader {
	size_t entryCount;
	wadentry_t* entries;

	FILE* fptr;
};

typedef struct wadreader wadreader_t;

wadreader_t* makeWadReader(char* filename);
void destroyWadReader(wadreader_t* wad);

wadentry_t* getEntryByName(wadreader_t* wad, char* name);
wadentry_t* getEntryByIndex(wadreader_t* wad, int index);

lump_t* getLumpFromEntry(wadreader_t* wad, wadentry_t* entry);

#endif
