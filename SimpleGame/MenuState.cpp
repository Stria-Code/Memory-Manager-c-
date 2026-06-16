#include "MenuState.h"
#include "Engine.h"
#include "InputManager.h"
#include "Game.h"

MenuState* MenuState::instance = nullptr;

MenuState* MenuState::GetInstance()
{
	if (instance == nullptr)
	{
		instance = new MenuState();
	}

	return instance;
}

MenuState::MenuState()
{

}

MenuState::~MenuState()
{
}

void MenuState::GameStateUpdate(Game* game)
{
	//if (!game->GetCurrentState())
	//{
	//	game->ChangeState(this);
	//}

	Engine::GetInstance()->SetMenuCondition(true);

	if (InputManager::GetInstance()->IsKeyPressed(ENTER))
	{
		Engine::GetInstance()->SetMenuCondition(false);
		game->Restart();
		game->ChangeState(PlayingState::GetInstance());
	}
}
