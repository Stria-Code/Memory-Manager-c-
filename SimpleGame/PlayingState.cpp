#include "PlayingState.h"
#include "Engine.h"
#include "Game.h"
#include "InputManager.h"
#include "GameOverState.h"
#include "Player.h"
#include "Gap.h"
#include "BottomBlocker.h"
#include "TopBlocker.h"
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
	//Functionality for the playing state
	//Displays score, moves and spawns entities and checks for collision

	Engine::GetInstance()->SetText("Score: " + std::to_string(game->GetScore()));
	

	Player* player = game->GetPlayer();

	if (player)
	{
		player->MoveEntity();
	}

	game->SpawnObstacles();
	game->MoveObstacles();
	
	if (game->CheckPlayerCollision())
	{
		game->ChangeState(GameOverState::GetInstance());
	}
}