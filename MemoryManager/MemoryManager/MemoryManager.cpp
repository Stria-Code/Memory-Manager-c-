#include "MemoryManager.h"
#include "iostream"

MemoryManager* MemoryManager::instance = nullptr;

MemoryManager::MemoryManager(int totalSize)
{
    //Allocates given size as the maximum that can be used
    memory = malloc(totalSize);

    head = (Node*)memory;
    head->size = totalSize;
    head->empty = true;
    head->next = nullptr;
    currentFragmentation = 0;
    totalFragmentation = 0;
    totalAllocations = 0;
}

MemoryManager::~MemoryManager()
{
    free(memory);
}

MemoryManager* MemoryManager::GetInstance()
{

    if (instance == nullptr)
    {
        instance = new MemoryManager(10000); //1Mbs
    }

    return instance;
}

void* MemoryManager::Allocate(int size)
{
    Node* currentNode = head;
    int requiredSize = size + c_nodeSize;

    while (currentNode != nullptr)
    {
        // Find a valid Node
        if(currentNode->empty && currentNode->size >= requiredSize)
        {
            // Split Node into two!
            if(currentNode->size - requiredSize >= c_nodeSize)
            {
                Node* newNode = new ((void*)((char*)currentNode + requiredSize))Node(currentNode->size - requiredSize, true, currentNode->next);
 
                currentNode->size = requiredSize;
                currentNode->next = newNode;
            }

            currentNode->empty = false;
            totalAllocations++;
            return (char*)currentNode + c_nodeSize;
        }
        currentNode = currentNode->next;
    }

    return nullptr;
}

void MemoryManager::Deallocate(void* pointer)
{
    if (!pointer)
    {
        return;
    }

    Node* nodeToDeallocate = reinterpret_cast<Node*>((char*)pointer - c_nodeSize);

    Node* currentNode = head;
    bool isValid = false;

    while (currentNode)
    {
        if (currentNode == nodeToDeallocate)
        {
            isValid = true;
            break;
        }

        currentNode = currentNode->next;
    }

    if (!isValid)
    {
        throw std::runtime_error("Pointer is invalid and cannot be allocated.");

    }

    //Set node tag empty to true so Allocate function knows the space can be used
    nodeToDeallocate->empty = true;

    Node* nextNode = nodeToDeallocate->next;

    if (nextNode && nextNode->empty)
    {
        nodeToDeallocate->size += nextNode->size;
        nodeToDeallocate->next = nextNode->next;
    }
}

int MemoryManager::GetRemainingMemory()
{
    int remainingMemory = 0;

    Node* currentNode = head;


    //Calculates size of all empty nodes and returns the total remaining empty space in the allocated memory
    while (currentNode)
    {
        if (currentNode->empty)
        {
            remainingMemory += currentNode->size;
        }

        currentNode = currentNode->next;
    }

    return remainingMemory;
}

#ifdef _DEBUG
void MemoryManager::FragmentationProfiler()
{
    Node* currentNode = head;
    currentFragmentation = 0;

    std::cout << "----------------------------------------------------------------" << std::endl;

    while (currentNode)
    {
        // Find a empty Node
        if (currentNode->empty)
        {
            std::cout << "Size of fragmentated node is: " << currentNode->size << std::endl;
            currentFragmentation++;
        }

        currentNode = currentNode->next;
    }

    totalFragmentation += currentFragmentation;

    //std::cout << "Current fragmentation level is " << currentFragmentation << " empty nodes" << std::endl;
    std::cout << "Total allocations number is " << totalAllocations << std::endl;
    std::cout << "Total fragmentation level is " << totalFragmentation << " empty nodes" << std::endl;
    std::cout << "Current fragmentation size is " << GetRemainingMemory() << std::endl;


    std::cout << "---------------------------------------------------------------" << std::endl << std::endl;
}
#endif




