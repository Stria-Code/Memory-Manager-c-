#include "Engine.h"
#include "Game.h"
#include <ctime>
#include "MemoryManager.h"
#include "InstrumentationProfiler.h"
#include "Logger.h"


int main(int argc, char* argv[])
{
	{
#ifdef _DEBUG

		InstrumentationProfiler timer("Program");

#endif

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
	}

#ifdef _DEBUG
	Logger log;

	MemoryManager::GetInstance()->FragmentationProfiler();

	log.LogProfilerPacket("Program");
    log.LogProfilerPacket("EngineInit");
	log.LogProfilerPacket("EngineUpdate");
	log.LogProfilerPacket("GameUpdate");
	log.LogProfilerPacket("RenderMenuScreen");
	log.LogProfilerPacket("RenderLoseScreen");
	log.LogProfilerPacket("MoveEntity");
	log.LogProfilerPacket("SpawnObstacles");
	log.LogProfilerPacket("MoveObstacles");
	log.LogProfilerPacket("ChangeState");
	log.LogProfilerPacket("RenderObstacles");
	log.LogProfilerPacket("RenderText");
	log.LogProfilerPacket("EventManager");
	log.LogProfilerPacket("RenderClear");
	log.LogProfilerPacket("RenderFill");
	log.LogProfilerPacket("RenderPresent");
	log.LogProfilerPacket("SDL_Delay");

#endif
	return 0;
}