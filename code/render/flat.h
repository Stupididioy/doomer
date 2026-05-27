#ifndef FLAT_H_INCLUDED
#define FLAT_H_INCLUDED

typedef struct
{
	uint8_t data[4096];
} flat_t;

flat_t* readFlat(lumpreader_t* lr);

#endif
