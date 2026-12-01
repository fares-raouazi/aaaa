#pragma once

class Wall
{
private:
    cpu_mesh m_wallMesh;
    cpu_material m_wallMaterial;
    cpu_texture m_wallTexture;

    float width = 1.f;
    float height = 1.f;
    float depth = 1.f;
    XMFLOAT3 color = XMFLOAT3(1.f, 1.f, 1.f);
protected:

    cpu_entity* m_pEntity = nullptr;

public:
    ~Wall();

    virtual void OnUpdate() {};

    void SetLine(XMFLOAT3 pos, XMFLOAT3 normal);
    void SetWallSize(float w, float h, float d, XMFLOAT3 c) { width = w; height = h; depth = d; color = c; };
    void CreateWallEntity();

    void Destroy();


    cpu_entity* GetEntity()const { return m_pEntity; }
};

