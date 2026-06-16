#pragma once
#include <iostream>
#include <fstream>

class PacketsToLog;
class Logger
{
public:

	Logger();
	~Logger();

	void Log(std::string message);
	void LogProfilerPacket(std::string functionName);

private:

	std::ofstream file;
	float totalProgramExecutionTime;
};


