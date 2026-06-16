#include "Engine.h"
#include "Game.h"
#include <ctime>


int main(int argc, char* argv[])
{
	srand(time(NULL));
	Engine* e = Engine::GetInstance();
	Game* g = new Game();
	e->EngineInit();


	while (e->GetIsRunning())
	{
		e->EngineUpdate();
		g->GameUpdate();
	}

	delete g;
	return 0;
}