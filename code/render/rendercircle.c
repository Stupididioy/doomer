#include <stdio.h>
#include <stdint.h>

#include "state.h"

#include "render/rendercircle.h"

void rendercircle(Dstate_t* state, int x, int y, int radius, uint32_t color)
{
	if (x - radius >= 320)
		return;
	if (x + radius < 0)
		return;
	if (y - radius >= 200)
		return;
	if (y + radius < 0)
		return;
	
	for (int iy = y - radius; iy <= y + radius; iy++)
	{
		uint32_t* row = state->renderstate.sp + 320 * iy;
		int dy2 = (iy - y) * (iy - y);

		for (int ix = x - radius; ix <= x + radius; ix++)
		{
			int dx = ix - x;
			if ((dx * dx + dy2) <= radius)
				row[ix] = color;
		}
	}
}
