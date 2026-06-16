#ifdef _DEBUG

#include "InstrumentationProfiler.h"
#include "ProfilePacket.h"
#include "PacketsToLog.h"
#include "iostream"


InstrumentationProfiler::InstrumentationProfiler(std::string name)
{
	functionName = name;
	timeDifference = 0;

	//starts timer in the constructor
	startTime = std::chrono::steady_clock::now();
}


InstrumentationProfiler::~InstrumentationProfiler()
{
	//ends timer in the destructor
	endTime = std::chrono::steady_clock::now();

	//gets the time difference
	timeDifference = std::chrono::duration<float, std::milli>(endTime - startTime).count();

	//creates a packet with the name of the function the profiler is used on and the time diff
	ProfilePacket* packet = new ProfilePacket(functionName, timeDifference);

	//adds the packet to the map
	PacketsToLog::GetInstance()->AddToMap(packet);
	delete packet;
}

#endif