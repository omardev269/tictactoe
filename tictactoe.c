// BismIllahIRRahmaanIRRaheem
/* tic tac toe - blazingly fast */

#include <SDL3/SDL.h>
#include <assert.h>
#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

Uint8* p_WindowSurfaceData;

inline void SetPixel(uint32_t aX, uint32_t aY, bool aBlackOrWhite)
{
	p_WindowSurfaceData[(aY * WINDOW_WIDTH + aX) * 4] = aBlackOrWhite * 255;
	p_WindowSurfaceData[(aY * WINDOW_WIDTH + aX) * 4 + 1] = aBlackOrWhite * 255;
	p_WindowSurfaceData[(aY * WINDOW_WIDTH + aX) * 4 + 2] = aBlackOrWhite * 255;
	p_WindowSurfaceData[(aY * WINDOW_WIDTH + aX) * 4 + 3] = aBlackOrWhite * 255;
}

int main()
{
	SDL_Init(SDL_INIT_VIDEO);
	struct SDL_Window* p_Window = SDL_CreateWindow("tictactoe-c", WINDOW_WIDTH, WINDOW_HEIGHT, 0);
	assert(p_Window != NULL);
	SDL_Surface* p_Surface = SDL_GetWindowSurface(p_Window);
	p_WindowSurfaceData = p_Surface->pixels;
	while (true)
	{
		bool m_RightMouseUp = false;
		bool m_LeftMouseUp = false;
		// poll events
		{
			SDL_Event m_Event;
			while (SDL_PollEvent(&m_Event))
			{
				if (m_Event.type == SDL_EVENT_QUIT)
				{
					break;
				}
				if (m_Event.type == SDL_EVENT_MOUSE_BUTTON_UP)
				{
					if (m_Event.button.button == SDL_BUTTON_LEFT)
					{
						m_LeftMouseUp = true;
					}
					if (m_Event.button.button == SDL_BUTTON_RIGHT)
					{
						m_RightMouseUp = true;
					}
				}
			}
			if (m_Event.type == SDL_EVENT_QUIT)
			{
				break;
			}
		}
		// check input
		{

		}
		// clear screen
		{
			for (uint32_t y = 0; y < WINDOW_HEIGHT; y++)
			{
				for (uint32_t x = 0; y < WINDOW_HEIGHT; y++)
				{

				}
			}
		}
		// draw grid
		for (uint32_t i = 0; i < WINDOW_WIDTH; i++)
		{
			p_WindowSurfaceData[i * 4 + 0] = 255;
			p_WindowSurfaceData[i * 4 + 1] = 255;
			p_WindowSurfaceData[i * 4 + 2] = 255;
			p_WindowSurfaceData[i * 4 + 3] = 255;
		}
		for (uint32_t i = 0; i < WINDOW_WIDTH; i++)
		{
			p_WindowSurfaceData[((WINDOW_HEIGHT - 1) * WINDOW_WIDTH + i) * 4 + 0] = 255;
			p_WindowSurfaceData[((WINDOW_HEIGHT - 1) * WINDOW_WIDTH + i) * 4 + 1] = 255;
			p_WindowSurfaceData[((WINDOW_HEIGHT - 1) * WINDOW_WIDTH + i) * 4 + 2] = 255;
			p_WindowSurfaceData[((WINDOW_HEIGHT - 1) * WINDOW_WIDTH + i) * 4 + 3] = 255;
		}
		
		SDL_UpdateWindowSurface(p_Window);
	}
	SDL_DestroyWindow(p_Window);
	SDL_Quit();
}