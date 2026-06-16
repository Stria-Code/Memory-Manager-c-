#pragma once

class Game;
class IGameState
{
public:
	virtual ~IGameState() = default;
	virtual void GameStateUpdate(Game* game) = 0;

private:
};

