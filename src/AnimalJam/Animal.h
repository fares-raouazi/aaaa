#pragma once

enum Team {
    NONE,

    BLUE,
    RED
};

class Animal
{
private :
    cpu_entity* m_pEntity;

    Team m_teamTag;
    int m_hp;
    int m_atk;

public :
    virtual void Create(cpu_mesh* _pMesh, cpu_material* _pMaterial);
    virtual void Update();
    virtual void Destroy();

    virtual void OnHitEffect();
};

