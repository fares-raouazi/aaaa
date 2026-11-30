#include "pch.h"
#include "Turtle.h"

void Turtle::Create(Team _team)
{
    m_hp = 35;
    m_atk = 2;
    m_font.Create(20);
    m_tint = { 255.f,0.f,0.f };
    m_meshAnimal.LoadObj("../../res/turtle.obj");
    XMFLOAT3 color = { 0, 0, 0 };

    if (_team == RED) {
        color = cpu::ToColor(255, 0, 0);
        m_meshAnimal.Transform(XMMatrixRotationY(XM_PI));
    }
    else if (_team == BLUE) {
        color = cpu::ToColor(0, 0, 255);
        m_meshAnimal.Transform(XMMatrixRotationY(XM_PIDIV2));
    }
    m_materialAnimal.color = color;
    m_pEntity = cpuEngine.CreateEntity();
    m_pEntity->SetTag(SPHERE);
    m_pEntity->pMaterial = &m_materialAnimal;
    m_pEntity->pMesh = &m_meshAnimal;
    m_teamTag = _team;
    m_pEntity->SetRigidBody(true);
    m_pEntity->SetRadius(2.f);
}

void Turtle::Update()
{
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
    if (animal->m_teamTag == m_teamTag)
    {
        animal->m_hp += m_atk;
    }
    if (animal->m_teamTag != m_teamTag)
    {
        animal->m_hp -= m_atk;
    }
}

void Turtle::TurnFinishEffect()
{
}
