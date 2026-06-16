#pragma once

//struct for transform used for entities
struct Transform
{
public:

	Transform(float, float, float, float);

	//cool invert function not in use
	//void Invert() { int cache = x; x = y; y = cache; cache = h; h = w; w = cache; }

	float x;
	float y;
	float w;
	float h;

private:


};

