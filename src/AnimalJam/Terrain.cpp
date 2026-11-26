#include "pch.h"
#include "Terrain.h"

#define TERRAINWIDTHHALF 10.f
#define TERRAINHEIGHTHALF 5.f

void Terrain::Create()
{
    m_meshWall.CreateCube(5.f);
    m_materialWall.color = cpu::ToColor(255, 255, 255);

    for (int i = 0; i < 5; i++) {
        m_pWalls.push_back(cpuEngine.CreateEntity());
        m_pWalls[i]->pMesh = &m_meshWall;
        m_pWalls[i]->pMaterial = &m_materialWall;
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

    // Ground
    currentWall = m_pWalls[4];
    currentWall->transform.sca.x = 2;
    currentWall->transform.pos.y -= TERRAINHEIGHTHALF * 2;

}

void Terrain::Update()
{
}

void Terrain::Destroy()
{
    for (int i = 0; i < m_pWalls.size(); i++) {
        m_pWalls[i] = cpuEngine.Release(m_pWalls[i]);
    }
    m_pWalls.clear();
}
