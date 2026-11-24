#pragma once
#include "Scene.h"

class Sphere;
class GameScene : public Scene
{
private:

    bool m_restart = false;
    Sphere* circle1;
    Sphere* circle2;
public:

    GameScene();
    ~GameScene();

    void OnInitialize()override;
    void OnUpdate()override;
    void OnExit()override;

    void SetRestart(bool value) { m_restart = value; }
    bool GetRestart() const { return m_restart; }
};
