#pragma once
#include "IEntity.h"

class Engine;
class Gap : public IEntity
{
public:

	Gap();
	~Gap();
	void Update() override;
	void MoveEntity() override;
	bool GetScored();
	void ResetScored();
	void SetScoredTrue();

private:

	int gapMovementSpeed;
	bool scored;
};


