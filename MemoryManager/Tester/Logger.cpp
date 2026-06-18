#include "Logger.h"

Logger::Logger()
{
	file.open("Log.txt");
}

Logger::~Logger()
{
	file.close();
}

//Logging function for output and file writing
void Logger::Log(std::string message)
{
	std::cout << message << std::endl << std::endl;
	file << message << std::endl << std::endl;
}
