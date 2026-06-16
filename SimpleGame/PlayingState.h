#pragma once
#include "IGameState.h"

class Engine; class InputManager; class GameOverState; class Player; class InstrumenationProfiler;
class PlayingState : public IGameState
{

public:

	static PlayingState* GetInstance();

	void GameStateUpdate(Game* game) override;

private:

	PlayingState();
	~PlayingState();

	static PlayingState* instance;
	Game* game;
};

