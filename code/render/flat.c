#include <stdlib.h>

#include "base/lumpreader.h"

#include "render/flat.h"

flat_t* readFlat(lumpreader_t* lr)
{
	flat_t* flat = (flat_t*)calloc(1, sizeof(flat_t));

	for (int i = 0; i < 4096; i++)
	{
		flat->data[i] = lump_readbyte(lr);
	}

	return flat
}
