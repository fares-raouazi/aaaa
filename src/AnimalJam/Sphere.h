#pragma once
class Sphere
{
private:
    cpu_mesh m_sphereMesh;
    cpu_material m_sphereMaterial;
    cpu_texture m_sphereTexture;

    
protected:

    cpu_entity* m_pEntity = nullptr;

public:
    ~Sphere();

    virtual void OnUpdate() {};


    void CreateSphereEntity();


    cpu_entity* GetEntity()const { return m_pEntity; }
};

