#include "pch.h"
#include "Obstacle.h"

void Obstacle::Create()
{
    m_meshObstacle.CreateCube();

    m_materialObstacle.color = cpu::ToColor(255, 255, 255);

    m_pEntity = cpuEngine.CreateEntity();
    m_pEntity->pMaterial = &m_materialObstacle;
    m_pEntity->pMesh = &m_meshObstacle;

    m_pEntity->transform.pos = { 0, 0, 5 };
}

void Obstacle::Update()
{
}

void Obstacle::Destroy()
{
    m_pEntity = cpuEngine.Release(m_pEntity);
}

void Obstacle::OnCollideEffect()
{
}
