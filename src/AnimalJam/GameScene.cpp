#include "pch.h"
#include "GameScene.h"
#include "PauseScene.h"

#include "Animal.h"
#include "DamageObs.h"
#include "DestructibleObs.h"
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
    m_animals[0]->GetEntity()->transform.pos.y = 1;
    m_animals[0]->GetEntity()->transform.pos.x = 7;

    m_animals.push_back(new Animal);
    m_animals[1]->Create(RED);
    m_animals[1]->GetEntity()->transform.pos.z = 0;
    m_animals[1]->GetEntity()->transform.pos.y = 1;
    m_animals[1]->GetEntity()->transform.pos.x = -7;

    m_obstacles.push_back(new DestructibleObs);
    m_obstacles[0]->Create();
    m_obstacles[0]->GetEntity()->transform.pos.y = 1;

    cpuEngine.GetCamera()->transform.pos.y = 50;
    cpuEngine.GetCamera()->transform.pos.x = 0;
    cpuEngine.GetCamera()->transform.pos.z = -10;
    cpuEngine.GetCamera()->transform.LookAt(0, 0, 0);

}

void GameScene::OnUpdate()
{
    if (cpuInput.vi.IsKeyPressed(VK_LBUTTON)) {
        m_pSelected = SelectAnimal();
        if (m_pSelected != nullptr)
            cpuEngine.GetCursor(m_cursorOnPress);
    }

    if (cpuInput.vi.IsKeyReleased(VK_LBUTTON)) {
        LaunchAnimal();
        m_pSelected = nullptr;
    }

    for (int i = 0; i < m_obstacles.size(); i++) {
        for (int j = 0; j < m_animals.size(); j++) {
            if (m_animals[j]->GetEntity()->IsColliding(m_obstacles[i]->GetEntity()))
                m_obstacles[i]->OnCollideEffect(m_animals[j]);

            if (m_obstacles[i]->IsToDestroy()) {
                m_obstacles[i]->Destroy();
                m_obstacles.erase(m_obstacles.begin() + i);
                i--;
                break;
            }
        }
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

Animal* GameScene::SelectAnimal()
{
    for (int i = 0; i < m_animals.size(); i++) {
        if (IsCursorOnAnimal(m_animals[i]))
            return m_animals[i];
    }

    return nullptr;
}

void GameScene::LaunchAnimal()
{
    if (m_pSelected == nullptr)
        return;

    XMFLOAT2 dir = GetCursorDirVector();
    float norm = sqrtf(powf(dir.x, 2) + powf(dir.y, 2));

    if (norm <= 50.f)
        return;

    dir.x = dir.x / norm;
    dir.y = dir.y / norm;

    norm *= 0.5f;
    if (norm > 100.f)
        norm = 100.f;

    XMFLOAT3 newVelocity;
    newVelocity.x = dir.x * norm;
    newVelocity.y = 0;
    newVelocity.z = dir.y * -1* norm;

    m_pSelected->GetEntity()->SetVelocity(newVelocity);    
}

XMFLOAT2 GameScene::GetCursorDirVector()
{
    XMFLOAT2 cursorPos;
    cpuEngine.GetCursor(cursorPos);

    XMFLOAT2 dir;

    dir.x = m_cursorOnPress.x - cursorPos.x;
    dir.y = m_cursorOnPress.y - cursorPos.y;

    return dir;
}
