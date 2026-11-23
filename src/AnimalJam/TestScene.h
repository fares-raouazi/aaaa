#pragma once
#include "Scene.h"

class TestScene : public Scene
{
private:

    bool m_restart = false;

public:

    TestScene();
    ~TestScene();

    void OnInitialize()override;
    void OnUpdate()override;
    void OnExit()override;

    void SetRestart(bool value) { m_restart = value; }
    bool GetRestart() const { return m_restart; }
};
