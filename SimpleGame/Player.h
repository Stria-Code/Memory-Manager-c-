#pragma once
#include "IEntity.h"

class InputManager; class Engine;
class Player : public IEntity
{
public:

	void Update() override;
	Player();
	~Player();
	void MoveEntity() override;

private:

	int playerFallingSpeed;
};

