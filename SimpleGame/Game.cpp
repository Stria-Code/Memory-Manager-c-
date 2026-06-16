#include "Game.h"
#include "Engine.h"
#include "IEntity.h"
#include "InputManager.h"
#include "Player.h"
#include "Gap.h"
#include "TopBlocker.h"
#include "BottomBlocker.h"
#include "InstrumentationProfiler.h"
#include <cstdlib>
#include <string>

const int BLOCKER_POOL_SIZE = 3;

Game::Game()
{
	score = 0;

	//sets first state as the menu so the game knows where to start
	currentState = MenuState::GetInstance();
	lastSpawn = std::chrono::steady_clock::now();
	isMenuActive = true;

	//create arrays for each obstacle
	player = new Player();
    topPool = new TopBlocker[BLOCKER_POOL_SIZE];
	bottomPool = new BottomBlocker[BLOCKER_POOL_SIZE] ;
	gapPool = new Gap[BLOCKER_POOL_SIZE];

	//initializez them to false in the set active function
	for (int i = 0; i < BLOCKER_POOL_SIZE; i++)
	{
		topPool[i].SetActive(false);
		bottomPool[i].SetActive(false);
		gapPool[i].SetActive(false);
	}
}

Game::~Game()
{
	delete player;
	delete[] topPool;
	delete[] bottomPool;
	delete[] gapPool;
}

void Game::GameUpdate()
{
#ifdef _DEBUG

	InstrumentationProfiler time("GameUpdate");

#endif
	
	//Gives the IGameState interface this Game class as an object
	if (currentState)
	{
		currentState->GameStateUpdate(this);
	}
}

void Game::ChangeState(IGameState* state)
{
	currentState = state;
}

IGameState* Game::GetCurrentState()
{
	return currentState;
}

bool Game::CheckCollision(const Transform* a, const Transform* b)
{
	//AABB collision check for 2 transforms
	return (a->x < b->x + b->w && a->x + a->w > b->x && a->y < b->y + b->h && a->y + a->h > b->y);
}

bool Game::CheckPlayerCollision()
{
	const Transform* playerT = player->GetTransform();

	// Check against top pipes, bottom pipes and gap against player
	for (int i = 0; i < BLOCKER_POOL_SIZE; ++i)
	{
		if (CheckCollision(playerT, topPool[i].GetTransform()))
		{
			//std::cout << "Hit top pipe!" << std::endl;
			return true;
		}

		if (CheckCollision(playerT, bottomPool[i].GetTransform()))
		{
			//std::cout << "Hit bottom pipe!" << std::endl;
			return true;
		}

		if (CheckCollision(playerT, gapPool[i].GetTransform()))
		{
			Engine::GetInstance()->UnregisterTransform(gapPool[i].GetTransform());

			//updates score

			if (!gapPool[i].GetScored())
			{
				gapPool[i].SetScoredTrue();

				UpdateScore();
				//std::cout << "Through gap!" << std::endl;
			}

			return false;
		}
	}

	return false;
}

Player* Game::GetPlayer()
{
	return player;
}

void Game::SpawnObstacles()
{
	//calculates time between obstacle spawns
	std::chrono::steady_clock::time_point now = std::chrono::steady_clock::now();
	float durationBetweenRelocations = std::chrono::duration<float>(now - lastSpawn).count();

	//if below 2 seconds return
	if (durationBetweenRelocations < 2)
	{
		return;
	}

	lastSpawn = now;

	//For each element of each array
	for (int i = 0; i < BLOCKER_POOL_SIZE; ++i)
	{
		//Check against only of the the elements because they all behave the same, should all be active/inactive at the same time
		if (!gapPool[i].IsActive())
		{
			//Calculations for object positioning on the y axis
			float gapHeight = 200.0f;
			float minTopHeight = 100.0f;
			float maxTopHeight = 720.0f - gapHeight - minTopHeight;

			float topHeight = minTopHeight + (rand() % ((int)maxTopHeight - (int)minTopHeight + 1));
			float bottomHeight = 720.0f - topHeight - gapHeight;
			float bottomStartingPoint = 720.0f - bottomHeight;

			//Initializez the obstacles at their positions
			topPool[i].InitEntity(0.0f, 0.0f, 100.0f, topHeight, 4);
			bottomPool[i].InitEntity(0.0f, bottomStartingPoint, 100.0f, bottomHeight, 4);
			gapPool[i].InitEntity(0.0f, topHeight, 100.0f, gapHeight, 4);

			//Sets them active on screen
			topPool[i].SetActive(true);
			bottomPool[i].SetActive(true);
			gapPool[i].SetActive(true);

			//Function to reset the score each gap grants
			//This function was created with the intention of preventing the player to get multiple score points from a single gap while they are colliding.
			gapPool[i].ResetScored();

			//Registers the transforms into the engine vectors
			Engine::GetInstance()->RegisterTransform(gapPool[i].GetTransform(), false);
			Engine::GetInstance()->RegisterTransform(bottomPool[i].GetTransform(), true);
			Engine::GetInstance()->RegisterTransform(topPool[i].GetTransform(), true);

			break;
		}

    }
	
}

void Game::MoveObstacles()
{
	//Continuous movement of pipes and gaps towards the right side
	for (int i = 0; i < BLOCKER_POOL_SIZE; ++i)
	{
		if (!topPool[i].IsActive()) continue;

		topPool[i].MoveEntity();
		bottomPool[i].MoveEntity();
		gapPool[i].MoveEntity();

		if (topPool[i].GetX() > 1300)
		{
			//Sets them to inactive if outside screen boundaries

			topPool[i].SetActive(false);
			bottomPool[i].SetActive(false);
			gapPool[i].SetActive(false);

			//Unregisters their transforms as well so previous transforms don't just stack up into the vector
			Engine::GetInstance()->UnregisterTransform(topPool[i].GetTransform());
			Engine::GetInstance()->UnregisterTransform(bottomPool[i].GetTransform());
			Engine::GetInstance()->UnregisterTransform(gapPool[i].GetTransform());
		}
	}
}

int Game::GetScore()
{
	return score;
}

void Game::UpdateScore()
{
	score++;
}

void Game::Restart()
{
	//Initialize back to original form for game restart
	player->SetX(1200.0f);
	player->SetY(350.0f);

	score = 0;

	//Resets all obstacles and gaps at x pos 1500 (just a random position far enough outside of the screen), unregisters transforms and sets them to inactive
	for (int i = 0; i < BLOCKER_POOL_SIZE; i++)
	{
		topPool[i].SetActive(false);
		bottomPool[i].SetActive(false);
		gapPool[i].SetActive(false);

		Engine::GetInstance()->UnregisterTransform(topPool[i].GetTransform());
		Engine::GetInstance()->UnregisterTransform(bottomPool[i].GetTransform());
		Engine::GetInstance()->UnregisterTransform(gapPool[i].GetTransform());

		topPool[i].SetX(-500);
		bottomPool[i].SetX(-500);
		gapPool[i].SetX(-500);
	}

	//Restart spawn timer
	lastSpawn = std::chrono::steady_clock::now();
}

