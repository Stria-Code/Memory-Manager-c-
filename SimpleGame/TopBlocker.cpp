#include "TopBlocker.h"

TopBlocker::TopBlocker()
{
	blockerMovementSpeed = 4;
}

TopBlocker::~TopBlocker()
{
}

void TopBlocker::Update()
{
}

void TopBlocker::MoveEntity()
{
	this->SetX(this->GetX() + this->GetSpeed());
}
