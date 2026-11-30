#include "pch.h"
#include "TestScene.h"
#include "Sphere.h"
#include "Wall.h"


TestScene::TestScene()
{
}

TestScene::~TestScene()
{
}

void TestScene::OnInitialize()
{
    floorTest = new Wall;
    floorTest->SetWallSize(20, 1.f, 20, CPU_WHITE);
    floorTest->CreateWallEntity();
    floorTest->SetLine({ 0, -29.5, 0 }, { 0, 1, 0 });
    floorTest->GetEntity()->transform.SetPosition(0, -30, 0);

    floorTest2 = new Wall;
    floorTest2->SetWallSize(20, 1.f, 20, CPU_WHITE);
    floorTest2->CreateWallEntity();
    floorTest2->SetLine({ 0, 29.5, 0 }, { 0, -1, 0 });
    floorTest2->GetEntity()->transform.SetPosition(0, 30, 0);

    floorTest3 = new Wall;
    floorTest3->SetWallSize(1, 29, 20, CPU_WHITE);
    floorTest3->CreateWallEntity();
    floorTest3->SetLine({ 19.5, 0, 0 }, { -1, 0, 0 });
    floorTest3->GetEntity()->transform.SetPosition(20, 0, 0);

    floorTest4 = new Wall;
    floorTest4->SetWallSize(1, 29, 20, CPU_WHITE);
    floorTest4->CreateWallEntity();
    floorTest4->SetLine({ -19.5, 0, 0 }, { 1, 0, 0 });
    floorTest4->GetEntity()->transform.SetPosition(-20, 0, 0);

    floorTest5 = new Wall;
    floorTest5->SetWallSize(20, 29, 1, CPU_WHITE);
    floorTest5->CreateWallEntity();
    floorTest5->SetLine({ 0, 0, -19.5 }, { 0, 0, 1 });
    floorTest5->GetEntity()->transform.SetPosition(0, 0, -20);

    floorTest6 = new Wall;
    floorTest6->SetWallSize(20, 29, 1, CPU_WHITE);
    floorTest6->CreateWallEntity();
    floorTest6->SetLine({ 0, 0, 19.5 }, { 0, 0, -1 });
    floorTest6->GetEntity()->transform.SetPosition(0, 0, 20);


    circle2 = new Sphere;
    circle2->CreateSphereEntity();
    circle2->GetEntity()->transform.SetPosition(1, 20, 1);
    circle2->GetEntity()->SetRadius(2);
    circle2->GetEntity()->SetGravity(true);

    circle1 = new Sphere;
    circle1->CreateSphereEntity();
    circle1->GetEntity()->transform.SetPosition(0, 15, 0);
    circle1->GetEntity()->SetRadius(2);
    circle1->GetEntity()->SetGravity(true);


    XMFLOAT3 pos = circle1->GetEntity()->transform.pos;
    cpuEngine.GetCamera()->transform.SetPosition(0, 0, 100);
    cpuEngine.GetCamera()->transform.LookAt(0, 0.1, 0);
    
}

void TestScene::OnUpdate()
{
    if (cpuInput.IsUpPressed())
    {
        circle1->GetEntity()->AddVelocity({ 200.f,250.f,-130.f });
        circle2->GetEntity()->AddVelocity({ -200.f,250.f,150.f });
    }
}

void TestScene::OnRender()
{
}

void TestScene::OnExit()
{

}
