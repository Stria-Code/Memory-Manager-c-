#ifdef _DEBUG

#pragma once
#include <map>
#include <vector>
#include <string>

class ProfilePacket;
class PacketsToLog
{
public:

	static PacketsToLog* GetInstance();

	std::map<std::string, std::vector<float>> GetMap();
	void AddToMap(ProfilePacket* packet);

private:

	std::map<std::string, std::vector<float>> packets;
	static PacketsToLog* instance;
	PacketsToLog();
	~PacketsToLog();
};

#endif