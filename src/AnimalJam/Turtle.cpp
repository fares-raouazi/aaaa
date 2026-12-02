#include "pch.h"
#include "Turtle.h"

void Turtle::Create(Team _team)
{
    m_meshAnimal.LoadObj("../../res/turtle.obj");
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
}

void Turtle::Update()
{
}

void Turtle::Destroy()
{
}

void Turtle::OnHitEffect()
{
}

void Turtle::TurnFinishEffect()
{
}
