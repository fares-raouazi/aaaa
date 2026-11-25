#pragma once
class Terrain
{
private :
    std::vector<cpu_entity*> m_pWalls;
    cpu_entity* m_pGround;

public :
    void Create(cpu_mesh* _pMeshWalls, cpu_material* _pMaterialWalls, cpu_mesh* _pMeshGround, cpu_material* _pMaterialGround);
    void Update();
    void Destroy();
};

