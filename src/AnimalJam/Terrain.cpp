#include "pch.h"
#include "Terrain.h"
#include "Wall.h"

#define TERRAINWIDTH 20.f
#define TERRAINDEPTH 10.f

void Terrain::Create()
{
    // Front
    Wall* currentWall = new Wall;
    currentWall->SetWallSize(TERRAINWIDTH, 1.f, 1.f, CPU_WHITE);
    currentWall->CreateWallEntity();
    
    currentWall->GetEntity()->transform.pos.z = TERRAINDEPTH;
    currentWall->SetLine({ 0, 0, currentWall->GetEntity()->transform.pos.z - 0.5f }, { 0.f, 0.f, -1.f });
    m_pWalls.push_back(currentWall);


    // Back
    currentWall = new Wall;
    currentWall->SetWallSize(TERRAINWIDTH, 1.f, 1.f, CPU_WHITE);
    currentWall->CreateWallEntity();

    currentWall->GetEntity()->transform.pos.z = -TERRAINDEPTH;
    currentWall->SetLine({ 0, 0, currentWall->GetEntity()->transform.pos.z + 0.5f }, { 0.f, 0.f, 1.f });
    m_pWalls.push_back(currentWall);


    // Left
    currentWall = new Wall;
    currentWall->SetWallSize(1.f, 1.f, TERRAINDEPTH, CPU_WHITE);
    currentWall->CreateWallEntity();

    currentWall->GetEntity()->transform.pos.x = (TERRAINWIDTH - 1);
    currentWall->SetLine({ currentWall->GetEntity()->transform.pos.x + 0.5f, 0, 0 }, { -1.f, 0.f, 0.f });
    m_pWalls.push_back(currentWall);


    // Right
    currentWall = new Wall;
    currentWall->SetWallSize(1.f, 1.f, TERRAINDEPTH, CPU_WHITE);
    currentWall->CreateWallEntity();

    
    currentWall->GetEntity()->transform.pos.x = -(TERRAINWIDTH - 1);
    currentWall->SetLine({ currentWall->GetEntity()->transform.pos.x - 0.5f, 0, 0 }, { 1.f, 0.f, 0.f });
    m_pWalls.push_back(currentWall);


    // Ground
    currentWall = new Wall;
    currentWall->SetWallSize(TERRAINWIDTH, 1.f, TERRAINDEPTH, CPU_WHITE);
    currentWall->CreateWallEntity();

    currentWall->GetEntity()->transform.pos.y -= 1.f;
    currentWall->GetEntity()->SetRigidBody(false);
    m_pWalls.push_back(currentWall);

}

void Terrain::Update()
{
}

void Terrain::Destroy()
{
    for (int i = 0; i < m_pWalls.size(); i++) {
        m_pWalls[i]->Destroy();
        delete(m_pWalls[i]);
    }
    m_pWalls.clear();
}
