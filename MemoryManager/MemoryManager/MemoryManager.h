#pragma once
#include <memory>

class MemoryManager
{
public:

	static MemoryManager* GetInstance();

	struct Node
	{
		int size;
		bool empty;
		Node* next;
		Node(int size, bool empty, Node* next) : size(size), empty(empty), next(next){}
	};

	void* Allocate(int size);
	void Deallocate(void* pointer);
	int GetRemainingMemory();

#ifdef _DEBUG
	void FragmentationProfiler();
#endif


private:

	MemoryManager(int totalSize);
	~MemoryManager();

	static MemoryManager* instance;

	Node* head;
	void* memory;
	int currentFragmentation;
	int totalFragmentation;
	int totalAllocations;

	constexpr static size_t c_nodeSize = sizeof(Node);

};

