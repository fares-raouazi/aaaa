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
    // Sol (Bas) -> Normale vers le HAUT (+Y)
    floorTest = new Wall;
    floorTest->SetWallSize(20, 1.f, 20);
    floorTest->CreateWallEntity();
    floorTest->SetLine({ 0, -29.5, 0 }, { 0, 1, 0 });
    floorTest->GetEntity()->transform.SetPosition(0, -30, 0);

    // Plafond (Haut) -> Normale vers le BAS (-Y)
    floorTest2 = new Wall;
    floorTest2->SetWallSize(20, 1.f, 20);
    floorTest2->CreateWallEntity();
    floorTest2->SetLine({ 0, 29.5, 0 }, { 0, -1, 0 });
    floorTest2->GetEntity()->transform.SetPosition(0, 30, 0);

    // Mur Droite (+X) -> Normale vers la GAUCHE (-X)
    floorTest3 = new Wall;
    floorTest3->SetWallSize(1, 29, 20);
    floorTest3->CreateWallEntity();
    floorTest3->SetLine({ 19.5, 0, 0 }, { -1, 0, 0 });
    floorTest3->GetEntity()->transform.SetPosition(20, 0, 0);

    // Mur Gauche (-X) -> Normale vers la DROITE (+X)  <-- CORRIGÉ ICI
    floorTest4 = new Wall;
    floorTest4->SetWallSize(1, 29, 20);
    floorTest4->CreateWallEntity();
    floorTest4->SetLine({ -19.5, 0, 0 }, { 1, 0, 0 });
    floorTest4->GetEntity()->transform.SetPosition(-20, 0, 0);

    // Mur Fond (-Z) -> Normale vers l'AVANT (+Z)
    floorTest5 = new Wall;
    floorTest5->SetWallSize(20, 29, 1);
    floorTest5->CreateWallEntity();
    floorTest5->SetLine({ 0, 0, -19.5 }, { 0, 0, 1 });
    floorTest5->GetEntity()->transform.SetPosition(0, 0, -20);


    circle2 = new Sphere;
    circle2->CreateSphereEntity();
    circle2->GetEntity()->transform.SetPosition(1, 10, 0);
    circle2->GetEntity()->SetRadius(2);
    circle2->GetEntity()->SetGravity(true);

    circle1 = new Sphere;
    circle1->CreateSphereEntity();
    circle1->GetEntity()->transform.SetPosition(0, 0, 0);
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
        circle2->GetEntity()->AddVelocity({ 0.f,0.f,-1.f });
    }

    if (cpuInput.IsDownPressed())
    {
        circle2->GetEntity()->AddVelocity({ 0.f,0.f,1.f });
    }

    if (cpuInput.IsLeftPressed())
    {
        circle2->GetEntity()->AddVelocity({1.f,0.f,0.f});
    }

    if (cpuInput.IsRightPressed())
    {
        circle2->GetEntity()->AddVelocity({ -1.f,0.f,0.f });
    }
}

void TestScene::OnExit()
{

}
