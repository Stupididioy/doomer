#ifndef GAMESTATE_H_INCLUDED
#define GAMESTATE_H_INCLUDED

struct Dgamestate
{
	int open;

	int x, y;
	int wp, ap, sp, dp; // used for code :)
};

typedef struct Dgamestate Dgamestate_t;

#endif
