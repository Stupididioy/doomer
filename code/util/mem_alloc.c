#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

#define ALLOC_ALIGNMENT_POWER 1 // -> 2^1 = 2 bytes

struct Cheader
{
	uint8_t free;
	uint8_t is_next;
	size_t size;
	struct Cheader *next;
};

uint8_t* Calloc_start = 0;
size_t Calloc_size = 0;

int initalloc(size_t size)
{
	Calloc_start = (uint8_t*)calloc(1, size);
	Calloc_size = size;

	if (!Calloc_start) return 1;

	struct Cheader *start = (struct Cheader*)Calloc_start;
	start->is_next = 0; // there is no next
	start->size = 0;
	start->next = (struct Cheader*)(Calloc_start + Calloc_size);

	return 0;
}

struct Cheader *makeCheader(size_t size, void* cur)
{
	struct Cheader *me = (struct Cheader*)cur;
	me->free = 0;
	me->is_next = 0;
	me->next = (struct Cheader*)((uint8_t*)Calloc_start + Calloc_size);
	return me;
}

void* Cmalloc(size_t size)
{
	size_t neededsize = size + sizeof(struct Cheader);

	int found = 0;
	int search = 1;
	struct Cheader *cur = (struct Cheader*)Calloc_start;
	while (search)
	{
		if (cur->size == 0) // this means it's free
		{
			//printf("MARKER 1! found a free cheddar\n");
			ptrdiff_t dif = ((uint8_t*)(cur->next)) - ((uint8_t*)cur);
			if (dif >= neededsize)
			{
				//printf("MARKER 2! found there is enough space!\n");
				struct Cheader *next = cur->next;
				uint8_t is_next = cur->is_next;
				struct Cheader *new = makeCheader(size, cur);
				new->next = next; new->is_next = is_next;
				cur = new;
				search = 0;
				found = 1;
				continue;
			}

			cur = cur->next;
			if (!cur->is_next)
				search = 0;
			continue;
		} 

		ptrdiff_t dif = cur->next - cur - sizeof(struct Cheader) - cur->size;
		if (dif >= neededsize)
		{
			struct Cheader *next = (struct Cheader*)cur->next;
			uint8_t is_next = cur->is_next;
			struct Cheader *new = (struct Cheader*)(((((size_t)cur) + sizeof(struct Cheader) + cur->size + 15) << ALLOC_ALIGNMENT_POWER) >> ALLOC_ALIGNMENT_POWER);
			new = makeCheader(size, new);
			cur->next = new; cur->is_next = 1;
			new->next = next; new->is_next = is_next;
			cur = next;
			search = 0;
			found = 1;
			continue;
		}
		
		if (!cur->is_next)
			search = 0;
	} // end of search loop

	if (!found) return 0;

	return ((uint8_t*)cur) + sizeof(struct Cheader);
} // end of Cmalloc

void Cfree(void *in)
{
	struct Cheader *header = (struct Cheader*)(((uint8_t*)in) - sizeof(struct Cheader));
	header->size = 0;
}

void* Crealloc(void *in, size_t newsize)
{
	void *new = Cmalloc(newsize);
	if (!new) return 0;
	struct Cheader *inheader = (struct Cheader*)(((uint8_t*)in) - sizeof(struct Cheader));
	memcpy(new, in, inheader->size);
	Cfree(in);
	return new;
}
