#include "IEntity.h"
#include "Transform.h"

IEntity::IEntity()
{
	m_transform = new Transform(0, 0, 0, 0);
	speed = 0;
	active = false;
}

IEntity::~IEntity()
{
	delete m_transform;
}

float IEntity::GetX()
{
	return m_transform->x;
}

float IEntity::GetY()
{
	return m_transform->y;
}

float IEntity::GetW()
{
	return m_transform->w;
}

float IEntity::GetH()
{
	return m_transform->h;
}

int IEntity::GetSpeed()
{
	return speed;
}

const Transform* IEntity::GetTransform()
{
	return m_transform;
}

bool IEntity::IsActive()
{
	return active;
}

void IEntity::SetActive(bool a)
{
	active = a;
}

void IEntity::InitEntity(float newX, float newY, float newW, float newH, int newSpeed)
{
	m_transform->x = newX;
	m_transform->y = newY;
	m_transform->w = newW;
	m_transform->h = newH;
	speed = newSpeed;
}

void IEntity::SetX(float newX)
{
	m_transform->x = newX;
}

void IEntity::SetY(float newY)
{
	m_transform->y = newY;
}
