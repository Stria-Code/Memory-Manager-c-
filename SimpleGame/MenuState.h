#pragma once
#include "IGameState.h"
#include "PlayingState.h"

class Engine; class InputManager;
class MenuState : public IGameState
{
public:

	static MenuState* GetInstance();

	void GameStateUpdate(Game* game) override;

private:

	MenuState();
	~MenuState();

	static MenuState* instance;
	Game* game;
};

