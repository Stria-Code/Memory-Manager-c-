#include <iostream>
#include "Tester.h"



int main()
{
	Tester test;

	test.TestForAllocatedMemory();
	test.TestForRemainingMemory();
	test.TestTimeForSingularAllocationAndDeallocation();
	//test.TestTimeForLightBulkAllocationAndDeallocation();
	//test.TestTimeForHeavyBulkAllocation();
	test.TestZeroByteAllocation();
	test.TestMaximumAllocation();
	test.TestDoubleDeallocation();
	test.TestInvalidDeallocation();
	test.TestTimeForRandomAllocationAndDeallocation();
	//test.TestForContinuousAllocationAndDeallocation();

	system("pause");
	return 0;
}