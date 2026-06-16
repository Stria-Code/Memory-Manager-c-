#pragma once
#include <vector>
#include <chrono>
#include "NewOverride.h"
#include "Transform.h"
#include "IGameState.h"
#include "MenuState.h"

class Engine; class IEntity; class InputManager; class Player; class Gap; class BottomBlocker; class TopBlocker; class InstrumentationProfiler;
class Game : public NewOverride
{
public:
	Game();
	~Game();


	void GameUpdate();
	void ChangeState(IGameState* state);
	IGameState* GetCurrentState();
	void Restart();
	void SpawnObstacles();
	void MoveObstacles();
	int GetScore();
	void UpdateScore();
	bool CheckPlayerCollision();
	Player* GetPlayer();

private:

	bool CheckCollision(const Transform* a, const Transform* b);

	Player* player;

	TopBlocker* topPool;
	BottomBlocker* bottomPool;
	Gap* gapPool;

	int score;
	bool isMenuActive;

	IGameState* currentState;
	
	std::chrono::steady_clock::time_point lastSpawn;
};

