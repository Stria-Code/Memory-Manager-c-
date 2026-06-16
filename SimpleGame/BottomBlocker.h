#pragma once
#include "IEntity.h"

class Engine;
class BottomBlocker : public IEntity
{
public:

	BottomBlocker();
	~BottomBlocker();
	void Update() override;
	void MoveEntity() override;

private:

	int blockerMovementSpeed;
};


