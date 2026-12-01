#include "pch.h"
#include "Turtle.h"

void Turtle::Create(Team _team)
{
    m_hp = 35;
    m_atk = 2;
    m_font.Create(20);
    m_meshAnimal.LoadObj("../../res/turtle.obj");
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
}

void Turtle::Update()
{
    if (m_hp <= 0)
    {
        GetEntity()->dead = true;
        GetEntity()->active = false;
        return;
    }
    m_actualTimer += cpuTime.delta;
    for (Animal* animal : m_animals)
    {
        if (m_pEntity->IsColliding(animal->GetEntity()) && animal != this)
            OnHitEffect(animal);
        
    }
    
}

void Turtle::Destroy()
{
}

void Turtle::OnHitEffect(Animal* animal)
{
   
    if(m_actualTimer >= m_effectTimer)
    {
        if (animal->m_teamTag == m_teamTag)
        {
            animal->m_hp += m_atk;
        }
        if (animal->m_teamTag != m_teamTag)
        {
            animal->m_hp -= m_atk;
        }
        m_actualTimer = 0.f;
    }
}

void Turtle::TurnFinishEffect()
{
}
