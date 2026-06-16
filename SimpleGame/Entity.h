#pragma once

struct Transform;
class Entity
{
public:

	Entity();
	~Entity();
	void InitEntity(float x, float y, float w, float h, int speed);
	void SetX(float newX);
	void SetY(float newY);
	float GetX();
	float GetY();
	float GetW();
	float GetH();
	int GetSpeed();
	const Transform* GetTransform();

private:
	Transform* m_transform;
	int speed;

};

