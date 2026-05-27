#ifndef GRAPHIC_H_INCLUDED
#define GRAPHIC_H_INCLUDED

struct graphic
{
	uint32_t* map;
	size_t width;
	size_t height;
};

typedef struct graphic graphic_t;

#endif
