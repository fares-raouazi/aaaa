#pragma once

class Wall
{
private:
    cpu_mesh m_wallMesh;
    cpu_material m_wallMaterial;
    cpu_texture m_wallTexture;

    
protected:

    cpu_entity* m_pEntity = nullptr;

public:
    ~Wall();

    virtual void OnUpdate() {};

    void SetLine(XMFLOAT3 pos, XMFLOAT3 normal);

    void CreateFloorEntity();
    void CreateWallEntity();


    cpu_entity* GetEntity()const { return m_pEntity; }
};

