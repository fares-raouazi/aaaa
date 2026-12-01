#include "pch.h"
#include "Axolotl.h"
#include "Terrain.h"
#include "Wall.h"
void Axolotl::Create(Team _team)
{
    m_font.Create(20);
    m_meshAnimal.LoadObj("../../res/axolotl.obj");
    XMFLOAT3 color = { 0, 0, 0 };

    if (_team == RED) {
        color = cpu::ToColor(255, 0, 0);
        m_meshAnimal.Transform(XMMatrixRotationY(XM_PIDIV2));
    }
    else if (_team == BLUE) {
        color = cpu::ToColor(0, 0, 255);
        m_meshAnimal.Transform(XMMatrixRotationY(-XM_PIDIV2));
    }
    m_materialAnimal.color = color;
    m_pEntity = cpuEngine.CreateEntity();
    m_pEntity->SetTag(SPHERE);
    m_pEntity->pMaterial = &m_materialAnimal;
    m_pEntity->pMesh = &m_meshAnimal;
    m_teamTag = _team;
    m_pEntity->SetRigidBody(true);
    m_pEntity->SetRadius(1.75f);
    m_hp = 35;
    m_atk = 6;
    m_effectTimer = .2f;
}

void Axolotl::CreateClone()
{
    if (m_clones.size() > 0)
        return;
    m_clones.push_back(new Axolotl);
    m_clones.push_back(new Axolotl);

    
    for (Axolotl* axo : m_clones)
    {
        axo->Create(m_teamTag);
        axo->GetEntity()->pMesh->Transform(XMMatrixScaling(0.5f, 0.5f, 0.5f));
        axo->GetEntity()->transform.pos = GetEntity()->transform.pos;
        axo->GetEntity()->velocity = GetEntity()->velocity;
    }

}

void Axolotl::Update()
{
    if (m_hp <= 0)
    {
        GetEntity()->dead = true;
        return;
    }
    m_actualTimer += cpuTime.delta;
    for (Animal* animal : m_animals)
    {
        if (m_pEntity->IsColliding(animal->GetEntity()) && animal != this)
            OnHitEffect(animal);
    }
    for (Wall* wall : m_terrain->m_pWalls)
    {

        if (m_actualTimer >= m_effectTimer)
        {
            if (m_pEntity->IsColliding(wall->GetEntity()))
            {
                m_atk += 1;
                m_actualTimer = 0.f;
            }
        }
    }
}

void Axolotl::Destroy()
{
}

void Axolotl::OnHitEffect(Animal* animal)
{
    if (animal->m_teamTag != m_teamTag && m_PlayerTurn != animal->m_teamTag)
    {
        //CreateClone();
        animal->m_hp -= m_atk;
    }
}

void Axolotl::TurnFinishEffect()
{
    for(Axolotl* clone : m_clones)
        clone->GetEntity()->dead = true;

    m_clones.clear();
}
