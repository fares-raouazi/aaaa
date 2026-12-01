#include "pch.h"
#include "Obstacle.h"

void Obstacle::Create()
{
    m_meshObstacle.CreateCube(OBSHALF);

    m_materialObstacle.color = cpu::ToColor(255, 255, 255);

    m_pEntity = cpuEngine.CreateEntity();
    m_pEntity->pMaterial = &m_materialObstacle;
    m_pEntity->pMesh = &m_meshObstacle;

    m_pEntity->transform.pos = { 0, 1, 0 };
    m_pEntity->SetTag(AABB);
    m_pEntity->SetRigidBody(true);
    m_pEntity->half = OBSHALF;
}

void Obstacle::Update(float dt)
{
}

void Obstacle::Destroy()
{
    m_pEntity = cpuEngine.Release(m_pEntity);
}

void Obstacle::OnCollideEffect(Animal* collidedWith)
{
}
