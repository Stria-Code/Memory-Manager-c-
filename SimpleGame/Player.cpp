#include "Player.h"
#include "Engine.h"
#include "InputManager.h"
#include "Transform.h"

void Player::Update()
{
}

Player::Player()
{
	playerFallingSpeed = 3;
	this->InitEntity(1200.0f, 350.0f, 50.0f, 50.0f, playerFallingSpeed);
}

Player::~Player()
{
}

void Player::MoveEntity()
{
	float deltaTime = Engine::GetInstance()->GetDeltaTime();

	//move player upwards if user preses space / downwards if player doesn't press anything
	if (InputManager::GetInstance()->IsKeyPressed(SPACE))
	{
		float y = this->GetY() - (this->GetSpeed() * deltaTime);
		this->SetY(y);
	}
	else
	{
		float y = this->GetY() + (playerFallingSpeed * deltaTime);
		this->SetY(y);
	}

	//checks to ensure player doesn't leave screen border
	if (this->GetX() < 0.0f) this->SetX(0.0f);
	if (this->GetY() < 0.0f) this->SetY(0.0f);
	if (this->GetX() > 1250.0f) this->SetX(1250.0f);
	if (this->GetY() > 670.0f) this->SetY(670.0f);

	//convert to sdl rect in engine
	Engine::GetInstance()->ConvertPlayerToSdlRect(this->GetX(), this->GetY(), this->GetW(), this->GetH());

	//Engine::GetInstance()->RenderPlayer(player->GetTransform());
}
