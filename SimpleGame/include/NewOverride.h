#pragma once
#include "MemoryManager.h"

class NewOverride
{
public:

	void* operator new(size_t size)
	{
		return MemoryManager::GetInstance()->Allocate(size);
	}

	void operator delete(void* ptr)
	{
		if (!ptr)
		{
			return;
		}

		return MemoryManager::GetInstance()->Deallocate(ptr);
	}

private:

};

