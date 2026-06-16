#pragma once
#include "IEntity.h"


class TopBlocker : public IEntity
{
public:
	TopBlocker();
	~TopBlocker();
	void Update() override;
	void MoveEntity() override;

private:

	int blockerMovementSpeed;

};

