#include "SDLInitialize.h"

//Constructor
SDLInitialize::SDLInitialize()
{
	font = nullptr;
	window = nullptr;
	renderer = nullptr;
}

//Destructor
SDLInitialize::~SDLInitialize()
{
	TTF_CloseFont(font);
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
}

int SDLInitialize::SDLInit()
{
	if (!SDL_Init(SDL_INIT_VIDEO))
	{
		std::cout << "SDL failed to initialize" << std::endl;
		return 1;
	}

	if (!TTF_Init())
	{
		std::cout << "SDL_ttf could not initialize: %s" << std::endl;
		return 1;
	}

	return 0;
}

SDL_Window* SDLInitialize::SDLCreateWindow()
{
	window = SDL_CreateWindow("Window", 1280, 720, NULL);

	if (!window)
	{
		std::cout << "SDL window failed to create" << std::endl;
	}

	return window;
}

SDL_Renderer* SDLInitialize::SDLCreateRenderer()
{
	renderer = SDL_CreateRenderer(window, 0);

	if (!renderer)
	{
		std::cout << "SDL renderer failed to create" << std::endl;
	}

	return renderer;
}

TTF_Font* SDLInitialize::SDLCreateFont()
{
	font = TTF_OpenFont("Assets/arial.ttf", 28);

	if (!font)
	{
		std::cout << "SDL font failed to create" << std::endl;
	}

	return font;
}
