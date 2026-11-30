#pragma once
#include "Animal.h"

class Axolotl :
    public Animal
{
public:

    std::vector<Axolotl*> m_clones;

    Team GetTeam() { return m_teamTag; }
    cpu_entity* GetEntity() { return m_pEntity; }

    virtual void Create(Team _team) override;
    void CreateClone(Team _team);
    virtual void Update() override;
    virtual void Destroy() override;

    virtual void OnHitEffect(Animal* animal) override;
    virtual void TurnFinishEffect() override;
};

