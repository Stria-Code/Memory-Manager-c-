#include "PlayingState.h"
#include "Engine.h"
#include "Game.h"
#include "InputManager.h"
#include "GameOverState.h"
#include "Player.h"
#include "Gap.h"
#include "BottomBlocker.h"
#include "TopBlocker.h"
#include "InstrumentationProfiler.h"
#include <string>

PlayingState* PlayingState::instance = nullptr;

PlayingState* PlayingState::GetInstance()
{
	if (instance == nullptr)
	{
		instance = new PlayingState();
	}

	return instance;
}

PlayingState::PlayingState()
{
}

PlayingState::~PlayingState()
{
}

void PlayingState::GameStateUpdate(Game* game)
{
#ifdef _DEBUG

	InstrumentationProfiler time("GameStateUpdate PlayingState");

#endif

	{
#ifdef _DEBUG

		InstrumentationProfiler time("SetText");

#endif

		Engine::GetInstance()->SetText("Score: " + std::to_string(game->GetScore()));
	}

	Player* player = game->GetPlayer();

	if (player)
	{
#ifdef _DEBUG

		InstrumentationProfiler time("MoveEntity");

#endif
		player->MoveEntity();
	}
	

	{
#ifdef _DEBUG

		InstrumentationProfiler time("SpawnObstacles");

#endif

		game->SpawnObstacles();
	}

	{
#ifdef _DEBUG

		InstrumentationProfiler time("MoveObstacles");

#endif

		game->MoveObstacles();
	}

	if (game->CheckPlayerCollision())
	{
#ifdef _DEBUG

		InstrumentationProfiler time("ChangeState");

#endif

		game->ChangeState(GameOverState::GetInstance());
	}
}