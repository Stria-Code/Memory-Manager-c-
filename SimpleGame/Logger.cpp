#include "Logger.h"
#include "PacketsToLog.h"
#include <map>
#include <algorithm>


Logger::Logger()
{
	file.open("Log.txt");
	totalProgramExecutionTime = 0;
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


#ifdef _DEBUG

void Logger::LogProfilerPacket(std::string functionName)
{

	//cache the instance to a map
	std::map<std::string, std::vector<float>> mapOfPackets;
	mapOfPackets = PacketsToLog::GetInstance()->GetMap();

	//create an iterator to find the function name in the map
	std::map<std::string, std::vector<float>>::iterator it;
	it = mapOfPackets.find(functionName);

	//if there's no name of that function in the map return
	if (it == mapOfPackets.end())
	{
		std::cout << "No data for function: " << functionName << std::endl;
		return;
	}

	//it->second gets the values from the map/it->first gets the keys from the map
	std::vector<float>& times = it->second;
	float totalTime = 0;
	float middleTime = 0;
	float minimumTime = 0;
	float maximumTime = 0;
	float median = 0;


	if (functionName == "Program")
	{
		for (float t : times)
		{
			totalProgramExecutionTime += t;
		}

		//sorting algorithm to find the median
		std::vector<float> sorted = times;
		std::sort(sorted.begin(), sorted.end());

		//calculates median
		median = sorted[sorted.size() / 2];

		//gets the average time by divinding the total time by the size of the vector
		float averageTime = totalProgramExecutionTime / mapOfPackets[functionName].size();

		//gets the minimum and maximum elements of the vector
		minimumTime = *std::min_element(times.begin(), times.end());
		maximumTime = *std::max_element(times.begin(), times.end());

		//output functions
		std::cout << "------------" << functionName << "------------" << std::endl;
		std::cout << "Total time taken to execute the program was: " << totalProgramExecutionTime << " milliseconds" << std::endl;
		std::cout << "Average time taken to execute the program was: " << averageTime << " milliseconds" << std::endl;
		std::cout << "The median time for the program's execution was: " << median << " milliseconds" << std::endl;
		std::cout << "The minimum time taken to execute the program was: " << minimumTime << " milliseconds" << std::endl;
		std::cout << "The maximum time taken to execute this program was: " << maximumTime << " milliseconds" << std::endl;
		std::cout << "----------------------------------------------" << std::endl << std::endl << std::endl;
	}
	else
	{
		//adds all the times from the function executions along the program to a totalTime
		for (float t : times)
		{
			totalTime += t;
		}

		//calculates the percentage that the total time of each individual function makes out of the total execution time of the whole program
		float percentageValue = (totalTime / totalProgramExecutionTime) * 100.0f;

		//sorting algorithm to find the median
		std::vector<float> sorted = times;
		std::sort(sorted.begin(), sorted.end());

		//calculates median
		median = sorted[sorted.size() / 2];

		//gets the average time by divinding the total time by the size of the vector
		float averageTime = totalTime / mapOfPackets[functionName].size();

		//gets the minimum and maximum elements of the vector
		minimumTime = *std::min_element(times.begin(), times.end());
		maximumTime = *std::max_element(times.begin(), times.end());

		//output functions
		std::cout << "------------" << functionName << "------------" << std::endl;
		std::cout << "###" << std::endl;
		std::cout << "Total time taken to execute this function accross the whole duration of the program was: " << totalTime << " milliseconds" << std::endl;
		std::cout << "###" << std::endl;
		std::cout << "This measures " << percentageValue << " % of the whole program execution time" << std::endl;
		std::cout << "###" << std::endl;
		std::cout << "Average time taken to execute this function was: " << averageTime << " milliseconds" << std::endl;
		std::cout << "###" << std::endl;
		std::cout << "The median time for this function's execution was: " << median << " milliseconds" << std::endl;
		std::cout << "###" << std::endl;
		std::cout << "The minimum time taken to execute this function was: " << minimumTime << " milliseconds" << std::endl;
		std::cout << "###" << std::endl;
		std::cout << "The maximum time taken to execute this function was: " << maximumTime << " milliseconds" << std::endl;
		std::cout << "###" << std::endl;
		std::cout << "----------------------------------------------" << std::endl << std::endl << std::endl;
	}
}

#endif
