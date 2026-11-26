#pragma once
class Terrain
{
private :
    // resource
    cpu_mesh m_meshWall;

    cpu_material m_materialWall;

    // entity
    std::vector<cpu_entity*> m_pWalls;

public :
    void Create();
    void Update();
    void Destroy();
};

