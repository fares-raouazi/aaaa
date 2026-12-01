#pragma once
#include "Scene.h"

class Animal;
class Terrain;
class Obstacle;

enum Team;

class GameScene : public Scene
{
private:   

    std::vector<Animal*> m_animals;
    std::vector<Obstacle*> m_obstacles;
    Terrain* m_terrain;

    Team m_PlayerTurn;
    XMFLOAT2 m_cursorOnPress;
    Animal* m_pSelected;

    bool m_restart = false;
    XMFLOAT3 m_playerTint = { 0,255,0 };

    bool m_played = false;
public:

    GameScene();
    ~GameScene();

    void OnInitialize()override;
    void OnUpdate()override;
    void OnRender() override;
    void OnExit()override;
  
    void SetRestart(bool value) { m_restart = value; }
    bool GetRestart() const { return m_restart; }

    bool IsCursorOnAnimal(Animal* toCheck);
    Animal* SelectAnimal();
    void LaunchAnimal();
    XMFLOAT2 GetCursorDirVector();

    bool ChangePlayerTurn();
};
