#include "pch.h"
#include "GameScene.h"
#include "PauseScene.h"

#include "Animal.h"
#include "Obstacle.h"
#include "Terrain.h"


GameScene::GameScene()
{
    m_terrain = nullptr;
}

GameScene::~GameScene()
{
}

void GameScene::OnInitialize()
{
    //resources
    m_meshAnimal.CreateSphere(0.5f, 12, 12);
    m_meshObstacle.CreateCube();
    m_meshWall.CreateCube(5.f);
    m_meshGround.CreatePlane(10.f, 5.f);

    m_materialAnimalRed.color = cpu::ToColor(255, 0, 0);
    m_materialAnimalBlue.color = cpu::ToColor(0, 0, 255);
    m_materialObstacle.color = cpu::ToColor(255, 255, 255);
    m_materialWall.color = cpu::ToColor(255, 255, 255);
    m_materialGround.color = cpu::ToColor(255, 255, 255);

    m_terrain = new Terrain;
    m_terrain->Create(&m_meshWall, &m_materialWall, &m_meshGround, &m_materialGround);

    m_animals.push_back(new Animal);
    m_animals[0]->Create(&m_meshAnimal, &m_materialAnimalBlue);

    m_obstacles.push_back(new Obstacle);
    m_obstacles[0]->Create(&m_meshObstacle, &m_materialObstacle);

    cpuEngine.GetCamera()->transform.pos.y = 5;
    cpuEngine.GetCamera()->transform.pos.x = 0;
    cpuEngine.GetCamera()->transform.pos.z = -20;
    cpuEngine.GetCamera()->transform.LookAt(0, 0, 0);

}

void GameScene::OnUpdate()
{

    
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
