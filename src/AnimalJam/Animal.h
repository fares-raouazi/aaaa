#pragma once

enum Team {
    BLUE,
    RED
};
class Obstacle;
class Terrain;
class Wall;
class Animal
{
public :

    cpu_font m_font;
    XMFLOAT3 m_tint;
    std::vector<Animal*> m_animals;
    std::vector<Obstacle*> m_obstacles;
    Terrain* m_terrain;
    // resources
    cpu_mesh m_meshAnimal;

    cpu_material m_materialAnimal;

    // entity
    cpu_entity* m_pEntity;

    Team m_PlayerTurn;
    // spec
    Team m_teamTag;
    int m_hp;
    int m_hpBase;
    int m_atk;
    int m_atkBase;

    float m_effectTimer = 0.2f;
    float m_actualTimer = 0.f;

public :
    Team GetTeam() { return m_teamTag; }
    cpu_entity* GetEntity() { return m_pEntity; }

    virtual void Create(Team _team);
    virtual void Update();
    virtual void Destroy();

    virtual void OnHitEffect(Animal* animal);
    virtual void TurnFinishEffect(); 
    void LooseHp(int amount);
};

