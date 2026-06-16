#include "BottomBlocker.h"
#include "Engine.h"

BottomBlocker::BottomBlocker()
{
	blockerMovementSpeed = 4;
}

BottomBlocker::~BottomBlocker()
{
}

void BottomBlocker::Update()
{
}

void BottomBlocker::MoveEntity()
{
	this->SetX(this->GetX() + this->GetSpeed());
}