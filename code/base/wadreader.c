#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

#include "base/wadreader.h"

wadreader_t* makeWadReader(char* filename)
{
	FILE* fptr = fopen(filename, "rb");

	if (!fptr)
		printf("freesoap\n");

	char buffer[17] = {0};

	printf("freesh food\n");
	fread(buffer, 4, 1, fptr);

	printf("TAG 1\n");

	if (strcmp(buffer, "IWAD"))
	{
		printf("buffer: %s\n", buffer);
		fclose(fptr);
		return 0;
	}
	
	fread(buffer, 4, 2, fptr);

	printf("TAG 2\n");
	
	uint32_t* bufu32 = (uint32_t*)buffer;

	uint32_t lumpcount = bufu32[0];
	long dirlocation = bufu32[1];

	wadentry_t* entries = (wadentry_t*)calloc(lumpcount, sizeof(wadentry_t));

	printf("TAG 3\n");

	fseek(fptr, dirlocation, SEEK_SET);

	for (int i = 0; i < lumpcount; i++)
	{
		fread(buffer, 16, 1, fptr);

		wadentry_t* entry = entries + i;

		strcpy(entry->name, buffer + 8);
		for (int i = 0; i < 8; i++)
			entry->namecode += entry->name[i];
		
		entry->index = i;
		entry->location = *(bufu32);
		entry->size = *(bufu32 + 1);
	}

	wadreader_t* r = (wadreader_t*)calloc(1, sizeof(wadreader_t));
	r->entryCount = lumpcount;
	r->entries = entries;

	r->fptr = fptr;

	return r;
}

void destroyWadReader(wadreader_t* r)
{
	for (int i = 0; i < r->entryCount; i++)
	{
		free(r->entries[i].name);
	} free(r->entries);

	free(r);
}

wadentry_t* getEntryByName(wadreader_t* r, char* name)
{
	int sum = 0;
	for (int i = 0; i < strlen(name); i++)
		sum += name[i];

	for (int i = 0; i < r->entryCount; i++)
		if (r->entries[i].namecode == sum)
			return r->entries + i;
	return 0;
}

wadentry_t* getEntryByIndex(wadreader_t* r, int index)
{
	return r->entries + index;
}

lump_t* getLumpFromEntry(wadreader_t* r, wadentry_t* entry)
{
	lump_t* lump = (lump_t*)calloc(1, sizeof(lump_t));

	lump->name = entry->name;
	lump->len = entry->size;

	lump->data = (char*)calloc(lump->len, sizeof(char));

	fseek(r->fptr, entry->location, SEEK_SET);
	fread(lump->data, lump->len, 1, r->fptr);

	return lump;
}
