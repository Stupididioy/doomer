#include "state.h"
#include "render/renderstate.h"

void unsafe_renderline(Dstate_t* state, int x1, int x2, int y1, int y2, uint32_t color)
{
	uint32_t* sp = state->renderstate.sp;
	if (x2 < x1)
	{
		int swp = x1;
		x1 = x2;
		x2 = swp;
		swp = y1;
		y1 = y2;
		y2 = swp;
	}

	if (x2 < 0)
		return;
	if (x1 >= 320)
		return;
	
	if (y2 > y1)
	{
		if (y2 < 0)
			return;
		if (y1 >= 200)
			return;
	} else {
		if (y1 < 0)
			return;
		if (y2 >= 200)
			return;
	}

	if (y2 == y1)
	{
		if (x2 == x1)
			return;

		uint32_t* row = sp + 320 * y1;

		for (int i = x1; i <= x2; i++)
			row[i] = color;
		return;
	}

	if (x2 == x1)
	{
		int diff = y2 - y1;
		int start = (diff < 0) ? y2 : y1;
		diff = (diff < 0) ? -diff : diff;

		uint32_t* pixelp = sp + 320 * start + x1;
		for (int i = 0; i <= diff; i++)
		{
			*pixelp = color;
			pixelp += 320;
		} return;
	}

	float m = ((float)(y2 - y1)) / (x2 - x1);

	if (m < 0)
	{
		m *= -1;
		float error = 0;
		uint32_t* pixelp = sp + 320 * y1 + x1;
		uint32_t* max = sp + 320 * y2;

		for (int i = x1; i <= x2; i++)
		{
			error += m; pixelp++;

			while (error > 1)
			{
				error -= 1;
				pixelp -= 320;
				if (pixelp < max)
					return;
				*pixelp = color;
			} *pixelp = color;
		} return;
	}

	float error = 0;
	uint32_t* pixelp = sp + 320 * y1 + x1;
	uint32_t* max = sp + 320 * y2;

	for (int i = x1; i <= x2; i++)
	{
		error += m; pixelp++;

		while (error > 1)
		{
			error -= 1;
			pixelp += 320;
			if (pixelp > max)
				return;
			*pixelp = color;
		} *pixelp = color;
	}
}

void renderline(Dstate_t* state, int x1, int x2, int y1, int y2, uint32_t color)
{
	if (x2 < x1)
	{
		int swp = x1;
		x1 = x2;
		x2 = swp;
		swp = y1;
		y1 = y2;
		y2 = swp;
	}

	if (x1 > 320)
		return;
	if (x2 < 0)
		return;
	if (y1 > 200 && y2 > 200)
		return;
	if (y1 < 0 && y2 < 0)
		return;

	float my = ((float)(y2 - y1)) / (x2 - x1);
	float mx = ((float)(x2 - x1)) / (y2 - y1);

	int ymin = y1;
	int ymax = y2;
	if (y2 < y1)
	{
		ymin = y2;
		ymax = y1;
	}
	int ydiff = ymax-ymin;

	if (x1 < 0)
	{
		y1 = (int)(my * (0 - x1) + y1);
		x1 = 0;
	}
	if (x2 > 320)
	{
		y2 = (int)(my * (320 - x1) + y1);
		x2 = 320;
	}
	
	if (y1 < 0)
	{
		x1 = (int)(mx * (0 - y1) + x1);
		y1 = 0;
	}
	if (y1 > 200)
	{
		x1 = (int)(mx * (200 - y1) + x1);
		y1 = 200;
	}
	
	if (y2 < 0)
	{
		x2 = (int)(mx * (0 - y1) + x1);
		y2 = 0;
	}

	if (y2 > 200)
	{
		x2 = (int)(mx * (200 - y1) + x1);
		y2 = 200;
	}
	
	unsafe_renderline(state, x1, x2, y1, y2, color);
}
