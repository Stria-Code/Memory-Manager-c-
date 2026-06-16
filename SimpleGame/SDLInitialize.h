#pragma once
#include "SDL.h"
#include "SDL_ttf.h"
#include "iostream"

//class for initializing and deleting all sdl main functions
class SDLInitialize
{
public:
	SDLInitialize();
	~SDLInitialize();

	int SDLInit();
	SDL_Window* SDLCreateWindow();
	SDL_Renderer* SDLCreateRenderer();
	TTF_Font* SDLCreateFont();
	
private:

	SDL_Window* window;
	SDL_Renderer* renderer;
	TTF_Font* font;
};

