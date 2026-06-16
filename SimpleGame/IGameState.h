#pragma once
#include "NewOverride.h"

class Game;
class IGameState : public NewOverride
{
public:
	virtual ~IGameState() = default;
	virtual void GameStateUpdate(Game* game) = 0;

private:
};

