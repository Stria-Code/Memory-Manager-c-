#pragma once
#include "IGameState.h"
#include "PlayingState.h"


class Engine; class InputManager;
class GameOverState : public IGameState
{
public:

	static GameOverState* GetInstance();

	void GameStateUpdate(Game* game) override;

private:

	GameOverState();
	~GameOverState();

	static GameOverState* instance;
	Game* game;
};


