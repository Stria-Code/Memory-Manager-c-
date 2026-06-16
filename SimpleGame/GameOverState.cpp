#include "GameOverState.h"
#include "Engine.h"
#include "InputManager.h"
#include "Game.h"

GameOverState* GameOverState::instance = nullptr;

GameOverState* GameOverState::GetInstance()
{
	if (instance == nullptr)
	{
		instance = new GameOverState();
	}

	return instance;
}

GameOverState::GameOverState()
{
}

GameOverState::~GameOverState()
{
}

void GameOverState::GameStateUpdate(Game* game)
{
	Engine::GetInstance()->SetLoseCondition(true);

	if (InputManager::GetInstance()->IsKeyPressed(R))
	{
		Engine::GetInstance()->SetMenuCondition(false);
		game->Restart();
		game->ChangeState(PlayingState::GetInstance());
	}
}
