#include "Gap.h"

Gap::Gap()
{
	gapMovementSpeed = 4;
	scored = false;
}

Gap::~Gap()
{

}

void Gap::Update()
{

}

void Gap::MoveEntity()
{
	this->SetX(this->GetX() + this->GetSpeed());
}

bool Gap::GetScored()
{
	return scored;
}

void Gap::ResetScored()
{
	scored = false;
}

void Gap::SetScoredTrue()
{
	scored = true;
}
