#pragma once
#include "Scene.h"

class Sphere;
class Wall;
class TestScene : public Scene
{
private:

    bool m_restart = false;
    Sphere* circle1;
    Sphere* circle2;

    Wall* floorTest;
    Wall* floorTest2;
    Wall* floorTest3;
    Wall* floorTest4;
    Wall* floorTest5;
    Wall* floorTest6;

public:

    TestScene();
    ~TestScene();

    void OnInitialize()override;
    void OnUpdate()override;
    void OnRender() override;
    void OnExit()override;

    void SetRestart(bool value) { m_restart = value; }
    bool GetRestart() const { return m_restart; }
};
