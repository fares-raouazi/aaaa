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
    circle2->GetEntity()->transform.SetPosition(20,0,20);
    circle2->GetEntity()->SetRadius(2);
    circle1 = new Sphere;
    circle1->CreateSphereEntity();
    circle1->GetEntity()->transform.SetPosition(0,0,0);
    circle1->GetEntity()->SetRadius(2);

    
    XMFLOAT3 pos = circle1->GetEntity()->transform.pos;
    cpuEngine.GetCamera()->transform.SetPosition(pos.x, pos.y + 15, pos.z + 50.f);
    cpuEngine.GetCamera()->transform.LookAt(pos.x, pos.y, pos.z);
}

void GameScene::OnUpdate()
{

    if (cpuInput.IsUp())
    {
        circle2->GetEntity()->transform.dir = { 0.f,0.f,-1.f };
        circle2->GetEntity()->transform.Move(0.1f);
    }

    if (cpuInput.IsDown())
    {
        circle2->GetEntity()->transform.dir = { 0.f,0.f,1.f };
        circle2->GetEntity()->transform.Move(0.1f);
    }

    if (cpuInput.IsLeft())
    {
        circle2->GetEntity()->transform.dir = { 1.f,0.f,0.f };
        circle2->GetEntity()->transform.Move(0.1f);
    }

    if (cpuInput.IsRight())
    {
        circle2->GetEntity()->transform.dir = { -1.f,0.f,0.f };
        circle2->GetEntity()->transform.Move(0.1f);
    }

    if (cpuInput.vi.IsKeyPressed(9)) {
        circle1->GetEntity()->SetGravity(!circle1->GetEntity()->GetGravity());
    }
}

void GameScene::OnExit()
{
	
}
