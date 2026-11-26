#include "pch.h"
#include "GameScene.h"
#include "PauseScene.h"

#include "Animal.h"
#include "Obstacle.h"
#include "Terrain.h"


GameScene::GameScene()
{
    m_terrain = nullptr;
    m_PlayerTurn = BLUE;
}

GameScene::~GameScene()
{
}

void GameScene::OnInitialize()
{
    m_terrain = new Terrain;
    m_terrain->Create();

    m_animals.push_back(new Animal);
    m_animals[0]->Create(BLUE);
    m_animals[0]->GetEntity()->transform.pos.z = 0;
    m_animals[0]->GetEntity()->transform.pos.x = 7;

    m_animals.push_back(new Animal);
    m_animals[1]->Create(RED);
    m_animals[1]->GetEntity()->transform.pos.z = 0;
    m_animals[1]->GetEntity()->transform.pos.x = -7;

    m_obstacles.push_back(new Obstacle);
    m_obstacles[0]->Create();

    cpuEngine.GetCamera()->transform.pos.y = 15;
    cpuEngine.GetCamera()->transform.pos.x = 0;
    cpuEngine.GetCamera()->transform.pos.z = -10;
    cpuEngine.GetCamera()->transform.LookAt(0, 0, 0);

}

void GameScene::OnUpdate()
{
    for (int i = 0; i < m_animals.size(); i++) {
        if (IsCursorOnAnimal(m_animals[i]))
            cpuEngine.m_groundColor = cpu::ToColor(255, 0, 0);
        else
            cpuEngine.m_groundColor = cpu::ToColor(24, 35, 50);
    }

    if (cpuInput.IsBackPressed())
        exit(1);
	
}

void GameScene::OnExit()
{
    m_terrain->Destroy();
    delete(m_terrain);

    for (int i = 0; i < m_obstacles.size(); i++) {
        m_obstacles[i]->Destroy();
        delete(m_obstacles[i]);
    }
    m_obstacles.clear();

    for (int i = 0; i < m_animals.size(); i++) {
        m_animals[i]->Destroy();
        delete(m_animals[i]);
    }
    m_animals.clear();
}

bool GameScene::IsCursorOnAnimal(Animal* toCheck)
{
    if (toCheck->GetTeam() != m_PlayerTurn)
        return false;

    cpu_ray cursorPos;
    cpuEngine.GetCursorRay(cursorPos);

    return toCheck->GetEntity()->IsCollidingRay(cursorPos);

}
