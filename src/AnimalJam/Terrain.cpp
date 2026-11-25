#include "pch.h"
#include "Terrain.h"

#define TERRAINWIDTHHALF 10.f
#define TERRAINHEIGHTHALF 5.f

void Terrain::Create(cpu_mesh* _pMeshWalls, cpu_material* _pMaterialWalls, cpu_mesh* _pMeshGround, cpu_material* _pMaterialGround)
{
    for (int i = 0; i < 4; i++) {
        m_pWalls.push_back(cpuEngine.CreateEntity());
        m_pWalls[i]->pMesh = _pMeshWalls;
        m_pWalls[i]->pMaterial = _pMaterialWalls;
    }


    // Front
    cpu_entity* currentWall = m_pWalls[0];
    currentWall->transform.sca.x = 2;
    currentWall->transform.pos.z = TERRAINHEIGHTHALF * 2;

    // Back
    currentWall = m_pWalls[1];
    currentWall->transform.sca.x = 2;
    currentWall->transform.pos.z = -TERRAINHEIGHTHALF * 2;

    // Left
    currentWall = m_pWalls[2];
    currentWall->transform.pos.x = TERRAINWIDTHHALF + TERRAINHEIGHTHALF;

    // Right
    currentWall = m_pWalls[3];
    currentWall->transform.pos.x = -TERRAINWIDTHHALF - TERRAINHEIGHTHALF;

    m_pGround = cpuEngine.CreateEntity();
    m_pGround->pMesh = _pMeshGround;
    m_pGround->pMaterial = _pMaterialGround;
    m_pGround->transform.pos.y -= TERRAINHEIGHTHALF;

}

void Terrain::Update()
{
}

void Terrain::Destroy()
{
}
