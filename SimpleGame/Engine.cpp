#include "Engine.h"
#include "Transform.h"
#include "InputManager.h"

Engine* Engine::instance = nullptr;

Engine::Engine()
{
}

Engine::~Engine()
{
	delete playerRect;
	delete render;
	delete font;
	obsRects.clear();
	obsGapsRects.clear();
}

//Menu and Lose Screen Rendering functions
void Engine::RenderMenuScreen()
{

	SDL_Surface* menuSurface = SDL_LoadBMP("Assets/MenuScreen.bmp");

	if (!menuSurface)
	{
		std::cout << "Surface failed: " << SDL_GetError() << std::endl;
		return;
	}

	SDL_Texture* menuTexture = SDL_CreateTextureFromSurface(render, menuSurface);

	SDL_DestroySurface(menuSurface);

	SDL_RenderTexture(render, menuTexture, NULL, NULL);
	SDL_DestroyTexture(menuTexture);
}

void Engine::RenderLoseScreen()
{

	SDL_Surface* loseSurface = SDL_LoadBMP("Assets/LoseScreen.bmp");

	if (!loseSurface)
	{
		std::cout << "Surface failed: " << SDL_GetError() << std::endl;
		return;
	}

	SDL_Texture* loseTexture = SDL_CreateTextureFromSurface(render, loseSurface);

	SDL_DestroySurface(loseSurface);

	SDL_RenderTexture(render, loseTexture, NULL, NULL);
	SDL_DestroyTexture(loseTexture);

}

//Singleton instance
Engine* Engine::GetInstance()
{
	if (instance == nullptr)
	{
		instance = new Engine();
	}

	return instance;
}

//Initializer function
void Engine::EngineInit()
{

	playerRect = new SDL_FRect{ 50.0f, 50.0f, 50.0f, 50.0f };
	text = "score: ";
	sdl.SDLInit();
	sdl.SDLCreateWindow();
	render = sdl.SDLCreateRenderer();
	font = sdl.SDLCreateFont();
	isRunning = true;
	lastTime = SDL_GetTicks();
	loseCondition = false;

}

SDL_FRect* Engine::ConvertPlayerToSdlRect(float x, float y, float w, float h)
{
	playerRect->x = x;
	playerRect->y = y;
	playerRect->w = w;
	playerRect->h = h;

	return playerRect;
}

SDL_FRect Engine::ConvertToSdlRect(Transform t)
{
	SDL_FRect rect;

	rect.x = t.x;
	rect.y = t.y;
	rect.w = t.w;
	rect.h = t.h;

	return rect;
}


bool Engine::GetIsRunning()
{
	return isRunning;
}

void Engine::EngineUpdate()
{

	EventManager();

	SDL_SetRenderDrawColor(render, 0, 0, 0, 255);
	SDL_RenderClear(render);

	SDL_SetRenderDrawColor(render, 255, 0, 0, 255);
	SDL_RenderFillRect(render, playerRect);

	RenderObstacles();
	RenderText(text, 0, 0);


	if (menuCondition)
	{
		RenderMenuScreen();
	}

	//clear vectors if game restarted
	if (loseCondition)
	{
		RenderLoseScreen();
		obsRects.clear();
		obsGapsRects.clear();
		loseCondition = false;
	}


	SDL_RenderPresent(render);
	SDL_Delay(16);
}


void Engine::RenderObstacles()
{
	for (const Transform* rect : obsRects)
	{
		SDL_SetRenderDrawColor(render, 0, 200, 200, 255);
		SDL_FRect tempRect = ConvertToSdlRect(*rect);
		SDL_RenderFillRect(render, &tempRect);
	}
}

void Engine::SetText(std::string textToSet)
{
	text = textToSet;
}


//function for text rendering
void Engine::RenderText(const std::string& text, float x, float y)
{
	SDL_Color white = { 255, 255, 255, 255 };
	SDL_Surface* textSurface = TTF_RenderText_Solid(font, text.c_str(), text.length(), white);
	if (!textSurface)
	{
		std::cout << "TTF_RenderText_Solid failed: " << SDL_GetError() << std::endl;
		return;
	}

	SDL_Texture* textTexture = SDL_CreateTextureFromSurface(render, textSurface);
	if (!textTexture)
	{
		std::cout << "SDL_CreateTextureFromSurface failed: " << SDL_GetError() << std::endl;
		SDL_DestroySurface(textSurface);
		return;
	}

	SDL_FRect textRect = { x, y, textSurface->w, textSurface->h };
	SDL_RenderTexture(render, textTexture, nullptr, &textRect);

	SDL_DestroySurface(textSurface);
	SDL_DestroyTexture(textTexture);
}

//deltatime calculation
float Engine::GetDeltaTime()
{
	float deltaTime = (SDL_GetTicks() - lastTime) * (60 / 1000.0f);

	lastTime = static_cast<float>(SDL_GetTicks());

	return deltaTime;

}

//event manager for keeping track of key presses
void Engine::EventManager()
{
	if (SDL_PollEvent(&event))
	{
		if (event.type == SDL_EVENT_QUIT)
		{
			isRunning = false;
		}
		else if (event.type == SDL_EVENT_KEY_DOWN)
		{
			switch (event.key.key)
			{
			case SDLK_ESCAPE:

				InputManager::GetInstance()->SetKeyDown(ESCAPE, true);
				isRunning = false;
				break;

			case SDLK_SPACE:

				InputManager::GetInstance()->SetKeyDown(SPACE, true);
				break;

			case SDLK_RETURN:

				InputManager::GetInstance()->SetKeyDown(ENTER, true);
				break;

			case SDLK_R:

				InputManager::GetInstance()->SetKeyDown(R, true);
			}

		}
		else if (event.type == SDL_EVENT_KEY_UP)
		{
			switch (event.key.key)
			{
			case SDLK_ESCAPE:

				InputManager::GetInstance()->SetKeyDown(ESCAPE, false);
				break;

			case SDLK_SPACE:

				InputManager::GetInstance()->SetKeyDown(SPACE, false);
				break;

			case SDLK_RETURN:

				InputManager::GetInstance()->SetKeyDown(ENTER, false);
				break;

			case SDLK_R:

				InputManager::GetInstance()->SetKeyDown(R, false);
			}
		}
	}
}

//registers objects transforms into vectors
void Engine::RegisterTransform(const Transform* t, bool shouldRender)
{
	if (shouldRender)
	{
		obsRects.push_back(t);
	}
	else
	{
		obsGapsRects.push_back(t);
	}
}

void Engine::UnregisterTransform(const Transform* t)
{
	//takes out vector elements if they are not used anymore
	std::vector<const Transform*>::iterator it = std::find(obsRects.begin(), obsRects.end(), t);
	if (it != obsRects.end())
	{
		obsRects.erase(it);
	}

	std::vector<const Transform*>::iterator itGap = std::find(obsGapsRects.begin(), obsGapsRects.end(), t);
	if (itGap != obsGapsRects.end())
	{
		obsGapsRects.erase(itGap);
	}
}

void Engine::SetLoseCondition(bool shouldLose)
{
	loseCondition = shouldLose;
}

void Engine::SetMenuCondition(bool shouldRenderMenu)
{
	menuCondition = shouldRenderMenu;
}