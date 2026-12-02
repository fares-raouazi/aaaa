#pragma once

enum Team {
    BLUE,
    RED
};

class Animal
{
public :
    // resources
    cpu_mesh m_meshAnimal;

    cpu_material m_materialAnimal;

    // entity
    cpu_entity* m_pEntity;

    // spec
    Team m_teamTag;
    int m_hp;
    int m_atk;

public :
    Team GetTeam() { return m_teamTag; }
    cpu_entity* GetEntity() { return m_pEntity; }

    virtual void Create(Team _team);
    virtual void Update();
    virtual void Destroy();

    virtual void OnHitEffect();
    virtual void TurnFinishEffect(); 
};

