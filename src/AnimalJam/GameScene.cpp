#include "pch.h"
#include "GameScene.h"
#include "PauseScene.h"
#include "Sphere.h"

GameScene::GameScene()
{
}

GameScene::~GameScene()
{
}

void GameScene::OnInitialize()
{
    circle2 = new Sphere;
    circle2->CreateSphereEntity();
    circle2->GetEntity()->transform.SetPosition(2000,0,50);
    circle1 = new Sphere;
    circle1->CreateSphereEntity();

    
    XMFLOAT3 pos = circle1->GetEntity()->transform.pos;
    cpuEngine.GetCamera()->transform.SetPosition(pos.x, pos.y - 5, pos.z - 50);
    cpuEngine.GetCamera()->transform.LookAt(pos.x, pos.y, pos.z);
}

void GameScene::OnUpdate()
{
    XMFLOAT3 pos = circle1->GetEntity()->transform.pos;

    cpuEngine.GetCamera()->transform.SetPosition(pos.x, pos.y - 5, pos.z - 50);
    cpuEngine.GetCamera()->transform.LookAt(pos.x, pos.y, pos.z);
}

void GameScene::OnExit()
{
	
}
