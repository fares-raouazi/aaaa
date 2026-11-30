#pragma once
class Obstacle
{
private :
    //resource
    cpu_mesh m_meshObstacle;

    cpu_material m_materialObstacle;

    //entity
    cpu_entity* m_pEntity;


public :
    virtual void Create();
    virtual void Update();
    virtual void Destroy();

    cpu_entity* GetEntity() { return m_pEntity; }

    virtual void OnCollideEffect();

};

