#pragma once
#include "NewOverride.h"

struct Transform;
class IEntity : public NewOverride
{
public:

	virtual void Update() = 0;
	virtual void MoveEntity() = 0;
	IEntity();
	~IEntity();
	void InitEntity(float x, float y, float w, float h, int speed);
	void SetX(float newX);
	void SetY(float newY);
	float GetX();
	float GetY();
	float GetW();
	float GetH();
	int GetSpeed();
	const Transform* GetTransform();
	bool IsActive();
	void SetActive(bool a);

private:
	Transform* m_transform;
	int speed;
	bool active;

};

