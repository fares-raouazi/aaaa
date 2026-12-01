#include "pch.h"
#include "DestructibleObs.h"

void DestructibleObs::Create()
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

void DestructibleObs::OnCollideEffect(Animal* collidedWith)
{
    m_hp--;
    XMFLOAT3 newColor = { 0, 0, 0 };
    newColor.x += (255 / MAXHP) * m_hp;
    newColor.y += (255 / MAXHP) * m_hp;
    newColor.z += (255 / MAXHP) * m_hp;

    m_pEntity->pMaterial->color = newColor;

    if(m_hp <= 0)
        SetToDestroy(true);
}
