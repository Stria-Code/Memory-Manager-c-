#ifdef _DEBUG

#pragma once
#include <chrono>
#include <string>


class ProfilePacket; class PacketsToLog;
class InstrumentationProfiler
{
public:


	InstrumentationProfiler(std::string name);
	~InstrumentationProfiler();


private:

	std::chrono::steady_clock::time_point startTime;
	std::chrono::steady_clock::time_point endTime;
	float timeDifference;
	std::string functionName;
};

#endif