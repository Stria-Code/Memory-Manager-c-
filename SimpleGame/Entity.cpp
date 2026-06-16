#include "Entity.h"
#include "Transform.h"

Entity::Entity()
{
	m_transform = new Transform(0,0,0,0);
	speed = 0;
}

Entity::~Entity()
{
	delete m_transform;
}

float Entity::GetX()
{
	return m_transform->x;
}

float Entity::GetY()
{
	return m_transform->y;
}

float Entity::GetW()
{
	return m_transform->w;
}

float Entity::GetH()
{
	return m_transform->h;
}

int Entity::GetSpeed()
{
	return speed;
}

const Transform* Entity::GetTransform()
{
	return m_transform;
}

void Entity::InitEntity(float newX, float newY, float newW, float newH, int newSpeed)
{
	m_transform->x = newX;
	m_transform->y = newY;
	m_transform->w = newW;
	m_transform->h = newH;
	speed = newSpeed;
}

void Entity::SetX(float newX)
{
	m_transform->x = newX;
}

void Entity::SetY(float newY)
{
	m_transform->y = newY;
}
