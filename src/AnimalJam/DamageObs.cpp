#include "pch.h"
#include "DamageObs.h"
#include "Animal.h"

#define OBSDMG 5

void DamageObs::Create()
{
    m_meshObstacle.CreateCube(OBSHALF);

    m_materialObstacle.color = cpu::ToColor(255, 128, 0);

    m_pEntity = cpuEngine.CreateEntity();
    m_pEntity->pMaterial = &m_materialObstacle;
    m_pEntity->pMesh = &m_meshObstacle;

    m_pEntity->transform.pos = { 0, 1, 0 };
    m_pEntity->SetTag(AABB);
    m_pEntity->SetRigidBody(true);
    m_pEntity->half = OBSHALF;
}

void DamageObs::OnCollideEffect(Animal* collidedWith)
{
    collidedWith->LooseHp(OBSDMG);
}
