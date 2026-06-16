#ifdef _DEBUG

#pragma once
#include "NewOverride.h"
#include <map>
#include <string>

class ProfilePacket : public NewOverride
{
public:
	ProfilePacket(std::string name, float time);
	~ProfilePacket();
	std::string GetFunctionName();
	float GetTimeInFunction();

private:

	std::string functionName;
	float timeInFunction;
};

#endif