#ifdef _DEBUG

#include "PacketsToLog.h"
#include "ProfilePacket.h"

PacketsToLog* PacketsToLog::instance = nullptr;

PacketsToLog::PacketsToLog()
{
}

PacketsToLog::~PacketsToLog()
{
	packets.clear();
}

PacketsToLog* PacketsToLog::GetInstance()
{
	if (instance == nullptr)
	{
		instance = new PacketsToLog();
	}

	return instance;
}

std::map<std::string, std::vector<float>> PacketsToLog::GetMap()
{
	return packets;
}

void PacketsToLog::AddToMap(ProfilePacket* packet)
{
	//if function name is nothing return because its invalid
	if (packet->GetFunctionName() == "")
	{
		return;
	}

	//creates an iterator and makes it look for the function name given in the packet passed in
	std::map<std::string, std::vector<float>>::iterator it;
	it = packets.find(packet->GetFunctionName());


	for (packets.begin(); it != packets.end(); it++);
	{
		//creates a new vector for that function name if none is already present in the map
		packets.insert({ packet->GetFunctionName(), std::vector<float>() });
	}

	//adds the new packet value to the vector at the specific key
	packets[packet->GetFunctionName()].push_back(packet->GetTimeInFunction());
}

#endif