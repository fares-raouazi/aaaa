#pragma once
#include "Animal.h"

class Turtle :
    public Animal
{
public:
    Team GetTeam() { return m_teamTag; }
    cpu_entity* GetEntity() { return m_pEntity; }

    virtual void Create(Team _team) override;
    virtual void Update() override;
    virtual void Destroy() override;

    virtual void OnHitEffect(Animal* animal) override;
    virtual void TurnFinishEffect() override;
};

