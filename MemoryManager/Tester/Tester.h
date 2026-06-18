#pragma once
#include <chrono>
 
class MemoryManager; class Logger;
class Tester
{

public:

	Tester();
	~Tester();

	void StartTimer();
	void StopTimer();
	float OutputTimerInMilliseconds();

	void TestForAllocatedMemory();
	void TestForRemainingMemory();

	//Performance Tests
	void TestTimeForSingularAllocationAndDeallocation();
	void TestTimeForLightBulkAllocationAndDeallocation();
	void TestTimeForHeavyBulkAllocation();

	//Stress Tests
	void TestZeroByteAllocation();
	void TestMaximumAllocation();

	void TestDoubleDeallocation();
	void TestInvalidDeallocation();
	void TestTimeForRandomAllocationAndDeallocation();
	void TestForContinuousAllocationAndDeallocation();


private:

	Logger* logger;
	std::chrono::steady_clock::time_point startTime;
	std::chrono::steady_clock::time_point endTime;
};

