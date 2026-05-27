#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>

#include "state.h"
#include "render/renderline.h"
#include "render/rendercircle.h"

#include "base/Dloop.h"

int Dloop(Dstate_t* state)
{
	printf("INIT FINISHED\n");
	while (state->gamestate.open)
	{
		SDL_Event ev = {0};

		while (SDL_PollEvent(&ev))
		{
			switch (ev.type)
			{
			case SDL_QUIT:
			{
				state->gamestate.open = 0;
			} break;
			case SDL_KEYDOWN:
			{
				if (ev.key.keysym.sym == SDLK_j)
				{
					state->renderstate.c++;
					if (state->renderstate.c >= 64)
					{
						state->renderstate.c = 0;
					}
					printf("C: %d\n", state->renderstate.c);
				}
				if (ev.key.keysym.sym == SDLK_h)
				{
					state->renderstate.c--;
					if (state->renderstate.c < 0)
					{
						state->renderstate.c = 63;
					}
					printf("C: %d\n", state->renderstate.c);
				}

				switch (ev.key.keysym.sym)
				{
					case SDLK_w:
						state->gamestate.wp = 1;
						break;
					case SDLK_a:
						state->gamestate.ap = 1;
						break;
					case SDLK_s:
						state->gamestate.sp = 1;
						break;
					case SDLK_d:
						state->gamestate.dp = 1;
						break;
				}
			} break;
			case SDL_KEYUP:
			{
				switch(ev.key.keysym.sym)
				{
					case SDLK_w:
						state->gamestate.wp = 0;
						break;
					case SDLK_a:
						state->gamestate.ap = 0;
						break;
					case SDLK_s:
						state->gamestate.sp = 0;
						break;
					case SDLK_d:
						state->gamestate.dp = 0;
						break;
				}
			} break;
			}
		} // end of event loop

		/*for (int iy = 0; iy < 14; iy++)
		{
			uint32_t* sp = state->renderstate.sp + 320 * iy;
			
			for (int ix = 0; ix < 256; ix++)
			{
				uint8_t cv = state->renderstate.colormap[ix + 256*state->renderstate.c];
				uint32_t v = state->renderstate.gamepalettes[iy][cv];

				sp[ix] = v;
			}
		}*/

		for (int i = 0; i < 320*200; i++)
		{
			state->renderstate.sp[i] = 0x222222;
		}

		uint8_t cv = state->renderstate.colormap[64];
		uint32_t v = state->renderstate.gamepalettes[0][cv]; // ldefs

		uint8_t cvc = state->renderstate.colormap[36];
		uint32_t vc = state->renderstate.gamepalettes[0][cvc]; // things

		state->gamestate.x += 10*(state->gamestate.dp - state->gamestate.ap);
		state->gamestate.y += 10*(state->gamestate.sp - state->gamestate.wp);

		for (int i = 0; i < state->map->lc; i++)
		{
			Dlinedef_t* ld = state->map->l + i;

			//printf("I: %d %d %d %d\n", v0->x, v1->x, v0->y, v1->y);
			renderline(state, ld->v1->x / 6 - state->gamestate.x, ld->v2->x / 6 - state->gamestate.x, 320 - ld->v1->y / 6 - state->gamestate.y, 320 - ld->v2->y / 6 - state->gamestate.y, v);
		}

		for (int i = 0; i < state->map->tc; i++)
		{
			Dthing_t* t = state->map->t + i;

			rendercircle(state, t->x / 6 - state->gamestate.x, 320 - t->y / 6 - state->gamestate.y, 1, vc);
		}

		for (int iy = 0; iy < 200; iy++)
		{
			uint32_t* sp = state->renderstate.sp + 320 * iy;
			uint32_t* bsp = state->renderstate.bsp + 640 * 2 * iy;
			for (int ix = 0; ix < 320; ix++)
			{
				uint32_t v = sp[ix];

				bsp[2 * ix] = v;
				bsp[2 * ix + 1] = v;
				bsp[2 * ix + 640] = v;
				bsp[2 * ix + 641] = v;
			}
		}

		SDL_UpdateWindowSurface(state->renderstate.window);
	} // end of game loop

	return 0;
}
