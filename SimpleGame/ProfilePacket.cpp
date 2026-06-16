#ifdef _DEBUG

#include "ProfilePacket.h"

ProfilePacket::ProfilePacket(std::string name, float time) : functionName(name), timeInFunction(time)
{
}

ProfilePacket::~ProfilePacket()
{
}

std::string ProfilePacket::GetFunctionName()
{
	return functionName;
}

float ProfilePacket::GetTimeInFunction()
{
	return timeInFunction;
}

#endif