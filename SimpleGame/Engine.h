#pragma once
#include "SDLInitialize.h"
#include "NewOverride.h"
#include <vector>

//Engine singleton pattern
struct Transform; class InputManager; class InstrumentationProfiler;
class Engine : public NewOverride
{
public:

	static Engine* GetInstance();

	void EngineInit();
	SDL_FRect* ConvertPlayerToSdlRect(float x, float y, float w, float h);
	SDL_FRect ConvertToSdlRect(Transform t);
	bool GetIsRunning();
	void EngineUpdate();
	//bool CheckCollision(SDL_FRect* playerRect);
	//bool CheckGapCollision(SDL_FRect* playerRect);
	void RenderObstacles();
	void SetText(std::string textToSet);
	//void RenderPlayer(const Transform* t);
	void RenderText(const std::string& text);
	float GetDeltaTime();
	void EventManager();
	void RegisterTransform(const Transform* t, bool shouldRender);
	void UnregisterTransform(const Transform* t);
	void SetLoseCondition(bool shouldLose);
	void SetMenuCondition(bool shouldRenderMenu);

private:
	Engine();
	~Engine();

	void RenderMenuScreen();
	void RenderLoseScreen();

	static Engine* instance;

	//bool CheckCollision_Internal(SDL_FRect* playerRect, std::vector<const Transform*> searchRange);

	bool isRunning;
	SDLInitialize sdl;
	SDL_Event event;
	SDL_Renderer* render;
	SDL_Surface* textSurface;
	SDL_Texture* menuTexture;
	SDL_Texture* loseTexture;
	SDL_Texture* textTexture;
	TTF_Font* font;
	SDL_FRect* playerRect;
	std::string text;
	std::vector<const Transform*> obsRects;
	std::vector<const Transform*> obsGapsRects;
	float lastTime;
	bool loseCondition;
	bool menuCondition;

};

