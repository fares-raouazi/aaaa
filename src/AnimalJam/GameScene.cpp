#include "pch.h"
#include "GameScene.h"
#include "PauseScene.h"

#include "Axolotl.h"
#include "Wolf.h"
#include "Turtle.h"
#include "Animal.h"
#include "DamageObs.h"
#include "DestructibleObs.h"
#include "Terrain.h"
#include "Wall.h"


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
    m_animals.push_back(new Wolf());
    m_animals[0]->Create(BLUE);

    m_animals.push_back(new Turtle);
    m_animals[1]->Create(BLUE);
    m_animals.push_back(new Axolotl());
    m_animals[2]->Create(BLUE);

    m_animals.push_back(new Turtle);
    m_animals[3]->Create(RED);
    m_animals.push_back(new Wolf());
    m_animals[4]->Create(RED);

    m_animals.push_back(new Axolotl);
    m_animals[5]->Create(RED);

    m_terrain = new Terrain;
    m_terrain->Create();


    //m_obstacles.push_back(new DestructibleObs);
    //m_obstacles[0]->Create();
    //m_obstacles[0]->GetEntity()->transform.pos.y = 1;

    cpuEngine.GetCamera()->transform.pos.y = 50;
    cpuEngine.GetCamera()->transform.pos.x = 0;
    cpuEngine.GetCamera()->transform.pos.z = -10;
    cpuEngine.GetCamera()->transform.LookAt(0, 0, 0);
    m_animals[0]->GetEntity()->transform.pos.z = 5;
    m_animals[0]->GetEntity()->transform.pos.x = 7;
    m_animals[1]->GetEntity()->transform.pos.z = -5;
    m_animals[1]->GetEntity()->transform.pos.x = 7;
    m_animals[2]->GetEntity()->transform.pos.z = 0;
    m_animals[2]->GetEntity()->transform.pos.x = 7;
    m_animals[3]->GetEntity()->transform.pos.z = 5;
    m_animals[3]->GetEntity()->transform.pos.x = -7;
    m_animals[4]->GetEntity()->transform.pos.z = 0;
    m_animals[4]->GetEntity()->transform.pos.x = -7;
    m_animals[5]->GetEntity()->transform.pos.z = -5;
    m_animals[5]->GetEntity()->transform.pos.x = -7;

    m_animals[0]->GetEntity()->previousPos = m_animals[0]->GetEntity()->transform.pos;
    m_animals[1]->GetEntity()->previousPos = m_animals[1]->GetEntity()->transform.pos;
    m_animals[2]->GetEntity()->previousPos = m_animals[2]->GetEntity()->transform.pos;
    m_animals[3]->GetEntity()->previousPos = m_animals[3]->GetEntity()->transform.pos;
    m_animals[4]->GetEntity()->previousPos = m_animals[4]->GetEntity()->transform.pos;
    m_animals[5]->GetEntity()->previousPos = m_animals[5]->GetEntity()->transform.pos;

    for (Animal* animal : m_animals)
    {
        //animal->GetEntity()->UpdateCollider();
        animal->m_animals = m_animals;
        animal->m_obstacles = m_obstacles;
        animal->m_terrain = m_terrain;
    }
}

void GameScene::OnUpdate()
{
    for (Animal* animal : m_animals)
    {
        animal->m_PlayerTurn = m_PlayerTurn;
        animal->GetEntity()->transform.pos.y = 0.5;
        animal->GetEntity()->previousPos = animal->GetEntity()->transform.pos;
        animal->Update();
        
    }
    if (m_played == true)
    {
        if (ChangePlayerTurn() == true)
        {
            if (m_PlayerTurn == RED)
                m_PlayerTurn = BLUE;
            else
                m_PlayerTurn = RED;

            for (Animal* animal : m_animals)
                animal->TurnFinishEffect();
        }

    }
    if (cpuInput.vi.IsKeyPressed(VK_LBUTTON)) {
        m_pSelected = SelectAnimal();
        if (m_pSelected != nullptr)
            cpuEngine.GetCursor(m_cursorOnPress);
    }

    if (cpuInput.vi.IsKeyReleased(VK_LBUTTON)) {
        if(m_played == false)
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

void GameScene::OnRender()
{
    float screenWidth = cpuDevice.GetWidth();
    float screenHeight = cpuDevice.GetHeight();
    for (Animal* animal : m_animals)
    {
        std::string text = std::to_string(animal->m_hp) + "  |  " + std::to_string(animal->m_atk);

        XMFLOAT3 targetPos = animal->m_pEntity->transform.pos;
        targetPos.y -= 10.0f;

        XMFLOAT2 screenPos;
        if (cpu::WorldToScreen(targetPos, cpuEngine.GetCamera()->matView, cpuEngine.GetCamera()->matProj, screenWidth, screenHeight, screenPos))
        {
            float textCenterOffset = (text.length() * 6.0f) * 0.5f;
            if (animal->m_teamTag == m_PlayerTurn)
                cpuDevice.DrawText(
                    &animal->m_font,
                    text.c_str(),
                    screenPos.x - textCenterOffset,
                    screenPos.y,
                    0,
                    &m_playerTint
                );
            else
                cpuDevice.DrawText(
                    &animal->m_font,
                    text.c_str(),
                    screenPos.x - textCenterOffset,
                    screenPos.y,
                    0,
                    &animal->m_tint
                );
        }
    }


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
    }
    m_animals.clear();
}




bool GameScene::IsCursorOnAnimal(Animal* toCheck)
{
   

    cpu_ray cursorPos;
    cpuEngine.GetCursorRay(cursorPos);

    return toCheck->GetEntity()->IsCollidingRay(cursorPos);

}

Animal* GameScene::SelectAnimal()
{
    for (int i = 0; i < m_animals.size(); i++) {
        if (m_animals[i]->GetTeam() != m_PlayerTurn)
            continue;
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

    m_played = true;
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

bool GameScene::ChangePlayerTurn()
{
    for (Animal* temp : m_animals)
    {
        temp->GetEntity()->CalculSpeed();
        if (temp->GetEntity()->speed < 0.8f)
            continue;
        else
            return false;
    }
    m_played = false;

    return true;
}
