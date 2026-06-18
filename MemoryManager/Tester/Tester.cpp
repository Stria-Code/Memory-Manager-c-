#include "Tester.h"
#include "Logger.h"
#include "MemoryManager.h"
#include <string>
#include <vector>
//#include <thread>

Tester::Tester()
{
	logger = new Logger();
}

Tester::~Tester()
{
	delete logger;
}

//Timer functions for starting the timer, stoping the timer and getting the difference between end and start
void Tester::StartTimer()
{
	startTime = std::chrono::steady_clock::now();
}

void Tester::StopTimer()
{
	endTime = std::chrono::steady_clock::now();
}

float Tester::OutputTimerInMilliseconds()
{
	return std::chrono::duration<float, std::milli>(endTime - startTime).count();
}



void Tester::TestForAllocatedMemory()
{
	logger->Log("-----TEST 1: CAN MEMORY MANAGER ALLOCATE?-----");

	void* a = MemoryManager::GetInstance()->Allocate(200);

	logger->Log("Allocating 200 bytes....");


	if (!a)
	{
		logger->Log("Allocation failed");
	}
	else
	{
		logger->Log("Allocation was a success");
	}

	MemoryManager::GetInstance()->Deallocate(a);

	std::cout << " " << std::endl;
}

void Tester::TestForRemainingMemory()
{
	logger->Log("-----TEST 2: DOES MEMORY MANAGER DEALLOCATE PROPERLY?-----");
	logger->Log("Remaining memory before allocation: " + std::to_string(MemoryManager::GetInstance()->GetRemainingMemory()));

	void* a = MemoryManager::GetInstance()->Allocate(1000);
	void* b = MemoryManager::GetInstance()->Allocate(2000);

	if (!a || !b)
	{
		logger->Log("Allocation failed");
	}

	logger->Log("Remaining memory after allocation: " + std::to_string(MemoryManager::GetInstance()->GetRemainingMemory()));

	MemoryManager::GetInstance()->Deallocate(a);
	MemoryManager::GetInstance()->Deallocate(b);

	logger->Log("Remaining memory after deallocation: " + std::to_string(MemoryManager::GetInstance()->GetRemainingMemory()));

	std::cout << " " << std::endl;

}

void Tester::TestTimeForSingularAllocationAndDeallocation()
{
	logger->Log("-----TEST 3: TIME IT TAKES FOR SINGULAR ALLOCATION/DEALLOCATION-----");

	StartTimer();

	void* a = MemoryManager::GetInstance()->Allocate(100);

	StopTimer();

	if (!a)
	{
		logger->Log("Allocation failed");
	}

	logger->Log("Time taken for singular allocation of 100000 bytes in milliseconds: " + std::to_string(OutputTimerInMilliseconds()));

	StartTimer();

	MemoryManager::GetInstance()->Deallocate(a);

	StopTimer();

	logger->Log("Time taken for singular deallocation of 100000 bytes in milliseconds: " + std::to_string(OutputTimerInMilliseconds()));

	std::cout << " " << std::endl;

	//MemoryManager::GetInstance()->FragmentationProfiler();


}

void Tester::TestTimeForLightBulkAllocationAndDeallocation()
{
	logger->Log("-----TEST 4: TIME IT TAKES FOR LIGHT BULK ALLOCATION/DEALLOCATION OF INTS-----");

	//Create array of 5000 elements
	constexpr int count = 5000;
	void* intsArray[count];

	StartTimer();

	for (int i = 0; i < count; i++)
	{
		//Allocate size of int for each element which is 4 bytes per element
		intsArray[i] = MemoryManager::GetInstance()->Allocate(sizeof(int));
		if (!intsArray[i])
		{
			logger->Log("Allocation failed at index " + std::to_string(i));
			break;
		}
	}

	StopTimer();

	logger->Log("Time taken for light bulk allocation of 5000 ints in milliseconds: " + std::to_string(OutputTimerInMilliseconds()));

	StartTimer();

	//Deallocate each element of the array
	for (int i = 0; i < count; i++)
	{
		try
		{
			MemoryManager::GetInstance()->Deallocate(intsArray[i]);
		}
		catch (std::exception e)
		{
			logger->Log(e.what());
		}
	}

	StopTimer();

	logger->Log("Time taken for light bulk deallocation of 5000 ints in milliseconds: " + std::to_string(OutputTimerInMilliseconds()));
	logger->Log("Remaining memory after deallocation: " + std::to_string(MemoryManager::GetInstance()->GetRemainingMemory()));

	std::cout << " " << std::endl;

	//MemoryManager::GetInstance()->FragmentationProfiler();


}

void Tester::TestTimeForHeavyBulkAllocation()
{
	logger->Log("-----TEST 5: TIME IT TAKES FOR HEAVY BULK ALLOCATION/DEALLOCATION-----");

	//Create array of 5000 elements
	constexpr int count = 5000;
	void* intsArray[count];

	StartTimer();

	for (int i = 0; i < count; i++)
	{
		//Allocate 10kb for each element = 50MB in total
		intsArray[i] = MemoryManager::GetInstance()->Allocate(5000);
		if (!intsArray[i])
		{
			logger->Log("Allocation failed at index " + std::to_string(i));
			break;
		}
	}

	StopTimer();

	logger->Log("Time taken for heavy bulk allocation of 50MB in milliseconds: " + std::to_string(OutputTimerInMilliseconds()));

	StartTimer();

	//Deallocate each element of the array
	for (int i = 0; i < count; i++)
	{
		try
		{
			MemoryManager::GetInstance()->Deallocate(intsArray[i]);
		}
		catch (std::exception e)
		{
			logger->Log(e.what());
		}
	}

	StopTimer();

	logger->Log("Time taken for heavy bulk deallocation of 50MB in milliseconds: " + std::to_string(OutputTimerInMilliseconds()));
	logger->Log("Remaining memory after deallocation: " + std::to_string(MemoryManager::GetInstance()->GetRemainingMemory()));

	std::cout << " " << std::endl;


	//MemoryManager::GetInstance()->FragmentationProfiler();
}

void Tester::TestZeroByteAllocation()
{
	logger->Log("-----TEST 6: ZERO BYTE ALLOCATION-----");

	logger->Log("Allocating 0 bytes....");

	//Allocate a as 0 bytes
	void* a = MemoryManager::GetInstance()->Allocate(0);

	if (!a)
	{
		logger->Log("Zero byte allocation is nullptr");
	}
	else
	{
		logger->Log("Zero byte allocation is a valid pointer");
	}

	MemoryManager::GetInstance()->Deallocate(a);

	std::cout << " " << std::endl;

}

void Tester::TestMaximumAllocation()
{
	logger->Log("-----TEST 7: MAXIMUM MEMORY ALLOCATION-----");

	logger->Log("Allocating the entire memory.....");
	/*std::this_thread::sleep_for(std::chrono::milliseconds(5000));
	logger->Log("Almost there....");
    std::this_thread::sleep_for(std::chrono::milliseconds(5000));
	logger->Log("Ey its taking some time... you got any popcorn?");
	std::this_thread::sleep_for(std::chrono::milliseconds(5000));
	logger->Log("Alright, Im bored, let me give it a smack");
	std::this_thread::sleep_for(std::chrono::milliseconds(5000));
	logger->Log("There you go..");*/


	//allocate the size of the entire space for a
	void* a = MemoryManager::GetInstance()->Allocate(MemoryManager::GetInstance()->GetRemainingMemory());

	if (!a)
	{
		logger->Log("Couldn't allocate the entire memory");
	}
	else
	{
		logger->Log("Allocation of the entire memory is a success");
	}

	MemoryManager::GetInstance()->Deallocate(a);

	std::cout << " " << std::endl;

}

void Tester::TestDoubleDeallocation()
{
	logger->Log("-----TEST 8: DOUBLE DEALLOCATION-----");

	void* a = MemoryManager::GetInstance()->Allocate(10);

	MemoryManager::GetInstance()->Deallocate(a);
	logger->Log("First deallocation in progress... its a success");

	//try catch for error handling
	try
	{
		MemoryManager::GetInstance()->Deallocate(a);
		logger->Log("Second deallocation in progress... its also a success");
	}
	catch (...)
	{
		logger->Log("Second deallocation in progress... causes an error, but was caught");
	}

	std::cout << " " << std::endl;

}

void Tester::TestInvalidDeallocation()
{
	logger->Log("-----TEST 9: INVALID DEALLOCATION-----");

	logger->Log("Creating a pointer...");

	//Create a pointer without allocating it
	void* ptr = (void*)0x1234;

	logger->Log("Deallocating the pointer without allocating it with the Allocate function...");

	//try catch for error handling
	try
	{
		MemoryManager::GetInstance()->Deallocate(ptr);
		logger->Log("The pointer is valid, deallocation is successful");
	}
	catch (...)
	{
		logger->Log("The pointer is invalid, deallocation is a fail");
	}

	std::cout << " " << std::endl;
}

void Tester::TestTimeForRandomAllocationAndDeallocation()
{
	srand(time(NULL));

	logger->Log("-----TEST 10: TIME IT TAKES FOR ALLOCATION AND DEALLOCATION OF RANDOM BYTES IN MEMORY-----");

	constexpr int count = 5000;

	//Vector to store all allocated elements
	std::vector<void*> allocations;

	StartTimer();

	for (int i = 0; i < count; i++)
	{
		//Randomize the size for each allocation
		int size = (rand() % 10240) + 1;
		void* a = MemoryManager::GetInstance()->Allocate(size);

		//Add allocation to the vector
		if (a)
		{
			allocations.push_back(a);
		}
	}

	StopTimer();

	logger->Log("Time taken for 5000 random allocations in milliseconds: " + std::to_string(OutputTimerInMilliseconds()));

	StartTimer();

	//Deallocate each vector element
	for (void* a : allocations)
	{
		MemoryManager::GetInstance()->Deallocate(a);
	}
	allocations.clear();

	StopTimer();

	logger->Log("Time taken for 5000 random deallocations in milliseconds: " + std::to_string(OutputTimerInMilliseconds()));
	logger->Log("Remaining memory after deallocation: " + std::to_string(MemoryManager::GetInstance()->GetRemainingMemory()));

	std::cout << " " << std::endl;

}

void Tester::TestForContinuousAllocationAndDeallocation()
{
	logger->Log("-----TEST 11: 3 MINUTE CONTINUOUS STRESS TEST-----");

	//3 minutes timer
	std::chrono::minutes testDuration = std::chrono::minutes(3);
	std::chrono::steady_clock::time_point endTimer = std::chrono::steady_clock::now();
	endTimer += testDuration;

	//Vector to hold allocations, reserved 100000 to help with performance issues cause by vector allocations
	std::vector<void*> allocations;
	allocations.reserve(10000);

	int i = 0;

	logger->Log("Running stress loop for 3 minutes...");

	while (std::chrono::steady_clock::now() <= endTimer)
	{
		i++;

		//50/50 chance for an allocation or deallocation
		if ((rand() % 100) + 1 < 50)
		{
			int size = (rand() % 10240) + 1;
			void* ptr = MemoryManager::GetInstance()->Allocate(size);

			if (ptr)
			{
				allocations.push_back(ptr);
			}
			else
			{
				//Deallocate memory inside some nodes if by any chance the allocated memory gets filled
				if (!allocations.empty())
				{
					int index = rand() % allocations.size();
					MemoryManager::GetInstance()->Deallocate(allocations[index]);
					allocations.erase(allocations.begin() + index);
				}
			}
		}
		else
		{
			if (!allocations.empty())
			{
				int index = rand() % allocations.size();
				MemoryManager::GetInstance()->Deallocate(allocations[index]);
				allocations.erase(allocations.begin() + index);
			}
		}
	}

	//Deallocate each vector element
	for (void* ptr : allocations)
	{
		MemoryManager::GetInstance()->Deallocate(ptr);
	}
	allocations.clear();

	logger->Log("Stress test finished");
	logger->Log("Iterations: " + std::to_string(i));
	logger->Log("Remaining memory: " + std::to_string(MemoryManager::GetInstance()->GetRemainingMemory()));

	std::cout << " " << std::endl;
}

