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
    floorTest->CreateFloorEntity();
    floorTest->SetLine({0,-30,0}, {0,1,0});
    floorTest->GetEntity()->transform.SetPosition(0, -30, 0);

    floorTest2 = new Wall;
    floorTest2->CreateFloorEntity();
    floorTest2->SetLine({0,30,0}, {0,-1,0});
    floorTest2->GetEntity()->transform.SetPosition(0, 30, 0);

    floorTest3 = new Wall;
    floorTest3->CreateWallEntity();
    floorTest3->SetLine({20,0,0}, {-1,0,0});
    floorTest3->GetEntity()->transform.SetPosition(20, 0, 0);

    floorTest4 = new Wall;
    floorTest4->CreateWallEntity();
    floorTest4->SetLine({-20,0,0}, {1,0,0});
    floorTest4->GetEntity()->transform.SetPosition(-20, 0, 0);

    //floorTest5 = new Wall;
    //floorTest5->CreateWallEntity();
    //floorTest5->SetLine({0,0,0}, {0,-1,0});
    //floorTest5->GetEntity()->transform.SetPosition(0, 30, 0);

    circle2 = new Sphere;
    circle2->CreateSphereEntity();
    circle2->GetEntity()->transform.SetPosition(0, -20, 0);
    circle2->GetEntity()->SetRadius(2);
    circle2->GetEntity()->SetGravity(true);

    circle1 = new Sphere;
    circle1->CreateSphereEntity();
    circle1->GetEntity()->transform.SetPosition(0, -25, 0);
    circle1->GetEntity()->SetRadius(2);
    circle1->GetEntity()->SetGravity(true);


    XMFLOAT3 pos = circle1->GetEntity()->transform.pos;
    cpuEngine.GetCamera()->transform.SetPosition(0 , 0, 100);
    cpuEngine.GetCamera()->transform.LookAt(0, 0.1, 0);
}

void TestScene::OnUpdate()
{
    if (cpuInput.IsUp())
    {
        circle2->GetEntity()->AddVelocity({ 0.f,0.f,-1.f });
    }

    if (cpuInput.IsDown())
    {
        circle2->GetEntity()->AddVelocity({ 0.f,0.f,1.f });
    }

    if (cpuInput.IsLeft())
    {
        circle2->GetEntity()->AddVelocity({1.f,0.f,0.f});
    }

    if (cpuInput.IsRight())
    {
        circle2->GetEntity()->AddVelocity({ -1.f,0.f,0.f });
    }
}

void TestScene::OnExit()
{

}
