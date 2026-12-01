#include "pch.h"
#include "Animal.h"

void Animal::Create(Team _team)
{
    m_meshAnimal.CreateSphere(1.5f, 12, 12);
    XMFLOAT3 color = { 0, 0, 0 };

    if (_team == RED) {
        color = cpu::ToColor(255, 0, 0);
    }
    else if (_team == BLUE) {
        color = cpu::ToColor(0, 0, 255);
    }

    m_materialAnimal.color = color;

    m_pEntity = cpuEngine.CreateEntity();
    m_pEntity->SetTag(SPHERE);
    m_pEntity->pMaterial = &m_materialAnimal;
    m_pEntity->pMesh = &m_meshAnimal;
    m_teamTag = _team;
    m_pEntity->SetRadius(1.5f);
    m_pEntity->SetRigidBody(true);

}

void Animal::Update()
{
}

void Animal::Destroy()
{
    m_pEntity = cpuEngine.Release(m_pEntity);
}

void Animal::LooseHp(int amount)
{
    m_hp -= amount;
}

void Animal::OnHitEffect()
{
}
