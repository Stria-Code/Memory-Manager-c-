#pragma once
#include <iostream>
#include <fstream>

class Logger
{
public:

	Logger();
	~Logger();

	void Log(std::string message);

private:

	std::ofstream file;
};

