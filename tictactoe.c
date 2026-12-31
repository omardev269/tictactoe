// BismIllahIRRahmaanIRRaheem
/* tic tac toe - blazingly fast */

#include <SDL3/SDL.h>
#include <assert.h>
#include <stdio.h>
#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

Uint8* p_WindowSurfaceData;
struct Rectangle
{
	uint32_t x;
	uint32_t y;
	uint32_t width;
	uint32_t height;
};

inline void game_SetPixel(uint32_t aX, uint32_t aY, bool aBlackOrWhite)
{
	p_WindowSurfaceData[(aY * WINDOW_WIDTH + aX) * 4] = aBlackOrWhite * 255;
	p_WindowSurfaceData[(aY * WINDOW_WIDTH + aX) * 4 + 1] = aBlackOrWhite * 255;
	p_WindowSurfaceData[(aY * WINDOW_WIDTH + aX) * 4 + 2] = aBlackOrWhite * 255;
	p_WindowSurfaceData[(aY * WINDOW_WIDTH + aX) * 4 + 3] = 255;
}

inline void game_SetPixelColor(uint32_t aX, uint32_t aY, uint8_t aColor[4] /* RGBA */)
{
	p_WindowSurfaceData[(aY * WINDOW_WIDTH + aX) * 4] = aColor[2]; /* B */
	p_WindowSurfaceData[(aY * WINDOW_WIDTH + aX) * 4 + 1] = aColor[1]; /* G */
	p_WindowSurfaceData[(aY * WINDOW_WIDTH + aX) * 4 + 2] = aColor[0]; /* R */
	p_WindowSurfaceData[(aY * WINDOW_WIDTH + aX) * 4 + 3] = aColor[3]; /* A */
}

inline void game_DrawLineHorizontal(uint32_t aX, uint32_t aY, uint32_t aLength, bool aBlackOrWhite)
{
	for (uint32_t i = 0; i < aLength; i++)
	{
		game_SetPixel(aX + i, aY, aBlackOrWhite);
	}
}

inline void game_DrawLineVertical(uint32_t aX, uint32_t aY, uint32_t aLength, bool aBlackOrWhite)
{
	for (uint32_t i = 0; i < aLength; i++)
	{
		game_SetPixel(aX, aY + i, aBlackOrWhite);
	}
}

inline void game_DrawRectangleWireframe(struct Rectangle aRectangle, bool aBlackOrWhite)
{
	game_DrawLineHorizontal(aRectangle.x, aRectangle.y, aRectangle.width, aBlackOrWhite); /* top */
	game_DrawLineHorizontal(aRectangle.x, aRectangle.y + aRectangle.height - 1, aRectangle.width, aBlackOrWhite); /* bottom */
	game_DrawLineVertical(aRectangle.x, aRectangle.y, aRectangle.height, aBlackOrWhite); /* left */
	game_DrawLineVertical(aRectangle.x + aRectangle.width - 1, aRectangle.y, aRectangle.height, aBlackOrWhite); /* right */
}

inline void game_DrawRectangleFillColor(struct Rectangle aRectangle, uint8_t aColor[4])
{
	for (uint32_t y = aRectangle.y; y < aRectangle.y + aRectangle.height; y++)
	{
		for (uint32_t x = aRectangle.x; x < aRectangle.x + aRectangle.width; x++)
		{
			game_SetPixelColor(x, y, aColor);
		}
	}
}
enum GRID_STATE
{
	GRID_STATE_BLACK,
	GRID_STATE_GREEN,
	GRID_STATE_RED
};
enum GRID_STATE m_GridFilled[3][3] = { false };
inline bool game_CheckBlock(uint32_t aX, uint32_t aY, enum GRID_STATE aColor)
{
	if (!(aX > 2 || aY > 2))
	{
		if (m_GridFilled[aX][aY] == aColor)
		{
			return true;
		}
	}
	return false;
}
inline bool game_CheckWin(uint32_t aX, uint32_t aY, enum GRID_STATE aColor)
{
	if (!game_CheckBlock(aX, aY, aColor))
	{
		return false;
	}
	if (game_CheckBlock(aX - 1, aY - 1, aColor) && game_CheckBlock(aX + 1, aY + 1, aColor))
	{
		return true;
	}
	if (game_CheckBlock(aX + 1, aY - 1, aColor) && game_CheckBlock(aX - 1, aY + 1, aColor))
	{
		return true;
	}
	if (game_CheckBlock(aX + 1, aY, aColor) && game_CheckBlock(aX - 1, aY, aColor))
	{
		return true;
	}
	if (game_CheckBlock(aX, aY - 1, aColor) && game_CheckBlock(aX, aY + 1, aColor))
	{
		return true;
	}
	if (game_CheckBlock(aX + 1, aY, aColor) && game_CheckBlock(aX + 2, aY, aColor))
	{
		return true;
	}
	if (game_CheckBlock(aX - 1, aY, aColor) && game_CheckBlock(aX - 2, aY, aColor))
	{
		return true;
	}
	if (game_CheckBlock(aX, aY + 1, aColor) && game_CheckBlock(aX, aY + 2, aColor))
	{
		return true;
	}
	if (game_CheckBlock(aX, aY - 1, aColor) && game_CheckBlock(aX, aY - 2, aColor))
	{
		return true;
	}
	if (game_CheckBlock(aX - 1, aY - 1, aColor) && game_CheckBlock(aX - 2, aY - 2, aColor))
	{
		return true;
	}
	if (game_CheckBlock(aX + 1, aY + 1, aColor) && game_CheckBlock(aX + 2, aY + 2, aColor))
	{
		return true;
	}
	return false;
}
int main()
{
	SDL_Init(SDL_INIT_VIDEO);
	struct SDL_Window* p_Window = SDL_CreateWindow("tictactoe-c", WINDOW_WIDTH, WINDOW_HEIGHT, 0);
	assert(p_Window != NULL);
	SDL_Surface* p_Surface = SDL_GetWindowSurface(p_Window);
	p_WindowSurfaceData = p_Surface->pixels;
	struct Rectangle m_GridBorders[3][3];
	// x'es and y'es
	{
		m_GridBorders[0][0].x = 0;
		m_GridBorders[0][1].x = 0;
		m_GridBorders[0][2].x = 0;
		m_GridBorders[1][0].x = WINDOW_WIDTH / 3;
		m_GridBorders[1][1].x = WINDOW_WIDTH / 3;
		m_GridBorders[1][2].x = WINDOW_WIDTH / 3;
		m_GridBorders[2][0].x = WINDOW_WIDTH / 3 + WINDOW_WIDTH / 3;
		m_GridBorders[2][1].x = WINDOW_WIDTH / 3 + WINDOW_WIDTH / 3;
		m_GridBorders[2][2].x = WINDOW_WIDTH / 3 + WINDOW_WIDTH / 3;
		m_GridBorders[0][0].y = 0;
		m_GridBorders[1][0].y = 0;
		m_GridBorders[2][0].y = 0;
		m_GridBorders[0][1].y = WINDOW_HEIGHT / 3;
		m_GridBorders[1][1].y = WINDOW_HEIGHT / 3;
		m_GridBorders[2][1].y = WINDOW_HEIGHT / 3;
		m_GridBorders[0][2].y = WINDOW_HEIGHT / 3 + WINDOW_HEIGHT / 3;
		m_GridBorders[1][2].y = WINDOW_HEIGHT / 3 + WINDOW_HEIGHT / 3;
		m_GridBorders[2][2].y = WINDOW_HEIGHT / 3 + WINDOW_HEIGHT / 3;
	}
	// widths and heights
	{
		m_GridBorders[0][0].width = WINDOW_WIDTH / 3;
		m_GridBorders[0][0].height = WINDOW_HEIGHT / 3;
		m_GridBorders[0][1].width = WINDOW_WIDTH / 3;
		m_GridBorders[0][1].height = WINDOW_HEIGHT / 3;
		m_GridBorders[0][2].width = WINDOW_WIDTH / 3;
		m_GridBorders[0][2].height = WINDOW_HEIGHT / 3;
		m_GridBorders[1][0].width = WINDOW_WIDTH / 3;
		m_GridBorders[1][0].height = WINDOW_HEIGHT / 3;
		m_GridBorders[1][1].width = WINDOW_WIDTH / 3;
		m_GridBorders[1][1].height = WINDOW_HEIGHT / 3;
		m_GridBorders[1][2].width = WINDOW_WIDTH / 3;
		m_GridBorders[1][2].height = WINDOW_HEIGHT / 3;
		m_GridBorders[2][0].width = WINDOW_WIDTH / 3;
		m_GridBorders[2][0].height = WINDOW_HEIGHT / 3;
		m_GridBorders[2][1].width = WINDOW_WIDTH / 3;
		m_GridBorders[2][1].height = WINDOW_HEIGHT / 3;
		m_GridBorders[2][2].width = WINDOW_WIDTH / 3;
		m_GridBorders[2][2].height = WINDOW_HEIGHT / 3;
	}
	uint32_t m_RectangleChosen[2];
	float_t m_MousePosition[2];
	struct Rectangle m_NextColorRectangleBoundary;
	m_NextColorRectangleBoundary.x = WINDOW_WIDTH / 2 - 10;
	m_NextColorRectangleBoundary.y = 20;
	m_NextColorRectangleBoundary.width = 20;
	m_NextColorRectangleBoundary.height = 20;
	bool m_NextRemove = false;
	uint8_t m_CurrentColor[4] = { 255, 0, 0, 255 };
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
					SDL_GetMouseState(&m_MousePosition[0], &m_MousePosition[1]);
				}
				if (m_Event.type == SDL_EVENT_MOUSE_MOTION)
				{
					m_MousePosition[0] = m_Event.motion.x;
					m_MousePosition[1] = m_Event.motion.y;
				}
			}
			if (m_Event.type == SDL_EVENT_QUIT)
			{
				break;
			}
		}
		// clear screen
		{
			for (uint32_t y = 0; y < WINDOW_HEIGHT; y++)
			{
				for (uint32_t x = 0; x < WINDOW_WIDTH; x++)
				{
					game_SetPixel(x, y, false);
				}
			}
		}
		// check input
		{
			if (m_LeftMouseUp)
			{
				uint32_t m_ClickedX;
				uint32_t m_ClickedY;
				if (m_MousePosition[0] >= 0 && m_MousePosition[0] <= WINDOW_WIDTH / 3)
				{
					m_ClickedX = 0;
				}
				else if (m_MousePosition[0] > WINDOW_WIDTH / 3 && m_MousePosition[0] <= WINDOW_WIDTH / 3 + WINDOW_WIDTH / 3)
				{
					m_ClickedX = 1;
				}
				else if (m_MousePosition[0] > WINDOW_WIDTH / 3 + WINDOW_WIDTH / 3 && m_MousePosition[0] <= WINDOW_WIDTH)
				{
					m_ClickedX = 2;
				}
				else 
				{
					m_ClickedX = 3;
				}
				if (m_ClickedX != 3)
				{
					if (m_MousePosition[1] >= 0 && m_MousePosition[1] <= WINDOW_HEIGHT / 3)
					{
						m_ClickedY = 0;
					}
					else if (m_MousePosition[1] > WINDOW_HEIGHT / 3 && m_MousePosition[1] <= WINDOW_HEIGHT / 3 + WINDOW_HEIGHT / 3)
					{
						m_ClickedY = 1;
					}
					else if (m_MousePosition[1] > WINDOW_HEIGHT / 3 + WINDOW_HEIGHT / 3 && m_MousePosition[1] <= WINDOW_HEIGHT)
					{
						m_ClickedY = 2;
					}
					else
					{
						m_ClickedY = 3;
					}
				}
				if (m_ClickedY != 3 && m_ClickedX != 3)
				{
					if (!m_NextRemove)
					{
						if (m_GridFilled[m_ClickedX][m_ClickedY])
						{
							m_GridFilled[m_ClickedX][m_ClickedY] = GRID_STATE_BLACK;
						}
						else
						{
							if (m_CurrentColor[1] == 255)
							{
								m_GridFilled[m_ClickedX][m_ClickedY] = GRID_STATE_GREEN;
								m_CurrentColor[0] = 255;
								m_CurrentColor[1] = 0;
							}
							else
							{
								m_GridFilled[m_ClickedX][m_ClickedY] = GRID_STATE_RED;
								m_CurrentColor[0] = 0;
								m_CurrentColor[1] = 255;
							}
						}
					}
					if (m_NextRemove)
					{
						memset(&m_GridFilled, 0, sizeof(m_GridFilled));
						m_NextRemove = false;
					}
				}
			}
		}
		// draw rectangle
		{
			for (uint32_t y = 0; y < 3 /* 3x3 grid */; y++)
			{
				for (uint32_t x = 0; x < 3 /* 3x3 grid */; x++)
				{
					if (m_GridFilled[x][y] == GRID_STATE_RED)
					{
						uint8_t m_GridColor[4] = { 255, 0, 0, 255 };
						game_DrawRectangleFillColor(m_GridBorders[x][y], m_GridColor);
					}
					else if (m_GridFilled[x][y] == GRID_STATE_GREEN)
					{
						uint8_t m_GridColor[4] = { 0, 255, 0, 255 };
						game_DrawRectangleFillColor(m_GridBorders[x][y], m_GridColor);
					}
				}
			}
		}
		// draw grid
		{
			for (uint32_t y = 0; y < 3 /* 3x3 grid */; y++)
			{
				for (uint32_t x = 0; x < 3 /* 3x3 grid */; x++)
				{
					game_DrawRectangleWireframe(m_GridBorders[x][y], true);
				}
			}
		}
		// draw color rectangle
		{
			if (m_CurrentColor[1] != 255)
			{
				uint8_t m_NextColor[4] = { 255, 0, 0, 255 };
				game_DrawRectangleFillColor(m_NextColorRectangleBoundary, m_NextColor);
			}
			else
			{
				uint8_t m_NextColor[4] = { 0, 255, 0, 255 };
				game_DrawRectangleFillColor(m_NextColorRectangleBoundary, m_NextColor);
			}
			game_DrawRectangleWireframe(m_NextColorRectangleBoundary, false);
		}
		// win checking
		{
			if (!m_NextRemove)
			{
				bool m_GridRed[3][3] = { false };
				bool m_GridGreen[3][3] = { false };
				for (uint32_t y = 0; y < 3 /* 3x3 grid */; y++)
				{
					for (uint32_t x = 0; x < 3 /* 3x3 grid */; x++)
					{
						if (m_GridFilled[x][y] == GRID_STATE_GREEN)
						{
							m_GridGreen[x][y] = true;
						}
						else if (m_GridFilled[x][y] == GRID_STATE_RED)
						{
							m_GridRed[x][y] = true;
						}
					}
				}
				bool m_Broke = false;
				for (uint32_t y = 0; y < 3 /* 3x3 grid */; y++)
				{
					for (uint32_t x = 0; x < 3 /* 3x3 grid */; x++)
					{
						if (game_CheckWin(x, y, GRID_STATE_RED) && !m_Broke)
						{
							printf("win for red\n");
							m_NextRemove = true;
							m_Broke = true;
							break;
						}
						if (game_CheckWin(x, y, GRID_STATE_GREEN) && !m_Broke)
						{
							printf("win for green\n");
							m_NextRemove = true;
							break;
						}
					}
				}
			}
		}
		SDL_UpdateWindowSurface(p_Window);
	}
	SDL_DestroyWindow(p_Window);
	SDL_Quit();
}
