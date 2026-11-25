#pragma once
class Obstacle
{
private :
    cpu_entity* m_pEntity;

public :
    virtual void Create(cpu_mesh* _pMesh, cpu_material* _pMaterial);
    virtual void Update();
    virtual void Destroy();

    virtual void OnCollideEffect();

};

