#pragma once

class Animal;

class Obstacle
{
protected :
    //resource
    cpu_mesh m_meshObstacle;

    cpu_material m_materialObstacle;

    //entity
    cpu_entity* m_pEntity;
    bool m_toDestroy = false;

public :
    virtual void Create();
    virtual void Update(float dt);
    void Destroy();

    cpu_entity* GetEntity() { return m_pEntity; }
    bool IsToDestroy() const { return m_toDestroy; }
    void SetToDestroy(bool toDestroy) { m_toDestroy = toDestroy; }

    virtual void OnCollideEffect(Animal* collidedWith);

};
